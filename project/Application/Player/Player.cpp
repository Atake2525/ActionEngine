#include "Player.h"
#include "JsonLoader.h"
#include "Camera.h"
#include "Input.h"
#include "ImGuiManager.h"
#include "DebugUI.h"
#include "MathUtility.h"
#include "GameTime.h"
#include "CollisionManager.h"
#include <algorithm>
#include <cmath>
#include "EasingUtility.h"
#include <thread>
#include "SettingManager.h"
#include "SceneManager.h"
#include "ModelManager.h"
#include "RunState.h"
#include "JumpState.h"
#include "CrouchState.h"
#include "SlideState.h"
#include "ClimbingState.h"
#include "WallJumpState.h"
#include "AirControlState.h"
#include "PlayerActionResolver.h"
#include "PlayerMovementCalculator.h"
#include "EngineContext.h"


using namespace std;

namespace
{
    constexpr char kWalkSoundPath[] = "Resources/sound/walk_sound.wav";
    constexpr char kWalkSoundName[] = "walk_sound";
    constexpr float kPi = 3.14159265358979323846f;
}


Player::~Player()
{
    if (m_pContext)
    {
        m_pContext->world.collision.DeleteCollisionTarget("Player");
    }
}

void Player::Initialize(Camera* camera, const std::string& jsonName)
{
    AppContext& context = *m_pContext;
    context.engine.assets.audio.LoadWave(kWalkSoundPath, kWalkSoundName);

    // カメラのセット
    m_pCamera = camera;
    // カメラの初期設定
    m_pCamera->SetFovY(m_fovDefault);
    m_fov = m_fovDefault;
    m_fovBefore = m_fov;
    m_fovAfter = m_fovDefault;
    m_orbitCameraParam.distance = 1.7f;

    // JsonDataからステージ情報を取得してプレイヤーの初期位置とゴールの位置を設定する処理
    if (context.engine.assets.json.CheckJsonLoaded(jsonName))
    {
        // スタート地点の取得
        vector<JsonData> data = context.engine.assets.json.GetJsonData(jsonName, "startpoint");
        // スタート地点が設定されていない又はjsonが読み込めなかった場合はデフォルト位置を使用
        if (!data.empty())
        {
            m_transform = data[0].transform;
        }
    }

    Model* model = context.engine.assets.models.LoadModel("Resources/Model/obj/Player", "PlayerCollision.obj", false);
    // プレイヤーモデルの初期化
    m_pModel = context.game.object3dFactory.Create();
    m_pModel->SetModel(model);
    m_pModel->SetTransform(m_transform);
    //m_pModel->CreateCapsule();
    
    std::string modelDirectoryPath = "Resources/Model/gltf/hand";
    model = context.engine.assets.models.LoadModel(modelDirectoryPath, "hand_idle.gltf", true);
    model->AddAnimation(modelDirectoryPath, "hand_run.gltf", "run");
    model->AddAnimation(modelDirectoryPath, "hand_crouch.gltf", "crouch");
    model->AddAnimation(modelDirectoryPath, "hand_jump.gltf", "jump");
    //model->AddAnimation(modelDirectoryPath, "fall.gltf", "fall");
    //model->AddAnimation(modelDirectoryPath, "sneak.gltf", "sneak");
    m_pDrawModel = context.game.object3dFactory.Create();
    m_pDrawModel->SetModel(model);
    m_pDrawModel->ToggleStartAnimation();

    m_playerAABB = m_pModel->GetAABB();
    m_playerAABB += m_transform.position;
    m_playerHeight = AABB::GetSize(m_playerAABB).y;
    context.world.collision.AddCollisionTarget(m_playerAABB, "Player");

    // カメラの高さをモデルの高さに合わせて調整 (ちょっとだけ低くする)
    m_cameraBaseTransform.position.y = m_playerAABB.max.y - m_transform.position.y - AABB::GetSize(m_playerAABB).y * m_eyeHeight;

    // コントロールモードの初期設定
    if (context.engine.platform.input.IsConnectedController())
    {
        m_controlMode = ControlMode::Gamepad;
    }
    else
    {
        m_controlMode = ControlMode::KeyboardMouse;
    }

    m_pInput = &context.engine.platform.input;

    // デバッグ用の初期設定
#ifndef NDEBUG
    m_pInput->ShowMouseCursor(true);
#else
    m_pInput->ShowMouseCursor(false);
#endif // !NDEBUG
    m_pCurrentState = std::make_unique<RunState>();
    m_pCurrentState->Enter(*this);

    Update();
}

void Player::Update()
{
    if (!m_IsFreeze)
    {
        m_transform = m_pModel->GetTransform();
        m_playerAABB = m_pModel->GetAABB();

        m_delta = m_pContext->engine.platform.time.GetDeltaTime();
        m_actualHorizontalSpeed = 0.0f;

        m_fov = m_pCamera->GetfovY();

#ifndef NDEBUG

        if (m_pInput->TriggerKey(DIK_F3))
        {
            m_debugMode = !m_debugMode;
            if (m_debugMode && DebugUI::IsVisible()) ImGui::SetNextWindowFocus();
        }
        if (m_debugMode)
        {
            // デバッグUIの更新
            UpdateDebugUI();
        }
#endif // !NDEBUG

#ifndef NDEBUG
        // デバッグビルドの処理

        if (m_godMode)
        {
            MovementGodMode();
        }
        else
        {
            // 入力の処理
            HandleInput();
            // 状態の更新
            UpdateState();
            // 回転処理
            Rotate();
            // 移動処理
            Move();
            ApplyCollision();

            // 重力の適用
            ApplyGravity();
        }

#else
        // リリースモードの処理

        // 入力の処理
        HandleInput();
        // 状態の更新
        UpdateState();
        // 回転処理
        Rotate();
        // 移動処理
        Move();
        ApplyCollision();

        // 重力の適用
        ApplyGravity();
#endif // !NDEBUG

        UpdateModelAnimation();

        m_transform.rotate += m_velocity.rotate;
        m_pModel->SetTransform(m_transform);

        m_pDrawModel->SetTransform(m_transform);
        Math::Vector3 modelRotate = m_cameraBaseTransform.rotate;
        m_pDrawModel->SetPosition({ m_transform.position.x, m_transform.position.y + m_cameraBaseTransform.position.y, m_transform.position.z });
        modelRotate.x = 0.0f;
        m_pDrawModel->SetRotate(modelRotate);
        ApplyCameraEffect();
        m_pModel->Update();
        m_pCamera->SetTransform(m_cameraBaseTransform + m_cameraEffectTransform);
        m_orbitCameraParam.target = { m_transform.position.x, m_transform.position.y + m_cameraHeight, m_transform.position.z };
        m_orbitCameraParam.pitch = m_cameraBaseTransform.rotate.x;
        m_orbitCameraParam.yaw = m_cameraBaseTransform.rotate.y;
        UpdateCameraParent();
    }
}

void Player::ChangeState(std::unique_ptr<PlayerBaseState> nextState)
{
    if (m_pCurrentState && nextState && nextState->GetStateId() == m_pCurrentState->GetStateId())
    {
        return;
    }

    if (m_pCurrentState)
    {
        m_pCurrentState->Exit(*this);
    }

    m_pCurrentState = std::move(nextState);

    if (m_pCurrentState)
    {
        m_pCurrentState->Enter(*this);
    }
}

void Player::UpdateModel() {
    m_pDrawModel->Update();
}

void Player::Draw()
{
    m_pDrawModel->Draw();
}

void Player::UpdateState()
{
    // 前回の状態を保存
    m_statePre = m_state;

    // モデルの立ち姿勢のAABBを、現在のしゃがみ高さに合わせる。
    m_playerAABB.max.y = m_playerAABB.min.y + m_playerHeight + m_crouchHeight;



    // よじ登り中はClimbingに固定する
    if (m_isClimbingMotion)
    {
        m_canClimbing = false;
        m_onGround = true;
        m_state = WalkState::Idle;
        return;
    }

    if (m_onGround)
    {
        int statePoint = static_cast<int>(Math::Sign((Math::Sign(m_command.move.x) * m_command.move.x) + (Math::Sign(m_command.move.y) * m_command.move.y)));
        m_state = static_cast<WalkState>(statePoint);
    }
    // よじ登りができるかの確認
    m_canClimbing = CanClimbing();

    // 空中判定(地面からの距離が一定以上離れているか)
    float groundDistance = m_pContext->world.collision.GetMaxGroundDistanceForAABB(m_playerAABB);
    if (groundDistance > 0.2f && m_onGround)
    {
        m_onGround = false;
        m_state = WalkState::Falling;
    }
    // 地面空の高さがほぼ0になっていれば地上判定を行う
    if (!m_onGround && m_verticalVelocity <= 0.0f && groundDistance <= 0.01f)
    {
        m_onGround = true;
        m_verticalVelocity = 0.0f;
    }
    if (m_onGround)
    {
        m_wallJumpControlTimer = 0.0f;
    }

    const bool wantsToCrouch = m_command.crouch && !m_isClimbing;
    const bool needsCrouchForClearance = m_crouchTimer > 0.0f && !CanUncrouch();

    UpdateActionState(wantsToCrouch, needsCrouchForClearance);

}

void Player::UpdateActionState(bool wantsToCrouch, bool needsCrouchForClearance)
{
    UpdateWallContact();

    // よじ登りの開始を確認する
    if (m_command.jump && m_canClimbing && !m_isClimbingMotion && !m_isClimbing)
    {
        m_isClimbing = true;
    }

    PlayerActionContext actionContext;
    actionContext.isTouchingWall = Math::Length(m_wallJumpNormal) > 0.0f;
    actionContext.isOnGround = m_onGround;
    actionContext.wantsToCrouch = wantsToCrouch;
    actionContext.needsCrouchForClearance = needsCrouchForClearance;
    actionContext.jumpRequested = m_command.jump;
    actionContext.isClimbing = m_isClimbing;

    const bool isRunning = m_pCurrentState && m_pCurrentState->GetStateId() == PlayerStateId::Run;
    const float slideSpeed = Math::Length(Math::Vector3{
        m_horizontalVelocity.x, 0.0f, m_horizontalVelocity.z });
    const bool movingIntoWall = Math::Dot(m_horizontalVelocity, m_wallJumpNormal) < -0.0001f;
    actionContext.slideRequested = isRunning && m_command.crouchPressed
        && slideSpeed >= m_slideStartSpeed && slideSpeed > m_slideEndSpeed && !movingIntoWall;
    actionContext.isSliding = m_pCurrentState && m_pCurrentState->GetStateId() == PlayerStateId::Slide;
    actionContext.canContinueSliding = slideSpeed > m_slideEndSpeed
        && m_slideTimer < m_slideMaxTime && !movingIntoWall;

    const PlayerStateTransitionPlan plan = PlayerActionResolver::Resolve(actionContext);
    ApplyStateTransitionPlan(plan);
}

void Player::ApplyStateTransitionPlan(const PlayerStateTransitionPlan& plan)
{
    // Stateの優先度に応じて切り替える
    for (std::size_t index = 0; index < plan.GetCount(); index++)
    {
        const PlayerStateId stateId = plan.GetStateId(index);

        if (stateId == PlayerStateId::Run)
        {
            ChangeState(std::make_unique<RunState>());
        }
        else if (stateId == PlayerStateId::Crouch)
        {
            ChangeState(std::make_unique<CrouchState>());
        }
        else if (stateId == PlayerStateId::Slide)
        {
            ChangeState(std::make_unique<SlideState>());
        }
        else if (stateId == PlayerStateId::Jump)
        {
            ChangeState(std::make_unique<JumpState>());
        }
        else if (stateId == PlayerStateId::WallJump)
        {
            ChangeState(std::make_unique<WallJumpState>());
        }
        else if (stateId == PlayerStateId::Climbing)
        {
            ChangeState(std::make_unique<ClimbingState>());
        }
        else if (stateId == PlayerStateId::AirControl)
        {
            ChangeState(std::make_unique<AirControlState>());
        }
    }
}

AABB Player::GetWallContactAABB() const
{
    // 水平面だけを少し広げ、押し出し後に接している壁も取得する。
    // 判定は現在位置を使い、前フレームの移動量や視線・落下方向には依存しない。
    AABB contactAABB = m_playerAABB;
    contactAABB.min.x -= m_wallContactDistance;
    contactAABB.min.z -= m_wallContactDistance;
    contactAABB.max.x += m_wallContactDistance;
    contactAABB.max.z += m_wallContactDistance;
    return contactAABB;
}

void Player::UpdateWallContact()
{
    const std::vector<AABB> collisions =
        m_pContext->world.collision.GetCollisionObjectAABBsForAABB(GetWallContactAABB());
    m_wallJumpNormal = PlayerMovementCalculator::CalculateWallContactNormal(
        m_playerAABB, collisions, m_wallContactDistance);
}

bool Player::CanUncrouch()
{
    // 現在の頭頂部から立ち状態の頭頂部までに障害物があるかを確認する
    AABB headroomAABB = m_playerAABB;
    headroomAABB.min.y = m_playerAABB.min.y + m_playerHeight + m_crouchHeight;
    headroomAABB.max.y = m_playerAABB.min.y + m_playerHeight;

    if (headroomAABB.min.y >= headroomAABB.max.y)
    {
        return true;
    }

    const std::vector<AABB> collisions =
        m_pContext->world.collision.GetCollisionObjectAABBsForAABB(headroomAABB);
    return collisions.empty();
}

const bool Player::CanClimbing()
{
    AABB pAABB = m_playerAABB;
    pAABB += m_velocity.position;
    // 壁に当たっていなくても良い様にプレイヤーのAABBを大きくして判定する
    pAABB = AddSize(pAABB, m_canClimbingCheckSize);
    pAABB.min.y = m_playerAABB.min.y + m_velocity.position.y;
    pAABB.max.y = m_playerAABB.max.y + m_velocity.position.y;

    float groundObjectDist = m_pContext->world.collision.GetHeightToTopForAABB(pAABB);
    // プレイヤーの身長よりもある程度高くないと処理しないようにする
    float height = pAABB.max.y - pAABB.min.y;
    if (height / 3.0f > -groundObjectDist)
    {
        return false;
    }

    Math::Vector3 dir = m_pContext->world.collision.GetCollisionObjectDirectionForAABB(pAABB);
    Math::Vector3 cameraDir = {
        std::sin(m_cameraBaseTransform.rotate.y),
        0.0f,
        std::cos(m_cameraBaseTransform.rotate.y)
    };

    Math::Vector3 fsbsCameraDir;

    fsbsCameraDir.x = fabs(cameraDir.x);
    fsbsCameraDir.y = fabs(cameraDir.y);
    fsbsCameraDir.z = fabs(cameraDir.z);

    bool IsWatchingWall = false;
    // プレイヤーも壁の方向を向いているかを調べる
    if (dir.x < 0.0f && fsbsCameraDir.x * Math::Sign(cameraDir.x) < -fsbsCameraDir.z)
    {
        IsWatchingWall = true;
    }
    if (dir.x > 0.0f && cameraDir.x > fsbsCameraDir.z)
    {
        IsWatchingWall = true;
    }
    if (dir.z < 0.0f && fsbsCameraDir.z * Math::Sign(cameraDir.z) < -fsbsCameraDir.x)
    {
        IsWatchingWall = true;
    }
    if (dir.z > 0.0f && cameraDir.z > fsbsCameraDir.x)
    {
        IsWatchingWall = true;
    }

    // 壁の高さを見てm_climbingHeight以内だったらよじ登りできる
    if (m_climbingHeight < groundObjectDist && 0.0f > groundObjectDist && IsWatchingWall && m_state == WalkState::Falling)
    {
        return true;
    }


    return false;
}

void Player::HandleInput()
{
    const bool wasCrouching = m_command.crouch;
    auto keyBind = m_pContext->game.sceneManager.GetSettingManager().GetKeyConfig();
    // 移動入力のリセット
    m_command.move = Math::Vector2::Zero;

    switch (m_controlMode)
    {
    case Player::ControlMode::KeyboardMouse:
        // キー入力による移動
        m_command.move.y += m_pInput->PushKeyInt(keyBind.keyboardConfig.GetAction(Setting::Action::MoveForward));
        m_command.move.y += -m_pInput->PushKeyInt(keyBind.keyboardConfig.GetAction(Setting::Action::MoveBack));
        m_command.move.x += -m_pInput->PushKeyInt(keyBind.keyboardConfig.GetAction(Setting::Action::MoveLeft));
        m_command.move.x += m_pInput->PushKeyInt(keyBind.keyboardConfig.GetAction(Setting::Action::MoveRight));

        m_command.jump = m_pInput->TriggerKeyInt(keyBind.keyboardConfig.GetAction(Setting::Action::Jump)) != 0;
        m_command.crouch = m_pInput->PushKeyInt(keyBind.keyboardConfig.GetAction(Setting::Action::Crouch)) != 0;
        m_command.eye = m_pInput->GetMouseVel3() * keyBind.sensitivity.mouse * 0.01f;
        break;
    case Player::ControlMode::Gamepad:
        // ジョイスティック入力による移動
        m_command.move = m_pInput->GetLeftJoyStickVelocity();
        m_command.move.y *= -1.0f;

        // gamepadはDPadやスティックの入力の可能性もあるので対応する
        m_command.jump = m_pInput->TriggerButton(keyBind.controllerConfig.GetControllerAction(Setting::Action::Jump)) != 0;
        m_command.crouch = m_pInput->PushButton(keyBind.controllerConfig.GetControllerAction(Setting::Action::Crouch)) != 0;
        m_command.eye = m_pInput->GetRightJoyStickVelocity() * keyBind.sensitivity.controller * 0.1f;
    }
    // キーボード・ゲームパッド共通で、押した瞬間だけ開始を許可する。
    m_command.crouchPressed = m_command.crouch && !wasCrouching;

    if (keyBind.sensitivity.invertX)
    {
        m_command.eye.x *= -1.0f;
    }
    if (keyBind.sensitivity.invertY)
    {
        m_command.eye.y *= -1.0f;
    }


}

void Player::Rotate() {
    // 視点の回転
    m_cameraBaseTransform.rotate.x += m_command.eye.y;
    m_cameraBaseTransform.rotate.y += m_command.eye.x;

    m_cameraBaseTransform.rotate.x = std::clamp(m_cameraBaseTransform.rotate.x, Math::SwapRadian(-90.0f), Math::SwapRadian(90.0f));

}

void Player::Move() {

    if (m_pCurrentState)
    {
        m_pCurrentState->Update(*this);
    }



    // 空中制御を適用
    UpdateVelocity();

    m_playerAABB.max.y = m_playerAABB.min.y + m_playerHeight + m_crouchHeight;
}

void Player::HorizontalMove(float speed, float accelerationTime) {
    // 踏み切り直後の反発速度が通常移動で即座に上書きされることを防ぐ。
    if (m_wallJumpControlTimer > 0.0f)
    {
        m_wallJumpControlTimer = std::max(m_wallJumpControlTimer - m_delta, 0.0f);
        m_playerSpeed = Math::Length(m_horizontalVelocity);
        return;
    }

    // Y軸回転から前後左右の回転を取得する
    Math::Vector3 forward = {
        std::sin(m_cameraBaseTransform.rotate.y),
        0.0f,
        std::cos(m_cameraBaseTransform.rotate.y)
    };
    Math::Vector3 right = {
        std::cos(m_cameraBaseTransform.rotate.y),
        0.0f,
        -std::sin(m_cameraBaseTransform.rotate.y)
    };
    // 移動方向を作る
    Math::Vector3 inputDir = right * m_command.move.x + forward * m_command.move.y;
    m_horizontalVelocity = PlayerMovementCalculator::CalculateHorizontalVelocity(
        inputDir,
        m_horizontalVelocity,
        speed,
        accelerationTime,
        m_delta);

    m_playerSpeed = Math::Length(m_horizontalVelocity);

}

void Player::StartClimbing()
{
    // よじ登りの最終地点などの計算
    float height = m_playerAABB.max.y - m_playerAABB.min.y;

    AABB pAABB = m_playerAABB + m_velocity.position;
    pAABB = AddSize(pAABB, m_canClimbingCheckSize);
    pAABB.min.y = m_playerAABB.min.y;
    pAABB.max.y = m_playerAABB.max.y;

    Math::Vector3 cameraDir = m_pCamera->GetDirection();
    Math::Vector3 fabsCameraDir = cameraDir;

    fabsCameraDir.x = fabs(fabsCameraDir.x);
    fabsCameraDir.y = fabs(fabsCameraDir.y);
    fabsCameraDir.z = fabs(fabsCameraDir.z);

    if (fabsCameraDir.x > fabsCameraDir.z)
    {
        cameraDir = { 1.0f * Math::Sign(cameraDir.x), 0.0f, 0.0f };
    }
    if (fabsCameraDir.z > fabsCameraDir.x)
    {
        cameraDir = { 0.0f, 0.0f, 1.0f * Math::Sign(cameraDir.z) };
    }

    AABB colObj = m_pContext->world.collision.GetObjectForCollisionDirection(pAABB, cameraDir);

    Math::Vector3 rePairPosition = Math::Vector3::Zero;
    if (cameraDir.x != 0.0f)
    {
        if (cameraDir.x > 0.0f)
        {
            rePairPosition.x = m_transform.position.x - colObj.min.x;
        }
        if (cameraDir.x < 0.0f)
        {
            rePairPosition.x = m_transform.position.x - colObj.max.x;
        }
    }
    if (cameraDir.z != 0.0f)
    {
        if (cameraDir.z > 0.0f)
        {
            rePairPosition.z = m_transform.position.z - colObj.min.z;
        }
        if (cameraDir.z < 0.0f)
        {
            rePairPosition.z = m_transform.position.z - colObj.max.z;
        }
    }

    float groundObjectDist = m_pContext->world.collision.GetHeightToTopForAABB(pAABB);
    rePairPosition.y = groundObjectDist;

    m_climbingStartPosition = m_transform.position;
    m_climbingEndPosition = m_transform.position - rePairPosition;
    m_climbingTopPosition = m_climbingStartPosition + ((m_climbingEndPosition - m_climbingStartPosition) * 0.35f);
    m_climbingTopPosition.y = max(m_climbingStartPosition.y, m_climbingEndPosition.y) + max(height * 0.15f, 0.35f);

    m_climbingTimer = 0.0f;
    m_climbingStep = 0;
    m_isClimbingMotion = true;
    m_state = WalkState::Idle;
    m_wallJumpNormal = Math::Vector3::Zero;
    m_wallJumpControlTimer = 0.0f;
    m_velocity.position = Math::Vector3::Zero;
    m_horizontalVelocity = Math::Vector3::Zero;
    m_verticalVelocity = 0.0f;
}

void Player::Climbing()
{
    // よじ登りの動作処理
    // Stepが進むと完了時間を早める
    m_climbingTimer += m_delta / m_climbingTime * float(m_climbingStep + 1);
    float t = clamp(m_climbingTimer, 0.0f, 1.0f);
    Math::Vector3 climbingPosition = Math::Vector3::Zero;

    if (m_climbingStep == 0)
    {
        climbingPosition = EaseInOut(m_climbingStartPosition, m_climbingTopPosition, t);
    }
    else if (m_climbingStep == 1)
    {
        climbingPosition = Math::Lerp(m_climbingTopPosition, m_climbingEndPosition, t);
    }

    Math::Vector3 moveDelta = climbingPosition - m_transform.position;
    m_transform.position = climbingPosition;
    m_playerAABB += moveDelta;
    m_velocity.position = Math::Vector3::Zero;
    m_horizontalVelocity = Math::Vector3::Zero;
    m_verticalVelocity = 0.0f;
    m_playerSpeed = 0.0f;
    m_onGround = true;

    if (t >= 1.0f)
    {
        if (m_climbingStep == 1)
        {
            m_isClimbingMotion = false;
            m_onGround = false;
            m_isClimbing = false;
            ChangeState(std::make_unique<RunState>());
        }
        m_climbingTimer = 0.0f;
        m_climbingStep++;
    }

}

void Player::JumpStart()
{
    if (m_onGround) // 設置状態のジャンプ処理
    {
        m_verticalVelocity = PlayerMovementCalculator::CalculateJumpVelocity(m_gravity.y, m_jumpHeight);
        m_onGround = false;
    }
}

void Player::WallJumpStart()
{
    if (Math::Length(m_wallJumpNormal) <= 0.0f)
    {
        return;
    }

    m_verticalVelocity = PlayerMovementCalculator::CalculateJumpVelocity(m_gravity.y, m_jumpHeight);

    // 壁へ向かう速度を除去してから、壁の外向きに一定の速度を与える。
    // 接線方向の速度は維持する。
    const float normalVelocity = Math::Dot(m_horizontalVelocity, m_wallJumpNormal);
    m_horizontalVelocity += m_wallJumpNormal * (m_wallJumpHorizontalSpeed - normalVelocity);
    m_wallJumpControlTimer = m_wallJumpControlTime;
    m_onGround = false;
    m_state = WalkState::Falling;
}

void Player::ApplyCollision()
{
    m_pContext->world.collision.UpdateCollisionTarget(m_playerAABB, "Player");
    m_pContext->world.collision.Update("Player");
    m_transform.position += m_velocity.position;
    Math::Vector3 penetration = m_pContext->world.collision.GetPenetration();
    m_transform.position -= penetration;
    m_playerAABB -= penetration;

    const Math::Vector3 actualMovement = m_velocity.position - penetration;
    const Math::Vector3 actualHorizontalMovement = { actualMovement.x, 0.0f, actualMovement.z };
    m_actualHorizontalSpeed = Math::Length(actualHorizontalMovement) / max(m_delta, 0.0001f);
}

void Player::ApplyGravity()
{
    // 重力の適用処理の実装
    if (!m_onGround)
    {
        const float groundDistance = m_pContext->world.collision.GetMaxGroundDistanceForAABB(m_playerAABB);
        m_verticalVelocity = PlayerMovementCalculator::CalculateFallVelocity(
            m_verticalVelocity,
            m_gravity.y,
            groundDistance,
            m_delta);
    }
}

void Player::UpdateVelocity()
{
    // 移動方向の計算
    const bool applyGravity = !m_onGround;
    m_velocity.position = PlayerMovementCalculator::CalculateFrameMovement(
        m_horizontalVelocity,
        m_verticalVelocity,
        m_gravity.y,
        applyGravity,
        m_delta);
    m_playerAABB += m_velocity.position;
}

void Player::UpdateCameraParent() {
    // カメラのParent設定処理の実装
    m_pCamera->SetParent(m_pModel->GetWorldMatrix());
}

void Player::UpdateCameraFov() {
    // Fov変更処理の実装
    m_fov = m_pCamera->GetfovY();
    m_fovPre = m_fov;

    // 浮動小数点の誤差で最高速度判定を逃さないよう、わずかに余裕を持たせる
    constexpr float kRunFovSpeedThreshold = 0.99f;

    // 移動速度がダッシュ速度ならFovを広げる
    if (m_playerSpeed >= m_runSpeed * kRunFovSpeedThreshold && !m_isRunFov)
    {
        m_fovChangeTimer = 0.0f;
        m_fovBefore = m_fov;
        m_fovAfter = m_fovRun;
        m_isRunFov = true;
    }
    if (m_isRunFov && m_playerSpeed == 0.0f)
    {
        m_fovChangeTimer = 0.0f;
        m_fovBefore = m_fov;
        m_fovAfter = m_fovDefault;
        m_isRunFov = false;
    }
    m_fovChangeTimer += m_pContext->engine.platform.time.GetDeltaTime() / m_fovChangeTime;
    m_fovChangeTimer = clamp(m_fovChangeTimer, 0.0f, 1.0f);
    m_fov = Math::Lerp(m_fovBefore, m_fovAfter, m_fovChangeTimer);
    // 計算結果をカメラにセット
    m_pCamera->SetFovY(m_fov);
}

void Player::UpdateCrouchCamera() {
    // 入力を離しても頭上に空間がなければ、カメラと当たり判定を戻さない
    const bool isSliding = m_pCurrentState && m_pCurrentState->GetStateId() == PlayerStateId::Slide;
    const bool shouldCrouch =
        isSliding || m_command.crouch || (m_crouchTimer > 0.0f && !CanUncrouch());

    if (shouldCrouch)
    {
        m_crouchTimer += m_delta / m_crouchTime;
    }
    else
    {
        m_crouchTimer -= m_delta / m_crouchTime;
    }

    m_crouchTimer = clamp(m_crouchTimer, 0.0f, 1.0f);
    m_crouchHeight = Math::Lerp(0.0f, m_crouchHeightOffset, m_crouchTimer);

    // Crouch時のカメラの高さ変更処理の実装
    m_crouchCameraOffsetY = m_crouchHeight + m_cameraHeight;
    m_cameraBaseTransform.position.y = m_crouchCameraOffsetY;
}

void Player::UpdateHeadBob() {
    // 滑走中は歩行による上下動と足音を止める。
    if (m_pCurrentState && m_pCurrentState->GetStateId() == PlayerStateId::Slide)
    {
        m_cameraEffectTransform.position.y = 0.0f;
        return;
    }
    // テスト実装

    const float horizontalSpeed = Math::Length(Math::Vector3{
        m_horizontalVelocity.x,
        0.0f,
        m_horizontalVelocity.z
        });

    float speedRate = clamp(horizontalSpeed / m_runSpeed, 0.0f, 1.0f);

    // 停止中でも上下し、移動時ほど速くする
    const float idleFrequency = 1.5f;
    const float moveFrequency = 10.0f;
    float frequency = Math::Lerp(idleFrequency, moveFrequency, speedRate);

    // 停止中は小さく、移動中は少し大きくする
    const float idleAmplitude = 0.015f;
    const float moveAmplitude = 0.08f;
    float amplitude = Math::Lerp(idleAmplitude, moveAmplitude, speedRate);

    const float previousHeadBobTimer = m_headBobTimer;
    m_headBobTimer += m_delta * frequency;

    // sin波の極値は PI / 2 から PI 間隔で現れる。
    // 前フレームから極値をまたいだタイミングで歩行音を再生する。
    constexpr float kFirstExtremum = kPi * 0.5f;
    const float previousExtremumIndex = std::floor((previousHeadBobTimer - kFirstExtremum) / kPi);
    const float currentExtremumIndex = std::floor((m_headBobTimer - kFirstExtremum) / kPi);
    constexpr float kWalkSoundMinSpeedRate = 0.05f;
    const bool shouldPlayWalkSound =
        m_onGround && m_actualHorizontalSpeed >= m_runSpeed * kWalkSoundMinSpeedRate;
    if (shouldPlayWalkSound && currentExtremumIndex > previousExtremumIndex)
    {
        m_pContext->engine.assets.audio.Play(kWalkSoundName);
    }

    float bobY = std::sin(m_headBobTimer) * amplitude;

    // カメラへ反映
    m_cameraEffectTransform.position.y = bobY;
}

void Player::ApplyCameraEffect()
{
    UpdateCrouchCamera();
    UpdateCameraFov();
    UpdateHeadBob();

}

void Player::UpdateModelAnimation() {
    if (m_pInput->TriggerKey(DIK_T))
    {
        return;
    }

    const std::string currentAnimationKey = m_pDrawModel->GetCurrentAnimationKey();
    std::string animName = currentAnimationKey;

    // WalkStateの更新タイミングに依存せず、確定した行動Stateから選ぶ。
    switch (m_pCurrentState->GetStateId())
    {
    case PlayerStateId::Run:
        if (m_playerSpeed != 0.0f)
        {
            animName = "run";
        }
        else
        {
            animName = "DefaultAnimation";
        }
        break;
    case PlayerStateId::Crouch:
        if (m_playerSpeed != 0.0f)
        {
            animName = "sneak";
        }
        else
        {
            animName = "crouch";
        }
        break;

    case PlayerStateId::Slide:
        animName = "crouch";
        break;
    case PlayerStateId::Jump:
    case PlayerStateId::WallJump:
        animName = "jump";
        break;
    case PlayerStateId::AirControl:
        if (m_verticalVelocity > 0.0f)
        {
            animName = "jump";
        }
        else
        {
            animName = "fall";
        }
        break;
    case PlayerStateId::Climbing:
        // 専用アニメーションがない行動は、State側の設定を維持する。
        break;
    }

    if (currentAnimationKey != animName)
    {
        m_pDrawModel->ChangePlayAnimation(animName);
    }
}

#ifndef NDEBUG
void Player::UpdateDebugUI() {
    DebugUI::Panel panel{ DebugUI::Player };
    if (!panel) return;

    static constexpr const char* movement[] = { "待機", "移動", "落下" };
    static constexpr const char* states[] = { "Run", "Crouch", "Jump", "WallJump", "Climbing", "AirControl", "Slide" };
    const char* current = m_pCurrentState ? states[static_cast<int>(m_pCurrentState->GetStateId())] : "-";
    ImGui::Text("状態  %s    動作  %s", current, movement[static_cast<int>(m_state)]);
    ImGui::TextDisabled("前の動作  %s    速度  %.2f", movement[static_cast<int>(m_statePre)], m_playerSpeed);
    if (ImGui::Checkbox("無敵移動 (God Mode)", &m_godMode) && !m_godMode) {
        m_cameraBaseTransform.position = Math::Vector3::Zero;
    }

    if (ImGui::CollapsingHeader("操作と接触", ImGuiTreeNodeFlags_DefaultOpen)) {
        const bool keyboard = m_controlMode == ControlMode::KeyboardMouse;
        ImGui::TextUnformatted(keyboard ? "キーボード・マウス" : "ゲームパッド");
        ImGui::SameLine();
        if (ImGui::SmallButton("操作切替")) {
            m_controlMode = keyboard ? ControlMode::Gamepad : ControlMode::KeyboardMouse;
        }
        ImGui::Checkbox("接地", &m_onGround);
        ImGui::SameLine();
        ImGui::Checkbox("登れる", &m_canClimbing);
        ImGui::SameLine();
        ImGui::Text("壁接触  %s", Math::Length(m_wallJumpNormal) > 0.0f ? "あり" : "なし");
        ImGui::DragFloat("しゃがみ高さ", &m_crouchHeight, 0.01f);
        ImGui::DragFloat("高さ補正", &m_crouchHeightOffset, 0.01f);
    }

    if (ImGui::CollapsingHeader("移動と姿勢")) {
        ImGui::Text("移動入力  %.2f, %.2f", m_command.move.x, m_command.move.y);
        ImGui::DragFloat("ジャンプ高さ", &m_jumpHeight, 0.01f, 0.0f, 10.0f);
        ImGui::DragFloat3("重力", &m_gravity.x, 0.1f, 0, 0, "%.2f");
        const auto& collision = m_pContext->world.collision;
        const float ground = collision.GetMaxGroundDistanceForAABB(m_playerAABB);
        const float nextGround = collision.GetGroundDistanceForAABB(m_playerAABB + m_velocity.position);
        ImGui::Text("地面まで  %.2f    移動先  %.2f", ground, nextGround);
        const auto& p = collision.GetPenetration();
        ImGui::Text("貫通量  %.2f, %.2f, %.2f", p.x, p.y, p.z);
        ImGui::Text("壁法線  %.2f, %.2f, %.2f", m_wallJumpNormal.x, m_wallJumpNormal.y, m_wallJumpNormal.z);
        if (ImGui::TreeNode("座標変換")) {
            ImGui::DragFloat3("位置", &m_transform.position.x, 0.1f, 0, 0, "%.2f");
            ImGui::DragFloat3("回転 (rad)", &m_transform.rotate.x, 0.1f, 0, 0, "%.2f");
            ImGui::Text("拡大率  %.2f, %.2f, %.2f", m_transform.scale.x, m_transform.scale.y, m_transform.scale.z);
            ImGui::TreePop();
        }
        if (ImGui::TreeNode("移動量")) {
            ImGui::DragFloat3("位置変化", &m_velocity.position.x, 0.1f);
            ImGui::DragFloat3("回転変化", &m_velocity.rotate.x, 0.1f);
            ImGui::Text("水平移動  %.3f", Math::Length({ m_velocity.position.x, 0.0f, m_velocity.position.z }));
            ImGui::TreePop();
        }
    }
    if (ImGui::CollapsingHeader("速度とスライディング")) {
        ImGui::Text("走り  %.2f    しゃがみ  %.2f", m_runSpeed, m_crounchSpeed);
        ImGui::Text("経過時間  %.2f 秒", m_slideTimer);
        ImGui::DragFloat("開始速度", &m_slideStartSpeed, 0.1f, 0.0f, 100.0f);
        ImGui::DragFloat("終了速度", &m_slideEndSpeed, 0.1f, 0.0f, 100.0f);
        ImGui::DragFloat("減速度", &m_slideDeceleration, 0.1f, 0.0f, 100.0f);
        ImGui::DragFloat("最大時間 (秒)", &m_slideMaxTime, 0.05f, 0.05f, 5.0f);
    }

    if (ImGui::CollapsingHeader("ゲームパッド")) {
        const auto left = m_pInput->GetLeftJoyStickPos2(0.0f) / 1000.0f;
        const auto right = m_pInput->GetRightJoyStickPos3(0.0f);
        ImGui::Text("左スティック  %.2f, %.2f", left.x, left.y);
        ImGui::Text("右スティック  %.2f, %.2f, %.2f", right.x, right.y, right.z);
    }

    if (ImGui::CollapsingHeader("プレイヤーカメラ")) {
        ImGui::DragFloat("高さ", &m_cameraHeight, 0.01f);
        ImGui::SliderFloat("現在の画角", &m_fov, 30.0f, 120.0f);
        ImGui::SliderFloat("通常時の画角", &m_fovDefault, 0.0f, 200.0f);
        ImGui::SliderFloat("走行時の画角", &m_fovRun, 0.0f, 200.0f);
        auto showTransform = [](const Transform& t) {
            ImGui::Text("位置  %.2f, %.2f, %.2f", t.position.x, t.position.y, t.position.z);
            ImGui::Text("回転  %.2f, %.2f, %.2f", t.rotate.x, t.rotate.y, t.rotate.z);
        };
        if (ImGui::TreeNode("基本姿勢")) {
            showTransform(m_cameraBaseTransform);
            ImGui::SeparatorText("変化量");
            showTransform(m_cameraVelocity);
            ImGui::TreePop();
        }
        if (ImGui::TreeNode("カメラ効果")) {
            showTransform(m_cameraEffectTransform);
            ImGui::TreePop();
        }
        if (ImGui::TreeNode("周回カメラ")) {
            const auto& target = m_orbitCameraParam.target;
            ImGui::Text("注視点  %.2f, %.2f, %.2f", target.x, target.y, target.z);
            ImGui::Text("ピッチ  %.2f    ヨー  %.2f", m_orbitCameraParam.pitch, m_orbitCameraParam.yaw);
            ImGui::DragFloat("距離", &m_orbitCameraParam.distance, 0.1f);
            ImGui::TreePop();
        }
    }
}

void Player::MovementGodMode()
{
    // 視点移動
    m_cameraBaseTransform.rotate.x += m_pInput->GetMouseVel2().y * 0.001f;
    m_cameraBaseTransform.rotate.y += m_pInput->GetMouseVel2().x * 0.001f;

    // 移動処理
    float delta = m_pContext->engine.platform.time.GetDeltaTime();
    Math::Vector3 moveDir = Math::Vector3::Zero;
    // キーボード移動
    moveDir.z += -m_pInput->PushKeyInt(DIK_S);
    moveDir.z += m_pInput->PushKeyInt(DIK_W);
    moveDir.x += -m_pInput->PushKeyInt(DIK_A);
    moveDir.x += m_pInput->PushKeyInt(DIK_D);
    m_cameraBaseTransform.position.y += m_pInput->PushKeyInt(DIK_SPACE);
    m_cameraBaseTransform.position.y += -m_pInput->PushKeyInt(DIK_LCONTROL);

    // 視点方向に移動
    Transform dir = Transform::Default;
    dir.rotate = m_cameraBaseTransform.rotate;
    Math::Vector3 moveVelocity = Math::TransformNormal(moveDir, Math::MakeAffineMatrix(dir));
    m_cameraVelocity.position = moveVelocity * delta * 20.0f;

    m_cameraBaseTransform.position += m_cameraVelocity.position;
}

#endif // !NDEBUG
