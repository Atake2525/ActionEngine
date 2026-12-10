#pragma once


namespace Math {

	float SwapDegree(float radian);
	float SwapRadian(float degree);
	float Lerp(const float& befor, const float& after, float t);
	float LerpInverse(float start, float end, float now);
	float Sign(float value);
	int GetDigitCount(float value);

} // namespace Math
