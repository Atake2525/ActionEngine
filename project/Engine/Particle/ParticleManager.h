#pragma once
#include "ParticleRenderer.h"

class ParticleManager {
public:
    void Initialize(DirectXBase& dx, SrvManager& srv, TextureManager& textures);

    // 同名の場合は既存の設定とGPUリソースを再利用する。
    ParticleSystem& CreateSystem(const std::string& name, const ParticleSettings& settings);
    ParticleSystem* FindSystem(const std::string& name);
    uint32_t Emit(const std::string& name, const ParticleSpawnParams& spawn);

    void Update(float deltaTime);
    void Draw();
    void ResetScene();
    void SetPaused(bool paused) { m_paused = paused; }
    Camera* GetCamera() const { return m_camera; }
    void SetCamera(Camera* camera) { m_camera = camera; }

    // 従来のグループ生成・発生API
    ModelData LoadModelFile(const std::string& directory, const std::string& fileName);
    void CreateParticleGroupFromOBJ(std::string directory, std::string fileName, const std::string& name);
    void CreateParticleGroup(ParticleType type, std::string texturePath, const std::string& name);
    void Emit(const std::string& name, const Math::Vector3& position, uint32_t count);

private:
    struct Group {
        ParticleSystem system;
        ParticleRenderer::Buffers buffers;
    };

    std::unordered_map<std::string, Group> m_groups;
    ParticleRenderer m_renderer;
    Camera* m_camera = nullptr;
    bool m_paused = false;
};
