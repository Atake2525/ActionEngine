#pragma once
#include "ParticleSystem.h"
#include <d3d12.h>
#include <wrl.h>

class Camera;
class DirectXBase;
class SrvManager;
class TextureManager;
struct ModelData;

class ParticleRenderer {
public:
    struct Instance {
        Math::Matrix4x4 wvp;
        Math::Vector4 color;
    };

    struct Mesh {
        Microsoft::WRL::ComPtr<ID3D12Resource> vertices;
        Microsoft::WRL::ComPtr<ID3D12Resource> indices;
        D3D12_VERTEX_BUFFER_VIEW vertexView{};
        D3D12_INDEX_BUFFER_VIEW indexView{};
        uint32_t textureIndex = 0;
        uint32_t indexCount = 0;
    };

    // メッシュが複数あってもインスタンスバッファは1システムに1つ。
    struct Buffers {
        std::vector<Mesh> meshes;
        Microsoft::WRL::ComPtr<ID3D12Resource> instances;
        Instance* mapped = nullptr;
        uint32_t srvIndex = 0;
    };

    void Initialize(DirectXBase& dx, SrvManager& srv, TextureManager& textures);
    Buffers CreateBuffers(const ParticleSettings& settings);
    void Draw(const ParticleSystem& system, Buffers& buffers, const Camera& camera);
    ModelData LoadModelFile(const std::string& directory, const std::string& fileName);

private:
    void CreatePipeline();

    DirectXBase* m_dx = nullptr;
    SrvManager* m_srv = nullptr;
    TextureManager* m_textures = nullptr;
    Microsoft::WRL::ComPtr<ID3D12RootSignature> m_rootSignature;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> m_alpha;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> m_additive;
    std::vector<const Particle*> m_drawOrder;
};
