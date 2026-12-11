#include "Sprite.h"
#include <string>
#include <memory>
#include <array>
#pragma once

class Input;
class SpriteFactory;
class WinApp;

class MouseCursor
{
public:
    MouseCursor();
    ~MouseCursor();

    void SetContext(Input& input, WinApp& winApp, SpriteFactory& spriteFactory);

    /// <summary>
    /// 初期化処理
    /// </summary>
    /// /// <param name="hover">hovre状態</param>
    /// <param name="press">press状態</param>
    void Initialize(const std::string& hover, const std::string& press);
    /// <summary>
    /// カーソルのテクスチャのファイルパスを指定
    /// </summary>
    /// <param name="hover">hovre状態</param>
    /// <param name="press">press状態</param>
    void SetCursorTextureFilePath(const std::string& hover, const std::string& press);

    /// <summary>
    /// 更新処理
    /// </summary>
    void Update();

    /// <summary>
    /// 描画処理
    /// </summary>
    /// <param name="注意">SpriteBase->ShaderDrawの後で実行すること</param>
    void Draw();

    void SetShowCursor(bool flag) { m_isShowCursor = flag; }

    const Math::Vector2& GetCursorPos() const { return m_cursorPos; }

    void SetCursorPosition(const Math::Vector2& mousePosition);

private:
    // マウスカーソルのテクスチャ群
    std::array<std::string, 2> m_cursorTextures;
    // テクスチャを張るためのスプライトクラス
    std::unique_ptr<Sprite> m_cursorSprite;
    // マウスの押下を調べるためのInputクラス
    Input* m_input = nullptr;
    SpriteFactory* m_pSpriteFactory = nullptr;
    WinApp* m_pWinApp = nullptr;
    // マウスカーソルの位置
    Math::Vector2 m_cursorPos = Math::Vector2::Zero;
    // ウィンドウサイズ(画面外にカーソルが出ないように)
    Math::Vector2 m_windowSize = Math::Vector2::Zero;
    // マウスカーソルを表示するかどうか
    bool m_isShowCursor = true;
};


