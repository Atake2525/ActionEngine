#include "PlayerMovementCalculator.h"

#include "MathUtility.h"

#include <algorithm>
#include <cmath>

Math::Vector3 PlayerMovementCalculator::CalculateWallContactNormal(
    const AABB& player,
    const std::vector<AABB>& candidates,
    float contactDistance)
{
    constexpr float kOverlapEpsilon = 0.0001f;
    const float tolerance = std::max(contactDistance, 0.0f);
    float closestDistance = tolerance + kOverlapEpsilon;
    Math::Vector3 normal = Math::Vector3::Zero;

    const auto consider = [&](float distance, const Math::Vector3& candidateNormal)
    {
        const float absoluteDistance = std::fabs(distance);
        if (absoluteDistance <= tolerance && absoluteDistance < closestDistance)
        {
            closestDistance = absoluteDistance;
            normal = candidateNormal;
        }
    };

    for (const AABB& wall : candidates)
    {
        const float overlapY = std::min(player.max.y, wall.max.y) - std::max(player.min.y, wall.min.y);
        if (overlapY <= kOverlapEpsilon)
        {
            continue; // 床や天井に触れているだけの場合は壁としない。
        }

        const float overlapX = std::min(player.max.x, wall.max.x) - std::max(player.min.x, wall.min.x);
        const float overlapZ = std::min(player.max.z, wall.max.z) - std::max(player.min.z, wall.min.z);
        if (overlapZ > kOverlapEpsilon)
        {
            consider(player.min.x - wall.max.x, { 1.0f, 0.0f, 0.0f });
            consider(wall.min.x - player.max.x, { -1.0f, 0.0f, 0.0f });
        }
        if (overlapX > kOverlapEpsilon)
        {
            consider(player.min.z - wall.max.z, { 0.0f, 0.0f, 1.0f });
            consider(wall.min.z - player.max.z, { 0.0f, 0.0f, -1.0f });
        }
    }

    return normal;
}

Math::Vector3 PlayerMovementCalculator::CalculateHorizontalVelocity(
    const Math::Vector3& inputDirection,
    const Math::Vector3& currentVelocity,
    float speed,
    float accelerationTime,
    float deltaTime)
{
    const float inputLength = Math::Length(inputDirection);
    if (inputLength <= 0.0f)
    {
        return Math::Vector3::Zero;
    }

    Math::Vector3 adjustedInput = inputDirection;
    if (inputLength > 1.0f)
    {
        adjustedInput = Math::Normalize(inputDirection);
    }

    const Math::Vector3 targetVelocity = adjustedInput * speed;
    if (accelerationTime <= 0.0f || deltaTime <= 0.0f)
    {
        return targetVelocity;
    }

    const Math::Vector3 difference = targetVelocity - currentVelocity;
    const float distance = Math::Length(difference);
    const float acceleration = speed / accelerationTime;
    const float step = acceleration * deltaTime;

    if (distance <= step)
    {
        return targetVelocity;
    }

    return currentVelocity + Math::Normalize(difference) * step;
}

Math::Vector3 PlayerMovementCalculator::CalculateSlideVelocity(
    const Math::Vector3& currentVelocity,
    float deceleration,
    float deltaTime)
{
    const Math::Vector3 horizontal = { currentVelocity.x, 0.0f, currentVelocity.z };
    const float speed = Math::Length(horizontal);
    if (speed <= 0.0f)
    {
        return Math::Vector3::Zero;
    }

    const float nextSpeed = std::max(
        speed - std::max(deceleration, 0.0f) * std::max(deltaTime, 0.0f), 0.0f);
    return horizontal * (nextSpeed / speed);
}

float PlayerMovementCalculator::CalculateJumpVelocity(float gravityY, float jumpHeight)
{
    const float gravityMagnitude = std::max(-gravityY, 0.0f);
    const float validJumpHeight = std::max(jumpHeight, 0.0f);
    return std::sqrt(2.0f * gravityMagnitude * validJumpHeight);
}

float PlayerMovementCalculator::CalculateFallVelocity(
    float currentVelocity,
    float gravityY,
    float groundDistance,
    float deltaTime)
{
    if (deltaTime <= 0.0f)
    {
        return currentVelocity;
    }

    float nextVelocity = currentVelocity + gravityY * deltaTime;
    if (groundDistance >= 0.0f)
    {
        const float maximumFallVelocity = -groundDistance / deltaTime;
        if (nextVelocity < maximumFallVelocity)
        {
            nextVelocity = maximumFallVelocity;
        }
    }

    return nextVelocity;
}

Math::Vector3 PlayerMovementCalculator::CalculateFrameMovement(
    const Math::Vector3& horizontalVelocity,
    float verticalVelocity,
    float gravityY,
    bool applyGravity,
    float deltaTime)
{
    Math::Vector3 movement = horizontalVelocity * deltaTime;
    movement.y = verticalVelocity * deltaTime;

    // 速度の積分はApplyGravityで行うため、ここでは同じフレームの加速度分だけを加える。
    // これによりジャンプ軌道がフレームレートで変化しにくくなる。
    if (applyGravity)
    {
        movement.y += 0.5f * gravityY * deltaTime * deltaTime;
    }

    return movement;
}
