#pragma once
#include "Particle.h"
#include "ParticleEmitter.h"
#include <random>
#include <unordered_map>
#include <vector>

// 1種類のエフェクト。カメラやDirectXに依存せずに生成と運動を扱う。
class ParticleSystem {
public:
    explicit ParticleSystem(const ParticleSettings& settings, uint32_t seed = std::random_device{}());

    // 単発。上限を超えた分は破棄し、実際の生成数を返す。
    uint32_t Emit(const ParticleSpawnParams& spawn);
    ParticleEmitter& GetEmitter(const std::string& name) { return m_emitters[name]; }
    void RemoveEmitter(const std::string& name) { m_emitters.erase(name); }
    void Update(float deltaTime);
    void Clear();

    const ParticleSettings& GetSettings() const { return m_settings; }
    const std::vector<Particle>& GetParticles() const { return m_particles; }

private:
    friend class ParticleEmitter;
    uint32_t Emit(const ParticleSpawnParams& spawn, float age);
    float Random(float min, float max);
    Math::Vector3 Random(const ParticleRange<Math::Vector3>& range);

    ParticleSettings m_settings;
    std::vector<Particle> m_particles;
    std::unordered_map<std::string, ParticleEmitter> m_emitters;
    std::mt19937 m_random;
};
