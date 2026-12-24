#include "BaseStage.h"
#include "Object3d.h"
#include "Sprite.h"
#include "MoveObject.h"
#include "Goal.h"

#include "Grass.h"
#ifndef NDEBUG
#include "StageEditor.h"
#endif

#pragma once
class TutorialStage : public BaseStage
{
public:
    void SetContext(AppContext& context) override;

    /// <summary>
    /// 初期化
    /// </summary>
    void Initialize(Player* player, Camera* camera) override;
    /// <summary>
    /// JsonNameの取得
    /// </summary>
    std::string GetJsonName() override;
    /// <summary>
    /// 更新処理
    /// </summary>
    void Update() override;
#ifndef NDEBUG
    bool UpdateEditor(bool cursorShown) override;
    bool IsEditing() const override { return m_editor.IsActive(); }
#endif
    /// <summary>
    /// 3Dオブジェクトの描画処理
    /// </summary>
    void DrawObject3d() override;
    /// <summary>
    /// 前景スプライトの描画処理
    /// </summary>
    void DrawFrontSprite() override;
    /// <summary>
    /// 背景スプライトの描画処理
    /// </summary>
    void DrawBackSprite() override;
    /// <summary>
    /// 終了処理
    /// </summary>
    void Finalize() override;

private:
    Player* m_player = nullptr;
    Camera* m_camera = nullptr;
    // ステージに必要なものの宣言
    std::unique_ptr<Object3d> m_pStageObject;
    std::unique_ptr<Object3d> m_pCollisionObject;
    std::unique_ptr<MoveObject> m_pMoveObject;
    std::unique_ptr<Goal> m_pGoal;
    std::vector<std::unique_ptr<Grass>> m_grass;
    void LoadPlacement();
    static constexpr const char* kStagePath = "Resources/Json/Stage/Tutorial3.json";
#ifndef NDEBUG
    ActionEngine::Editor::StageEditor m_editor;
    Model* m_stageModel = nullptr;
    float m_scanRadius = 0.0f;
#endif
};

