#pragma once
#include "Transform.h"

// 1粒の現在の状態。初期値は寿命に応じた補間に使う。
struct Particle {
    Transform transform = Transform::Default;
    Math::Vector3 velocity{};
    Math::Vector3 angularVelocity{};
    Math::Vector3 initialScale{};
    Math::Vector4 color{};
    Math::Vector4 initialColor{};
    float lifeTime = 1.0f;
    double currentTime = 0.0;
};
