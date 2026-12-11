#include "ScalarMath.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace Math {

	float SwapDegree(float radian) { return radian * (180.0f / std::numbers::pi_v<float>); }

	float SwapRadian(float degree) { return degree * (std::numbers::pi_v<float> / 180.0f); }

	float Lerp(const float& befor, const float& after, float t) {
		float time = std::clamp(t, 0.0f, 1.0f);
		float ans = 0.0f;
		ans = time * after + (1.0f - time) * befor;
		return ans;
	}

	float LerpInverse(float start, float end, float now)
	{
		if (fabs(end - start) < 1e-6f) {
			return 0.0f; // 分母が0になるのを防ぐ
		}
		return (now - start) / (end - start);

	}

	float Sign(float value)
	{
		uint32_t bits = *(uint32_t*)&value;
		float s = 1.0f - ((bits >> 31) << 1);
		return s * (!!value);
	}

	int GetDigitCount(float value)
	{
		value = std::fabs(value);

		if (value < 1.0f)
			return 1; // 0.x の場合は 1 桁として扱う

		return static_cast<int>(std::floor(std::log10(value))) + 1;
	}

} // namespace Math
