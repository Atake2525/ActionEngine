#include "PlayerActionResolver.h"

void PlayerStateTransitionPlan::Add(PlayerStateId stateId)
{
    if (m_count >= m_stateIds.size())
    {
        return;
    }

    m_stateIds[m_count] = stateId;
    m_count++;
}

PlayerStateTransitionPlan PlayerActionResolver::Resolve(const PlayerActionContext& context)
{
    PlayerStateTransitionPlan plan;

    if (context.wantsToCrouch || context.needsCrouchForClearance)
    {
        plan.Add(PlayerStateId::Crouch);
    }
    else if (context.isOnGround)
    {
        plan.Add(PlayerStateId::Run);
    }
    else
    {
        plan.Add(PlayerStateId::AirControl);
    }

    // よじ登りの優先順位は維持し、壁ジャンプは壁への接触だけで選択する。
    // 一度のジャンプ入力で複数の踏み切り処理を実行しない。
    if (context.jumpRequested)
    {
        if (context.isClimbing)
        {
            plan.Add(PlayerStateId::Climbing);
        }
        else if (context.isTouchingWall)
        {
            plan.Add(PlayerStateId::WallJump);
        }
        else if (context.isOnGround)
        {
            plan.Add(PlayerStateId::Jump);
        }
    }

    return plan;
}
