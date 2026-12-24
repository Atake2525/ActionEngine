#pragma once
#include "Vector3.h"
#include "Vector4.h"
#include <cstdint>
#include <string>

enum class ParticleType { plane, Ring, Cylinder, Triangle, Obj };
enum class ParticleBlendMode { Alpha, Additive };

template<typename T>
struct ParticleRange {
    T min{};
    T max{};
};

// 1回の発生ごとに変える値。halfExtent はワールド座標での発生範囲の半幅。
struct ParticleSpawnParams {
    Math::Vector3 position{};
    Math::Vector3 halfExtent{};
    Math::Vector3 baseVelocity{};
    uint32_t count = 1;
};

// 同じエフェクトの全発生源が共有する設定。時間は秒、回転はラジアン。
struct ParticleSettings {
    uint32_t maxParticles = 100;
    ParticleRange<float> lifeTime{ 1.0f, 1.0f };
    ParticleRange<Math::Vector3> velocity;
    ParticleRange<Math::Vector3> rotation;
    ParticleRange<Math::Vector3> angularVelocity;
    ParticleRange<Math::Vector3> scale{ {1, 1, 1}, {1, 1, 1} };

    Math::Vector3 acceleration{};
    float drag = 0.0f;
    float endScaleMultiplier = 1.0f;
    Math::Vector4 startColor{ 1, 1, 1, 1 };
    Math::Vector4 endColor{ 1, 1, 1, 0 };
    bool randomizeRGB = false;

    ParticleType type = ParticleType::plane;
    std::string modelPath;
    std::string texturePath; // 空ならOBJの材質、プリミティブなら白
    bool billboard = false;
    ParticleBlendMode blendMode = ParticleBlendMode::Alpha;
};
