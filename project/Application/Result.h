#include <array>
#include <vector>
#include "Sprite.h"
#include <memory>
#include "UIButton.h"
#include "UISelectionGroup.h"
#include "Input.h"

#pragma once

struct AppContext;

class Result
{
public:
    ~Result();

    void SetContext(AppContext& context) { m_pContext = &context; }

    /// <summary>
    /// 初期化処理
    /// </summary>
    void Initialize();

    /// <summary>
    /// 更新処理
    /// </summary>
    void Update();

    /// <summary>
    /// 描画処理
    /// </summary>
    void Draw();

    /// <summary>
    /// ゴールした時に呼び出す
    /// </summary>
    void StageClear();

private:

    // ステージクリア時間の算出
    void CalculateStageClearTimer();
    // リザルトUIの登場リアクションを設定
    void SetUIEnterReaction(UI::Element& ui, const Math::Vector2& targetPosition, const Math::Vector2& targetScale, int index);

    enum class ResultDrawPhase {
        backScreen = 0,
        clearTime = 1,
        ui = 2,
    };
    ResultDrawPhase m_resultPhase = ResultDrawPhase::backScreen;

    // UIの選択項目
    enum class ResultSelect {
        title = 0,
        retry = 1,
    };
    ResultSelect m_resultSelect = ResultSelect::retry;

private:
    AppContext* m_pContext = nullptr;
    Input* m_pInput = nullptr;
    float m_playTimer = 0.0f;
    bool m_isGoal = false;
    bool m_calculatedResults = false;

    // クリアタイムの分割用
    std::vector<int> m_goalTimeNumbersArray;
    // 背景用スプライト
    std::unique_ptr<Sprite> m_backScreenSprite;
    // キスト用スプライト ステージクリア
    std::unique_ptr<Sprite> m_clearTextSprite;
    Math::Vector2 m_clearTextTextureScale = Math::Vector2::Zero;
    // テキスト用スプライト クリアタイム
    std::unique_ptr<Sprite> m_clearTimeTextSprite;
    Math::Vector2 m_clearTimeTextureScale = Math::Vector2::Zero;
    // クリアタイムの数値用スプライト
    std::vector<std::unique_ptr<Sprite>> m_clearTimeSprites;
    Math::Vector2 m_timeTextureScale = Math::Vector2::Zero;

    Math::Vector2 m_backScreenRatio = { 0.8f, 0.7f };
    Math::Vector2 m_windowSize = Math::Vector2::Zero;
    float m_resultDrawTimer = 0.0f;

    Math::Vector2 m_textMarginRatio = { 0.01f, 0.01f };

    // リザルト用UIGroup
    std::unique_ptr<UI::SelectionGroup> m_uiSelectionGroup;
    std::array<float, 2> m_uiEnterTimers = {};
    float m_uiEnterTime = 0.35f;
    Math::Vector2 m_uiEnterOffset = { 0.0f, 32.0f };
};

