#include "TitleSceneUI.h"
#include "Collision.h"
#include "Audio.h"
#include "UIElement.h"
#include "UIButton.h"
#include "UISelectionGroup.h"
#include "RenderObjectFactory.h"
#include "WinApp.h"

TitleSceneUI::TitleSceneUI() {
}

void TitleSceneUI::Initialize(SpriteFactory& spriteFactory, Input& input, WinApp& winApp, Audio& audio) {
    // STARTとEXITのUIスプライトの初期化
    
    m_pInput = &input;
    m_pAudio = &audio;

    m_pressAnyKeySprite = spriteFactory.Create("Resources/Sprite/UI/press_any_key.png");
    Math::Vector2 size = m_pressAnyKeySprite->GetTextureSize();
    m_pressAnyKeySprite->SetScale({ size.x * 0.3f, size.y * 0.3f });
    m_pressAnyKeySprite->SetAnchorPoint({ 0.5f, 1.0f });
    Math::Vector2 windowSize = { winApp.GetWindowSize() };
    m_pressAnyKeySprite->SetPosition({ windowSize.x * 0.6f, windowSize.y * 1.014f });
    m_pressAnyKeySprite->SetRotatioin(-Math::SwapRadian(1.0f));
    m_pressAnyKeySprite->Update();

    std::shared_ptr<UI::Element> m_startButton;
    m_startButton = std::make_shared<UI::Button>();
    m_startButton->SetContext(spriteFactory);
    m_startButton->Initialize("Resources/Sprite/UI/ui_start.png", *m_pInput);
    m_startButton->SetPosition({ windowSize.x * 0.5f, windowSize.y * 0.5f });
    // 音を鳴らす
    std::function<void()> startButtonReaction = [this]() {
        m_pAudio->Play("select_enter");
        };
    UI::InteractionReaction reactions = { .highlight = true, .highlightColor = {0.0f, 1.0f, 0.6f, 1.0f}, .scale = true, .scaleAmount = {1.1f, 1.1f}, .custom = startButtonReaction };
    m_startButton->SetOnSelectedReaction(reactions);
    m_startButton->SetOnPressedReaction(UI::InteractionReaction{ .highlight = true, .highlightColor = {0.0f, 1.0f, 0.6f, 1.0f}, .scale = true, .scaleAmount = {1.1f, 1.1f} });
    startButtonReaction = [this]() {
        m_pressUI = "start";
        m_pAudio->Play("select_enter");
        };
    m_startButton->SetActiveReaction(startButtonReaction);
    m_startButton->ShowThisFrame();

    std::shared_ptr<UI::Element> m_exitButton;
    m_exitButton = std::make_shared<UI::Button>();
    m_exitButton->SetContext(spriteFactory);
    m_exitButton->Initialize("Resources/Sprite/UI/ui_exit.png", *m_pInput);
    Math::Vector2 exitButtonSize = m_exitButton->GetScale();
    m_exitButton->SetPosition({ windowSize.x * 0.5f, windowSize.y * 0.5f + exitButtonSize.y * 1.2f });
    // 音を鳴らす
    std::function<void()> exitButtonReaction = [this]() {
        m_pAudio->Play("select_enter");
        };
    reactions = { .highlight = true, .highlightColor = {0.0f, 1.0f, 0.6f, 1.0f}, .scale = true, .scaleAmount = {1.1f, 1.1f}, .custom = exitButtonReaction };
    m_exitButton->SetOnSelectedReaction(reactions);
    m_exitButton->SetOnPressedReaction(UI::InteractionReaction{ .highlight = true, .highlightColor = {0.0f, 1.0f, 0.6f, 1.0f}, .scale = true, .scaleAmount = {1.1f, 1.1f} });
    exitButtonReaction = [this]() {
        m_pAudio->Play("select_enter");
        m_pressUI = "exit";
        };
    m_exitButton->SetActiveReaction(exitButtonReaction);
    m_exitButton->ShowThisFrame();


    m_selectionGroup = std::make_unique<UI::SelectionGroup>();
    m_selectionGroup->SetInput(m_pInput);
    m_selectionGroup->Add(m_startButton);
    m_selectionGroup->Add(m_exitButton);
    m_selectionGroup->SetMoveUpBinding(UI::InputTrigger{ .key = DIK_W, .dpad = DPad::Up });
    m_selectionGroup->SetMoveDownBinding(UI::InputTrigger{ .key = DIK_S, .dpad = DPad::Down });
    m_selectionGroup->SetInteractBinding(UI::InputTrigger{ .key = DIK_RETURN, .mouseButton = MOUSE_LEFT, .controller = Controller::A });
    m_selectionGroup->SetInteractBinding(UI::InputTrigger{ .key = DIK_SPACE });
    m_selectionGroup->SetUsableCount(1);
}

TitleSceneUI::~TitleSceneUI()
{}

void TitleSceneUI::Update(const TitleSceneScreen& screen) {

    switch (screen)
    {
    case TitleSceneScreen::BootScreen:
        m_pressAnyKeySprite->Update();
        if (m_pInput->PressAnyKey() || m_pInput->PressAnyButton() || m_pInput->TriggerMouse(MOUSE_LEFT) || m_pInput->TriggerMouse(MOUSE_RIGHT))
        {
            m_pressUI = "bootScreen";
            m_pAudio->Play("select_enter");
        }
        break;

    case TitleSceneScreen::TitleScreen:

        m_selectionGroup->Update();

        break;
    }
}

void TitleSceneUI::DrawBootScreen() {
    m_pressAnyKeySprite->Draw();
}

void TitleSceneUI::DrawTitleScreen() {
    m_selectionGroup->Draw();
}
