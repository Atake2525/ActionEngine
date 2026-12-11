#pragma once

#include "Vector3.h"
#include "AABB.h"
#include <vector>

// プレイヤーの移動数値をワールド単位/秒で計算する。
// 通常移動は入力なしで停止し、スライディングは慣性を保って減速する。
class PlayerMovementCalculator
{
public:
    // 床・天井を除き、接している壁の外向き法線を返す。非接触はZero。
    static Math::Vector3 CalculateWallContactNormal(
        const AABB& player,
        const std::vector<AABB>& candidates,
        float contactDistance);

    static Math::Vector3 CalculateHorizontalVelocity(
        const Math::Vector3& inputDirection,
        const Math::Vector3& currentVelocity,
        float speed,
        float accelerationTime,
        float deltaTime);

    // 方向を保ったまま、毎秒一定量だけ水平速度を落とす。
    static Math::Vector3 CalculateSlideVelocity(
        const Math::Vector3& currentVelocity,
        float deceleration,
        float deltaTime);

    static float CalculateJumpVelocity(float gravityY, float jumpHeight);

    static float CalculateFallVelocity(
        float currentVelocity,
        float gravityY,
        float groundDistance,
        float deltaTime);

    static Math::Vector3 CalculateFrameMovement(
        const Math::Vector3& horizontalVelocity,
        float verticalVelocity,
        float gravityY,
        bool applyGravity,
        float deltaTime);
};
