#pragma once

#include "Sprite.h"
#include "Render2DBase.h"
#include <functional>

class WinApp;
class Render2DBase;
class GameTime;
class DirectXBase;
class SrvManager;
class TextureManager;

class FadeManager
{
public:

	/// <summary>
	/// 初期化
	/// </summary>
	void Initialize(WinApp& winApp, Render2DBase& render2DBase, GameTime& gameTime, DirectXBase& directXBase, SrvManager& srvManager, TextureManager& textureManager);

	const bool CompleteFade();
	const bool& IsFade() const { return fade_; }

	void SetColor(const Math::Vector3& color) { color_ = color; }

	void Update();

	void FadeOut(const float time = 0.0f);

	void FadeIn(const float time = 0.0f);

	void SetFinishedFadeFunction(std::function<void()>& func) { finishedFadeFunction = func; }

	void ClearFunction() { finishedFadeFunction = nullptr; }

	void Draw();

private:
    WinApp* m_pWinApp;
    Render2DBase* m_pRender2DBase;
    GameTime* m_pGameTime;

	bool fade_ = false;
	bool completeFade_ = false;

	float fadeTimer_ = 0.0f;
	float fadeTime_ = 0.0f;

	float maxDeltaTime_ = 0.0f;

	float goalAlpha_ = 0.0f;

	float alpha_ = 0.0f;
	float alphaPre_ = 0.0f;

	Math::Vector3 color_ = { 1.0f, 1.0f, 1.0f };

	std::function<void()> fadeFunction;
	std::function<void()> finishedFadeFunction;

	Sprite m_sprite;
};

