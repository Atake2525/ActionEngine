#include "ParticleRenderer.h"
#include "DirectXBase.h"
#include "Camera.h"
#include "ModelLoader.h"
#include "SrvManager.h"
#include "TextureManager.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <numbers>

namespace {
    constexpr const char* White = "Resources/Sprite/white1x1.png";

    ModelData MakePrimitive(ParticleType type) {
        ModelData model;
        auto& mesh = model.matVertexData[L"Particle"];
        auto vertex = [&](float x, float y, float z, float u, float v) {
            mesh.vertices.push_back({ {x, y, z, 1}, {u, v} });
        };

        if (type == ParticleType::Triangle) {
            vertex(-0.85f, -0.7f, 0, 0, 1);
            vertex(0.25f, 1, 0, 0.6f, 0);
            vertex(0.6f, -0.3f, 0, 1, 0.8f);
            mesh.indices = { 0, 1, 2 };
        } else if (type == ParticleType::Ring || type == ParticleType::Cylinder) {
            constexpr uint32_t segments = 32;
            for (uint32_t i = 0; i <= segments; ++i) {
                const float t = static_cast<float>(i) / segments;
                const float angle = t * 2.0f * std::numbers::pi_v<float>;
                const float x = std::cos(angle), y = std::sin(angle);
                if (type == ParticleType::Ring) {
                    vertex(x, y, 0, t, 0);
                    vertex(x * 0.8f, y * 0.8f, 0, t, 1);
                } else {
                    vertex(x, 1, y, t, 0);
                    vertex(x, -1, y, t, 1);
                }
                if (i == segments) break;
                const uint32_t n = i * 2;
                mesh.indices.insert(mesh.indices.end(), { n, n + 1, n + 2, n + 2, n + 1, n + 3 });
            }
        } else {
            vertex(-1, 1, 0, 0, 0);
            vertex(1, 1, 0, 1, 0);
            vertex(-1, -1, 0, 0, 1);
            vertex(1, -1, 0, 1, 1);
            mesh.indices = { 0, 1, 2, 1, 3, 2 };
        }
        return model;
    }

    template<typename T>
    Microsoft::WRL::ComPtr<ID3D12Resource> Upload(DirectXBase& dx, const std::vector<T>& data) {
        const size_t bytes = sizeof(T) * data.size();
        auto resource = dx.CreateBufferResource(bytes);
        void* mapped = nullptr;
        const HRESULT hr = resource->Map(0, nullptr, &mapped);
        assert(SUCCEEDED(hr));
        std::memcpy(mapped, data.data(), bytes);
        resource->Unmap(0, nullptr);
        return resource;
    }
}

void ParticleRenderer::Initialize(DirectXBase& dx, SrvManager& srv, TextureManager& textures) {
    m_dx = &dx;
    m_srv = &srv;
    m_textures = &textures;
    CreatePipeline();
}

ModelData ParticleRenderer::LoadModelFile(const std::string& directory, const std::string& fileName) {
    if (!std::filesystem::is_regular_file(std::filesystem::path(directory) / fileName)) return {};
    auto model = ModelLoader::LoadModelFileOBJ(directory, fileName);
    for (auto& material : model.material) {
        if (!std::filesystem::is_regular_file(material.textureFilePath)) material.textureFilePath = White;
        material.textureIndex = m_textures->LoadTexture(material.textureFilePath);
    }
    return model;
}

ParticleRenderer::Buffers ParticleRenderer::CreateBuffers(const ParticleSettings& settings) {
    Buffers buffers;
    if (settings.maxParticles == 0) return buffers;

    ModelData model;
    if (settings.type == ParticleType::Obj) {
        const std::filesystem::path path(settings.modelPath);
        model = LoadModelFile(path.has_parent_path() ? path.parent_path().generic_string() : ".", path.filename().string());
    } else {
        model = MakePrimitive(settings.type);
    }

    for (const auto& [name, data] : model.matVertexData) {
        if (data.vertices.empty() || data.indices.empty()) continue;
        Mesh& mesh = buffers.meshes.emplace_back();
        if (!settings.texturePath.empty()) {
            mesh.textureIndex = m_textures->LoadTexture(settings.texturePath);
        } else if (data.materialIndex < model.material.size()) {
            mesh.textureIndex = model.material[data.materialIndex].textureIndex;
        } else {
            mesh.textureIndex = m_textures->LoadTexture(White);
        }

        mesh.vertices = Upload(*m_dx, data.vertices);
        mesh.vertexView = { mesh.vertices->GetGPUVirtualAddress(),
            static_cast<UINT>(sizeof(VertexData) * data.vertices.size()), sizeof(VertexData) };
        mesh.indices = Upload(*m_dx, data.indices);
        mesh.indexCount = static_cast<uint32_t>(data.indices.size());
        mesh.indexView = { mesh.indices->GetGPUVirtualAddress(),
            static_cast<UINT>(sizeof(uint32_t) * data.indices.size()), DXGI_FORMAT_R32_UINT };
    }
    if (buffers.meshes.empty()) return buffers;

    static_assert(sizeof(Instance) == 80);
    buffers.instances = m_dx->CreateBufferResource(sizeof(Instance) * settings.maxParticles);
    const HRESULT hr = buffers.instances->Map(0, nullptr, reinterpret_cast<void**>(&buffers.mapped));
    assert(SUCCEEDED(hr));
    buffers.srvIndex = m_srv->Allocate();
    m_srv->CreateSRVforStructuredBuffer(buffers.srvIndex, buffers.instances, settings.maxParticles, sizeof(Instance));
    return buffers;
}

void ParticleRenderer::Draw(const ParticleSystem& system, Buffers& buffers, const Camera& camera) {
    if (!buffers.mapped) return;
    const auto& settings = system.GetSettings();
    const bool additive = settings.blendMode == ParticleBlendMode::Additive;
    m_drawOrder.clear();
    for (const Particle& p : system.GetParticles()) m_drawOrder.push_back(&p);
    if (!additive) {
        const auto forward = camera.GetDirection();
        std::sort(m_drawOrder.begin(), m_drawOrder.end(), [&](const Particle* a, const Particle* b) {
            return Math::Dot(a->transform.position, forward) > Math::Dot(b->transform.position, forward);
        });
    }

    const auto cameraWorld = camera.GetWorldMatrix();
    uint32_t count = 0;
    for (const Particle* p : m_drawOrder) {
        const Transform& t = p->transform;
        Math::Matrix4x4 world;
        if (settings.billboard) {
            // カメラの回転に粒子の面内回転を合成。位置は粒子のワールド座標を使う。
            const auto rotation = Math::Multiply(Math::MakeRotateZMatrix(t.rotate.z), cameraWorld);
            world = Math::MakeAffineMatrixInQuaternion(t.scale, rotation, t.position);
        } else {
            world = Math::MakeAffineMatrix(t);
        }
        buffers.mapped[count++] = { Math::Multiply(world, camera.GetViewProjectionMatrix()), p->color };
    }

    auto command = m_dx->GetCommandList();
    command->SetGraphicsRootSignature(m_rootSignature.Get());
    command->SetPipelineState(additive ? m_additive.Get() : m_alpha.Get());
    command->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    m_srv->SetGraphicsRootDescriptorTable(0, buffers.srvIndex);
    for (const auto& mesh : buffers.meshes) {
        command->IASetVertexBuffers(0, 1, &mesh.vertexView);
        command->IASetIndexBuffer(&mesh.indexView);
        m_srv->SetGraphicsRootDescriptorTable(1, mesh.textureIndex);
        command->DrawIndexedInstanced(mesh.indexCount, count, 0, 0, 0);
    }
}

void ParticleRenderer::CreatePipeline() {
    // VSのインスタンスとPSのテクスチャは、それぞれのステージで t0 を使用。
    D3D12_DESCRIPTOR_RANGE range{ D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, 0, 0, 0 };
    D3D12_ROOT_PARAMETER params[2]{};
    for (auto& param : params) {
        param.ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
        param.DescriptorTable = { 1, &range };
    }
    params[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;
    params[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

    D3D12_STATIC_SAMPLER_DESC sampler{};
    sampler.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
    sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    sampler.ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER;
    sampler.MaxLOD = D3D12_FLOAT32_MAX;
    sampler.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
    D3D12_ROOT_SIGNATURE_DESC desc{ 2, params, 1, &sampler, D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT };
    Microsoft::WRL::ComPtr<ID3DBlob> signature, error;
    HRESULT hr = D3D12SerializeRootSignature(&desc, D3D_ROOT_SIGNATURE_VERSION_1, &signature, &error);
    assert(SUCCEEDED(hr));
    auto device = m_dx->GetDevice();
    hr = device->CreateRootSignature(0, signature->GetBufferPointer(), signature->GetBufferSize(), IID_PPV_ARGS(&m_rootSignature));
    assert(SUCCEEDED(hr));

    auto vs = m_dx->CompileShader(L"Resources/shaders/Particle/Particle.VS.hlsl", L"vs_6_0");
    auto ps = m_dx->CompileShader(L"Resources/shaders/Particle/Particle.PS.hlsl", L"ps_6_0");
    const D3D12_INPUT_ELEMENT_DESC inputs[] = {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(VertexData, position) },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, offsetof(VertexData, texcoord) }
    };
    D3D12_GRAPHICS_PIPELINE_STATE_DESC pipeline{};
    pipeline.pRootSignature = m_rootSignature.Get();
    pipeline.InputLayout = { inputs, _countof(inputs) };
    pipeline.VS = { vs->GetBufferPointer(), vs->GetBufferSize() };
    pipeline.PS = { ps->GetBufferPointer(), ps->GetBufferSize() };
    pipeline.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
    pipeline.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
    pipeline.RasterizerState.DepthClipEnable = TRUE;
    pipeline.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
    pipeline.NumRenderTargets = 1;
    pipeline.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    pipeline.SampleDesc.Count = 1;
    pipeline.SampleMask = D3D12_DEFAULT_SAMPLE_MASK;
    pipeline.DSVFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;
    pipeline.DepthStencilState.DepthEnable = TRUE;
    pipeline.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ZERO;
    pipeline.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;

    auto& blend = pipeline.BlendState.RenderTarget[0];
    blend.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
    blend.BlendEnable = TRUE;
    blend.SrcBlend = D3D12_BLEND_SRC_ALPHA;
    blend.DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
    blend.BlendOp = D3D12_BLEND_OP_ADD;
    blend.SrcBlendAlpha = D3D12_BLEND_ONE;
    blend.DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;
    blend.BlendOpAlpha = D3D12_BLEND_OP_ADD;
    hr = device->CreateGraphicsPipelineState(&pipeline, IID_PPV_ARGS(&m_alpha));
    assert(SUCCEEDED(hr));
    blend.DestBlend = D3D12_BLEND_ONE;
    hr = device->CreateGraphicsPipelineState(&pipeline, IID_PPV_ARGS(&m_additive));
    assert(SUCCEEDED(hr));
}
