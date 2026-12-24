#pragma once

#ifndef NDEBUG
class GameTime;

namespace DebugUI {
    // タブ名と保存用IDを一か所で管理する。
    inline constexpr char Camera[] = "カメラ###DebugCamera";
    inline constexpr char Sky[] = "空と太陽###DebugSky";
    inline constexpr char Fade[] = "フェード###DebugFade";
    inline constexpr char Audio[] = "音声###DebugAudio";
    inline constexpr char Effects[] = "画面効果###DebugEffects";
    inline constexpr char Traps[] = "トラップ###DebugTraps";
    inline constexpr char Player[] = "プレイヤー###DebugPlayer";
    inline constexpr char Collision[] = "衝突判定###DebugCollision";

    inline constexpr char EditorList[] = "配置###StageEditorList";
    inline constexpr char Inspector[] = "設定###StageInspector";
    void Show();
    void ApplyStyle();
    void DrawLayout(GameTime& time);
    bool IsVisible();

    // 非表示時はウィンドウを作らず、非選択タブでもBeginとEndを対応させる。
    class Panel {
    public:
        explicit Panel(const char* title, const char* neighbor = nullptr, bool focus = false);
        ~Panel();
        Panel(const Panel&) = delete;
        Panel& operator=(const Panel&) = delete;
        explicit operator bool() const { return m_draw; }
    private:
        bool m_open = false;
        bool m_draw = false;
    };
}
#endif
