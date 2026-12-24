#include "ParticleEmitter.h"
#include "ParticleSystem.h"
#include <cmath>

void ParticleEmitter::Start(float intervalSeconds) {
    Stop();
    if (std::isfinite(intervalSeconds) && intervalSeconds > 0.0f) {
        m_interval = intervalSeconds;
    }
}

void ParticleEmitter::Update(ParticleSystem& system, float deltaTime) {
    if (!IsPlaying()) return;

    m_elapsed += deltaTime;
    // 浮動小数点の丸めでちょうど区切りの発生が1フレーム遅れるのを防ぐ。
    const double due = std::floor(m_elapsed / m_interval + 1.0e-6);
    if (due < 1.0) return;
    m_elapsed = (std::max)(0.0, m_elapsed - due * m_interval);
    if (spawn.count == 0) return;

    // 重いフレームでも処理を上限内に収め、直近の発生を優先する。
    const uint32_t limit = system.GetSettings().maxParticles;
    for (uint32_t i = 0; i < due && i < limit; ++i) {
        if (system.GetParticles().size() >= limit) break;
        const float age = static_cast<float>(m_elapsed + i * m_interval);
        system.Emit(spawn, age);
    }
}
