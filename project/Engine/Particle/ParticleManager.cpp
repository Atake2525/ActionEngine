#include "ParticleManager.h"
#include "ModelLoader.h"
#include <filesystem>

namespace {
    ParticleSettings LegacySettings() {
        ParticleSettings settings;
        settings.lifeTime = { 1.0f, 3.0f };
        settings.velocity = { {-1, -1, -1}, {1, 1, 1} };
        settings.scale = { {0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, 0.5f} };
        settings.randomizeRGB = true;
        return settings;
    }
}

void ParticleManager::Initialize(DirectXBase& dx, SrvManager& srv, TextureManager& textures) {
    m_renderer.Initialize(dx, srv, textures);
}

ParticleSystem& ParticleManager::CreateSystem(const std::string& name, const ParticleSettings& settings) {
    if (auto* existing = FindSystem(name)) return *existing;
    Group group{ ParticleSystem(settings), m_renderer.CreateBuffers(settings) };
    return m_groups.emplace(name, std::move(group)).first->second.system;
}

ParticleSystem* ParticleManager::FindSystem(const std::string& name) {
    auto it = m_groups.find(name);
    return it == m_groups.end() ? nullptr : &it->second.system;
}

uint32_t ParticleManager::Emit(const std::string& name, const ParticleSpawnParams& spawn) {
    auto* system = FindSystem(name);
    return system ? system->Emit(spawn) : 0;
}

void ParticleManager::Update(float deltaTime) {
    if (m_paused) return;
    for (auto& [name, group] : m_groups) {
        group.system.Update(deltaTime);
    }
}

void ParticleManager::Draw() {
    if (!m_camera) return;
    for (auto mode : { ParticleBlendMode::Alpha, ParticleBlendMode::Additive }) {
        for (auto& [name, group] : m_groups) {
            if (group.system.GetSettings().blendMode == mode && !group.system.GetParticles().empty()) {
                m_renderer.Draw(group.system, group.buffers, *m_camera);
            }
        }
    }
}

void ParticleManager::ResetScene() {
    m_camera = nullptr;
    m_paused = false;
    for (auto& [name, group] : m_groups) {
        group.system.Clear();
    }
}

ModelData ParticleManager::LoadModelFile(const std::string& directory, const std::string& fileName) {
    return m_renderer.LoadModelFile(directory, fileName);
}

void ParticleManager::CreateParticleGroupFromOBJ(std::string directory, std::string fileName, const std::string& name) {
    auto settings = LegacySettings();
    settings.type = ParticleType::Obj;
    settings.modelPath = (std::filesystem::path(directory) / fileName).generic_string();
    CreateSystem(name, settings);
}

void ParticleManager::CreateParticleGroup(ParticleType type, std::string texturePath, const std::string& name) {
    auto settings = LegacySettings();
    settings.type = type;
    settings.texturePath = std::move(texturePath);
    CreateSystem(name, settings);
}

void ParticleManager::Emit(const std::string& name, const Math::Vector3& position, uint32_t count) {
    Emit(name, { .position = position, .halfExtent = {1, 1, 1}, .count = count });
}
