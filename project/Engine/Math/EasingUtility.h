#include "Vector2.h"
#include "Vector3.h"
#include "Matrix4x4.h"
#include <cassert>
#define _USE_MATH_DEFINES
#include <math.h>
#include <cmath>
#include <algorithm>

#pragma once

// ease In-Out x1 : 開始点  x2 : 目標点
inline float EaseInOut(float x1, float x2, float time) {
	float T = time;
	T = std::clamp(T, 0.0f, 1.0f);
	float x;
	// easeOut
	float easedT = -(cos(float(M_PI * T)) - 1.0f) / 2.0f;

	x = (1.0f - easedT) * x1 + easedT * x2;
	return x;
};

// ease In-Out x1 : 開始点  x2 : 目標点
inline int EaseInOut(int x1, int x2, float time) {
	float T = time;
	T = std::clamp(T, 0.0f, 1.0f);
	int x;
	// easeOut
	int easedT = -int((cos(float(M_PI * int(T))) - 1.0f) / 2.0f);

	x = (1 - easedT) * x1 + easedT * x2;
	return x;
};

// easeOutQuint
inline float EaseOutQuint(float x1, float x2, float time) {
	float T = time;
	T = std::clamp(T, 0.0f, 1.0f);
	float x;
	// easeOut
	float easedT = 1.0f - pow(1.0f - T, 5.0f);

	x = (1.0f - easedT) * x1 + easedT * x2;
	return x;
};

// easeInBack
inline float EaseInBack(float x1, float x2, float time) {
	float T = time;
	T = std::clamp(T, 0.0f, 1.0f);
	float x;
	const float c1 = 1.70158f;
	const float c3 = c1 + 1.0f;
	// easeOut
	float easedT = c3 * T * T * T - c1 * T * T;

	x = (1.0f - easedT) * x1 + easedT * x2;
	return x;
};

// ease In-Out x1 : 開始点  x2 : 目標点
inline Math::Vector3 EaseInOut(Math::Vector3 x1, Math::Vector3 x2, float time) { return { EaseInOut(x1.x, x2.x, time), EaseInOut(x1.y, x2.y, time), EaseInOut(x1.z, x2.z, time) }; };

inline Math::Vector2 EaseInOut(Math::Vector2 x1, Math::Vector2 x2, float time) { return { EaseInOut(x1.x, x2.x, time), EaseInOut(x1.y, x2.y, time) }; };

// easeOutQuint
inline Math::Vector2 EaseOutQuint(Math::Vector2 x1, Math::Vector2 x2, float time) { return { EaseOutQuint(x1.x, x2.x, time), EaseOutQuint(x1.y, x2.y, time) }; };

// easeOutQuint
inline Math::Vector3 EaseOutQuint(Math::Vector3 x1, Math::Vector3 x2, float time) { return { EaseOutQuint(x1.x, x2.x, time), EaseOutQuint(x1.y, x2.y, time), EaseOutQuint(x1.z, x2.z, time) }; };

// easeInBack
inline Math::Vector3 EaseInBack(Math::Vector3 x1, Math::Vector3 x2, float time) { return { EaseInBack(x1.x, x2.x, time), EaseInBack(x1.y, x2.y, time), EaseInBack(x1.z, x2.z, time) }; };

inline float EaseOutExpo(float start, float end, float time) {
	float result;
	float timer = std::clamp(time, 0.0f, 1.0f);
	if (timer == 1.0f) {
		result = end;
	}
	else {
		float easedT = 1.0f - pow(2.0f, -10.0f * timer);
		result = (1.0f - easedT) * start + easedT * end;
	}
	return result;
}

inline Math::Vector2 EaseInExpo(Math::Vector2 start, Math::Vector2 end, float time) { return { EaseInBack(start.x, end.x, time), EaseInBack(start.y, end.y, time) }; }

inline Math::Vector3 EaseOutExpo(Math::Vector3 start, Math::Vector3 end, float time) { return { EaseOutExpo(start.x, end.x, time), EaseOutExpo(start.y, end.y, time), EaseOutExpo(start.z, end.z, time) }; }

inline float EaseOutElastic(float start, float end, float time) {
	float t = std::clamp(time, 0.0f, 1.0f);
	float result;

	float c4 = (2.0f * float(M_PI)) / 3.0f;

	if (t == 1.0f)
	{
		result = end;
	}
	else
	{
		result = std::pow(2.0f, -10.0f * t) * sin((t * 10.0f - 0.75f) * c4) + 1.0f;
	}

	return result;
}

inline Math::Vector2 EaseOutElastic(Math::Vector2 start, Math::Vector2 end, float time) { return { EaseOutElastic(start.x, end.x, time), EaseOutElastic(start.y, end.y, time) }; }

inline Math::Vector3 EaseOutElastic(Math::Vector3 start, Math::Vector3 end, float time) { return { EaseOutElastic(start.x, end.x, time), EaseOutElastic(start.y, end.y, time), EaseOutElastic(start.z, end.z, time) }; }

inline Math::Vector3 CatmullRomTangent(const Math::Vector3& P0, const Math::Vector3& P1, const Math::Vector3& P2, const Math::Vector3& P3, float t)
{
	float t2 = t * t;

	return 0.5f * (
		(-P0 + P2) +
		(4.0f * P0 - 10.0f * P1 + 8.0f * P2 - 2.0f * P3) * t +
		(-3.0f * P0 + 9.0f * P1 - 9.0f * P2 + 3.0f * P3) * t2
		);
}
