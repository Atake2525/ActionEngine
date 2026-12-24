#pragma once
#include "ParticleSettings.h"

class ParticleSystem;

// ParticleSystem が所有し、毎フレーム自動更新する発生源。
class ParticleEmitter {
public:
    ParticleSpawnParams spawn;

    void Start(float intervalSeconds);
    void Stop() { m_interval = 0.0; m_elapsed = 0.0; }
    bool IsPlaying() const { return m_interval > 0.0; }

private:
    friend class ParticleSystem;
    void Update(ParticleSystem& system, float deltaTime);

    double m_interval = 0.0;
    double m_elapsed = 0.0;
};
