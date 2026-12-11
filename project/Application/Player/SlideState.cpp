#include "SlideState.h"
#include "Player.h"
#include "PlayerMovementCalculator.h"
#include "MathUtility.h"

#include <algorithm>

void SlideState::Enter(Player& player) {
    player.m_slideTimer = 0.0f;
    player.m_horizontalVelocity.y = 0.0f;

    // 開始フレームの衝突判定から低い姿勢にする。
    player.m_crouchTimer = 1.0f;
    player.m_crouchHeight = player.m_crouchHeightOffset;
    player.m_playerAABB.max.y = player.m_playerAABB.min.y
        + player.m_playerHeight + player.m_crouchHeight;
}

void SlideState::Update(Player& player) {
    player.m_slideTimer += std::max(player.m_delta, 0.0f);
    player.m_horizontalVelocity = PlayerMovementCalculator::CalculateSlideVelocity(
        player.m_horizontalVelocity, player.m_slideDeceleration, player.m_delta);
    player.m_playerSpeed = Math::Length(player.m_horizontalVelocity);
}

void SlideState::Exit(Player& player) {
}
