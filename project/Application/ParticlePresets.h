#pragma once
#include "ParticleSettings.h"

namespace ParticlePresets {
    inline ParticleSettings GlassShards() {
        ParticleSettings settings;
        settings.type = ParticleType::Triangle;
        settings.maxParticles = 256;
        settings.lifeTime = { 0.65f, 1.35f };
        settings.scale = { {0.025f, 0.05f, 1}, {0.115f, 0.18f, 1} };
        settings.velocity = { {-3.5f, 0.2f, -2.5f}, {3.5f, 4.5f, 2.5f} };
        settings.rotation = { {-1, -1, -3.14f}, {1, 1, 3.14f} };
        settings.angularVelocity = { {-12, -12, -8}, {12, 12, 8} };
        settings.acceleration = { 0, -9.8f, 0 };
        settings.drag = 0.35f;
        settings.startColor = { 0.8f, 0.95f, 1, 0.9f };
        settings.endColor = { 0.45f, 0.75f, 1, 0 };
        return settings;
    }

    inline ParticleSettings Smoke() {
        ParticleSettings settings;
        settings.texturePath = "Resources/Particle/circle2.png";
        settings.billboard = true;
        settings.lifeTime = { 1.2f, 2.4f };
        settings.velocity = { {-0.2f, 0.4f, -0.2f}, {0.2f, 0.9f, 0.2f} };
        settings.rotation = { {0, 0, -3.14f}, {0, 0, 3.14f} };
        settings.angularVelocity = { {0, 0, -0.6f}, {0, 0, 0.6f} };
        settings.acceleration = { 0, 0.4f, 0 };
        settings.drag = 0.5f;
        settings.scale = { {0.15f, 0.15f, 1}, {0.25f, 0.25f, 1} };
        settings.endScaleMultiplier = 3.0f;
        settings.startColor = { 0.6f, 0.6f, 0.6f, 0.4f };
        settings.endColor = { 0.9f, 0.9f, 0.9f, 0 };
        return settings;
    }
}
