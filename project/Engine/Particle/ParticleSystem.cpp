#include "ParticleSystem.h"
#include <algorithm>
#include <cmath>

namespace {
    // dv/dt = acceleration - drag * v を積分。係数は粒子ごとに再計算しない。
    struct MotionStep {
        float dt;
        float decay = 1.0f;
        float velocityTime;
        float accelerationTime;

        MotionStep(float seconds, double drag)
            : dt(seconds), velocityTime(seconds), accelerationTime(0.5f * seconds * seconds) {
            if (drag * seconds > 1.0e-6) {
                const double integral = -std::expm1(-drag * seconds) / drag;
                decay = static_cast<float>(std::exp(-drag * seconds));
                velocityTime = static_cast<float>(integral);
                accelerationTime = static_cast<float>((seconds - integral) / drag);
            }
        }
    };

    void Advance(Particle& p, const ParticleSettings& settings, const MotionStep& step) {
        p.transform.position += p.velocity * step.velocityTime + settings.acceleration * step.accelerationTime;
        p.velocity = p.velocity * step.decay + settings.acceleration * step.velocityTime;
        p.transform.rotate += p.angularVelocity * step.dt;
        const float t = static_cast<float>(p.currentTime / p.lifeTime);
        p.transform.scale = p.initialScale * std::lerp(1.0f, settings.endScaleMultiplier, t);
        const auto& from = p.initialColor;
        const auto& to = settings.endColor;
        p.color = {
            std::lerp(from.x, to.x, t), std::lerp(from.y, to.y, t),
            std::lerp(from.z, to.z, t), std::lerp(from.w, to.w, t)
        };
        if (settings.randomizeRGB) {
            p.color = { from.x, from.y, from.z, p.color.w };
        }
    }
}

ParticleSystem::ParticleSystem(const ParticleSettings& settings, uint32_t seed)
    : m_settings(settings), m_random(seed) {
    m_particles.reserve(settings.maxParticles);
}

float ParticleSystem::Random(float min, float max) {
    if (min == max) return min;
    if (min > max) std::swap(min, max);
    return std::uniform_real_distribution<float>(min, max)(m_random);
}

Math::Vector3 ParticleSystem::Random(const ParticleRange<Math::Vector3>& range) {
    return { Random(range.min.x, range.max.x), Random(range.min.y, range.max.y), Random(range.min.z, range.max.z) };
}

uint32_t ParticleSystem::Emit(const ParticleSpawnParams& spawn) {
    return Emit(spawn, 0.0f);
}

uint32_t ParticleSystem::Emit(const ParticleSpawnParams& spawn, float age) {
    const uint32_t available = m_settings.maxParticles - static_cast<uint32_t>(m_particles.size());
    const uint32_t count = (std::min)(spawn.count, available);
    const MotionStep step(age, m_settings.drag);
    uint32_t emitted = 0;
    for (uint32_t i = 0; i < count; ++i) {
        const float life = Random(m_settings.lifeTime.min, m_settings.lifeTime.max);
        if (!(life > age)) continue;

        Particle& p = m_particles.emplace_back();
        p.lifeTime = life;
        p.currentTime = age;
        p.transform.position = spawn.position + Random({ -spawn.halfExtent, spawn.halfExtent });
        p.transform.rotate = Random(m_settings.rotation);
        p.initialScale = Random(m_settings.scale);
        p.velocity = spawn.baseVelocity + Random(m_settings.velocity);
        p.angularVelocity = Random(m_settings.angularVelocity);
        p.initialColor = m_settings.startColor;
        if (m_settings.randomizeRGB) {
            p.initialColor = { Random(0, 1), Random(0, 1), Random(0, 1), p.initialColor.w };
        }
        Advance(p, m_settings, step);
        ++emitted;
    }
    return emitted;
}

void ParticleSystem::Update(float deltaTime) {
    if (!std::isfinite(deltaTime) || deltaTime <= 0.0f) return;

    const MotionStep step(deltaTime, m_settings.drag);
    for (Particle& p : m_particles) {
        p.currentTime += deltaTime;
        if (p.currentTime < p.lifeTime) Advance(p, m_settings, step);
    }
    std::erase_if(m_particles, [](const Particle& p) { return p.currentTime >= p.lifeTime; });
    for (auto& [name, emitter] : m_emitters) {
        emitter.Update(*this, deltaTime);
    }
}

void ParticleSystem::Clear() {
    m_emitters.clear();
    m_particles.clear();
}
