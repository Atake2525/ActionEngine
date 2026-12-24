#include "TutorialStage.h"
#include "DebugUI.h"
#include "JsonLoader.h"
#include "WinApp.h"
#include "CollisionManager.h"
#include "Light.h"
#include "Player.h"
#include "OffscreenRendering.h"
#include "FadeManager.h"
#include <functional>
#include "SceneManager.h"
#include "ModelManager.h"
#include "EngineContext.h"

using namespace std;

void TutorialStage::SetContext(AppContext& context)
{
    BaseStage::SetContext(context);
}

void TutorialStage::Initialize(Player* player, Camera* camera)
{
    AppContext& ctx = *m_pContext;
    ctx.engine.graphics.offScreen.SetGrayscaleColor(GRAYSCALE_SEPIA);

    ctx.engine.assets.json.LoadJson(kStagePath, GetJsonName(), false);

    // ステージオブジェクトの初期化
    m_pStageObject = ctx.game.object3dFactory.Create();
    Model* model = ctx.engine.assets.models.LoadModel("Resources/Model/obj/Stage/TutorialStage3", "Model.obj");
    m_pStageObject->SetModel(model);
#ifndef NDEBUG
    m_stageModel = model;
#endif
    m_pStageObject->SetEnableLighting(true);
    m_pStageObject->Update();

    m_pCollisionObject = ctx.game.object3dFactory.Create();
    model = ctx.engine.assets.models.LoadModel("Resources/Model/obj/Stage/TutorialStage3", "Collision.obj", false);
    m_pCollisionObject->SetModel(model);
    m_pCollisionObject->Update();
    
    ctx.world.collision.AddCollision(m_pCollisionObject.get());

m_player = player;
    m_camera = camera;
    m_pGoal = make_unique<Goal>();
    m_pGoal->SetContext(ctx);
    m_pGoal->Initialize(GetJsonName(), player);
    LoadPlacement();
}

void TutorialStage::LoadPlacement() {
    auto& ctx = *m_pContext;
    m_pMoveObject = make_unique<MoveObject>();
    m_pMoveObject->SetContext(ctx);
    m_pMoveObject->Initialize(GetJsonName());

    m_grass.clear();
    for (const auto& data : ctx.engine.assets.json.GetJsonData(GetJsonName(), "grass")) {
        auto glass = make_unique<Grass>();
        glass->SetContext(ctx);
        glass->SetPlayer(*m_player);
        glass->Initialize(data.transform);
        m_grass.push_back(std::move(glass));
    }
}

#ifndef NDEBUG
bool TutorialStage::UpdateEditor(bool cursorShown) {
    auto& ctx = *m_pContext;
    auto& input = ctx.engine.platform.input;
    if (input.TriggerKey(DIK_F4)) {
        DebugUI::Show();
        if (m_editor.IsActive()) {
            m_editor.RequestClose();
        } else {
            if (m_pGoal->IsGoal() || ctx.engine.presentation.fade.IsFade()) return false;
            m_editor.Open(ctx, *m_camera, *m_stageModel, kStagePath);
            input.ShowMouseCursor(true);
            m_scanRadius = ctx.world.light.GetScanRadius();
            ctx.world.light.SetRadius(1000.0f);
            m_pStageObject->SetCamera(&m_editor.GetCamera());
            ctx.world.skyBox.SetCamera(&m_editor.GetCamera());
        }
    } else if (!m_editor.IsActive()) {
        return false;
    }

    m_editor.Update();
    if (m_editor.IsActive()) {
        m_pStageObject->Update();
        ctx.world.skyBox.Update(ctx.world.light);
        ctx.engine.graphics.offScreen.UpdateMotionBlurCamera(m_editor.GetCamera(), true);
        return true;
    }

    input.ShowMouseCursor(cursorShown);
    ctx.world.light.SetRadius(m_scanRadius);
    m_pStageObject->SetCamera(m_camera);
    ctx.world.skyBox.SetCamera(m_camera);
    ctx.engine.graphics.offScreen.UpdateMotionBlurCamera(*m_camera, true);
    if (m_editor.NeedsReload()) {
        ctx.engine.assets.json.LoadJson(kStagePath, GetJsonName(), true);
        m_pGoal->LoadObjects(GetJsonName());
        LoadPlacement();
    }
    return false;
}
#endif

std::string TutorialStage::GetJsonName()
{
    return "TutorialStage";
}

void TutorialStage::Update()
{
    AppContext& ctx = *m_pContext;
#ifndef NDEBUG
    if (ctx.engine.platform.input.TriggerKey(DIK_RETURN))
    {
        m_pGoal->SetGoal();
    }
#endif // !NDEBUG

    if (m_player->GetTransform().position.y < -120.0f)
    {
        ctx.engine.presentation.fade.FadeOut(0.5f);

        std::function func = [this]() {
            m_pContext->engine.graphics.offScreen.SetGrayscaleIntensity(0.0f);
            m_pContext->game.sceneManager.SetNextScene("GAMESCENE");
            };

        ctx.engine.presentation.fade.SetFinishedFadeFunction(func);
    }

    m_pStageObject->Update();

    m_pMoveObject->Update();

    m_pGoal->Update();

    for (auto& glass : m_grass) glass->Update();
}

void TutorialStage::DrawObject3d()
{
    m_pStageObject->Draw();
#ifndef NDEBUG
    if (m_editor.IsActive()) {
        m_editor.Draw();
        return;
    }
#endif
    m_pMoveObject->Draw();
    m_pGoal->DrawGoalObject();
    for (auto& glass : m_grass) glass->Draw();
}

void TutorialStage::DrawFrontSprite() {}

void TutorialStage::DrawBackSprite()
{
    m_pGoal->DrawResult();
}

void TutorialStage::Finalize()
{
    AppContext& ctx = *m_pContext;
    if (m_pCollisionObject)
    {
        ctx.world.collision.DeleteCollision(m_pCollisionObject.get());
    }
    ctx.engine.assets.json.DeleteJson("TutorialStage");
}
