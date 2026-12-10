#define DIRECTINPUT_VERSION 0x0800 // DirectInputのバージョン指定
#include <dinput.h>
#include <wrl.h>
#include <Windows.h>
#include "Vector2.h"
#include "Vector3.h"

#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "dxguid.lib")

#pragma once

enum class DPad {
    None,
    Up,
    UpRight,
    UpLeft,
    Down,
    DownRight,
    DownLeft,
    Left,
    Right,
};

enum class Controller {
    None,
    A,
    B,
    X,
    Y,
    LB,
    RB,
    LT,
    RT,
    View,
    Menu,
    LeftStick,
    RightStick,
};

#define MOUSE_LEFT 0
#define MOUSE_RIGHT 1
#define MOUSE_MIDDLE 2

class WinApp;

class Input {
public:
    // namespcae省略
    template <class T> using ComPtr = Microsoft::WRL::ComPtr<T>;

    /// <summary>
    /// 初期化
    /// </summary>
    void Initialize(WinApp& winApp);

    /// <summary>
    /// 更新
    /// </summary>
    void Update();

    // デバイスの更新(デバイスの再認識に使う)
    void UpdateDevice();

public:
    /// <summary>
    /// キーの押下をチェック
    /// </summary>
    /// <param name="keyNumber">キー番号 例(DIK_0)</param>
    /// <returns>押されているか</returns>
    bool PushKey(BYTE keyNumber);
    const int PushKeyInt(BYTE keyNumber);

    /// <summary>
    /// キーのトリガーをチェック
    /// </summary>
    /// <param name="keyNumber">キー番号 例(DIK_0)</param>
    /// <returns>押したかどうか</returns>
    bool TriggerKey(BYTE keyNumber);
    const int TriggerKeyInt(BYTE keyNumber);


    /// <summary>
    /// キーのリターンをチェック
    /// </summary>
    /// <param name="keyNumber">キー番号 例(DIK_0)</param>
    /// <returns>離されたか</returns>
    bool ReturnKey(BYTE keyNumber);
    const int ReturnKeyInt(BYTE keyNumber);

    /// <summary>
    /// 何かしらのキーが入力されたことを確認するボタン
    /// </summary>
    bool PressAnyKey();

    /// <summary>
    /// マウスの押下をチェック
    /// </summary>
    /// <param name="mouseNumer">0 = 左クリック</param>
    /// <param name="mouseNumer">1 = 右クリック</param>
    /// <param name="mouseNumer">2 = マウスホイール押し込み</param>
    bool PressMouse(int mouseNumer);

    /// <summary>
    /// マウスのトリガーをチェック
    /// </summary>
    /// <param name="mouseNumer">0 = 左クリック</param>
    /// <param name="mouseNumer">1 = 右クリック</param>
    /// <param name="mouseNumer">2 = マウスホイール押し込み</param>
    bool TriggerMouse(int mouseNumber);

    /// <summary>
    /// マウスのリターンをチェック
    /// </summary>
    /// <param name="mouseNumer">0 = 左クリック</param>
    /// <param name="mouseNumer">1 = 右クリック</param>
    /// <param name="mouseNumer">2 = マウスホイール押し込み</param>
    bool ReturnMouse(int mouseNumber);

    Math::Vector2 GetMousePos2();

    Math::Vector3 GetMousePos3();

    Math::Vector2 GetWindowMousePos2();

    Math::Vector3 GetWindowMousePos3();

    // マウスの移動量を取得(Vector2)
    Math::Vector2 GetMouseVel2();

    // マウスの移動量を取得(Vector3)
    Math::Vector3 GetMouseVel3();

    /// <summary>
    /// マウスカーソルの表示変更
    /// </summary>
    /// <param name="">True  = 表示</param>
    /// <param name="">False = 非表示</param>
    void ShowMouseCursor(bool flag);

    // ジョイスティック左の傾きを取得(Vector2)
    Math::Vector2 GetLeftJoyStickPos2(const float deadZone);

    // ジョイスティック左の傾きを取得(Vector3)
    Math::Vector3 GetLeftJoyStickPos3(const float deadZone);

    // ジョイスティック右の傾きを取得(Vector2)
    Math::Vector2 GetRightJoyStickPos2(const float deadZone);

    // ジョイスティック右の傾きを取得(Vector3)
    Math::Vector3 GetRightJoyStickPos3(const float deadZone);

    // ジョイスティックの方向を取得(Vector2)
    float GetJoyStickDirection2(const Math::Vector2 joyStickPos);

    // ジョイスティックの方向を取得(Vector3)
    float GetJoyStickDirection3(const Math::Vector3 joyStickPos);

    // ジョイスティックの移動移動量を計算
    Math::Vector2 GetLeftJoyStickVelocity();

    // ジョイスティックの移動移動量を計算
    Math::Vector3 GetRightJoyStickVelocity();

    // ジョイスティックが中央からどれだけ離れているかを計算
    float GetJoyStickLength(const Math::Vector2 joyStickPos);

    float GetJoyStickLength(const Math::Vector3 joyStickPos);

    bool IsMoveLeftJoyStick();

    bool IsMoveRightJoyStick();

    // コントローラーが接続されているかどうか
    const bool& IsConnectedController() const { return isControllerConnected; }


    /// <summary>
    /// 十字キー(コントローラー)の押下をチェック
    /// </summary>
    bool PushDPad(DPad dPad);

    /// <summary>
    /// 十字キー(コントローラー)のトリガーをチェック
    /// </summary>
    bool TriggerDPad(DPad dPad);

    /// <summary>
    /// 十字キー(コントローラー)のリターンをチェック
    /// </summary>
    bool ReturnDPad(DPad dPad);

    /// <summary>
    /// ボタン(コントローラー)の押下をチェック
    /// </summary>
    bool PushButton(Controller button);

    /// <summary>
    /// ボタン(コントローラー)のトリガーをチェック
    /// </summary>
    bool TriggerButton(Controller button);

    /// <summary>
    /// ボタン(コントローラー)のリターンをチェック
    /// </summary>
    bool ReturnButton(Controller button);

    /// <summary>
    /// 何かしらのボタンが入力されたことを確認するボタン
    /// </summary>
    bool PressAnyButton();

private:
    WinApp* m_pWinApp;

    Math::Vector2 m_windowSize = Math::Vector2::Zero;

    // DirectInputのインスタンス生成 キーボード
    ComPtr<IDirectInput8> directInput = nullptr;
    // DorectxInputのインスタンス生成 マウス
    ComPtr<IDirectInput8> directInputMouse = nullptr;
    // DorectxInputのインスタンス生成 コントローラー(ゲームパッド)
    ComPtr<IDirectInput8> directInputGamePad = nullptr;

    void CreateKeyboardDevice();
    void CreateMouseDevice();
    void CreateControllerDevice();

    // キーボードデバイス
    ComPtr<IDirectInputDevice8> keyboard;

    // 全キーの状態
    BYTE keys[256] = {};
    // 前回の全キーの状態
    BYTE keyPres[256] = {};

    // マウスデバイス
    ComPtr<IDirectInputDevice8> mouse;

    // 全マウスの状態
    DIMOUSESTATE mouseState = {};
    // 前回の全マウスの状態
    DIMOUSESTATE mouseStatePre = {};
    // マウスカーソル表示
    bool showCursor = true;

    // コントローラーデバイス
    ComPtr<IDirectInputDevice8> gamePad;

    // コントローラーが接続されているか
    bool isControllerConnected = false;

    // スティックの無効範囲
    double unresponsiveRange = 100;

    // コントローラーの状態
    DIJOYSTATE gamePadState;
    // 前回のコントローラーの状態
    DIJOYSTATE gamePadStatePre;

    // 軸モードを絶対値モードとして設定



};
