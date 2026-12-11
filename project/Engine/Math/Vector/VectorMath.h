#pragma once

#include "Vector2.h"
#include "Vector3.h"
#include "Vector4.h"

namespace Math {

	Vector2 Normalize(const Vector2& v);
	Vector3 Normalize(const Vector3& v);
	Vector3 Cross(const Vector3& v1, const Vector3& v2);
	float Dot(const Vector3& v1, const Vector3& v2);
	Vector3 SwapDegree(Vector3 radian);
	Vector3 SwapRadian(Vector3 degree);
	Vector2 SwapDegree(Vector2 radian);
	Vector2 SwapRadian(Vector2 degree);
	float Length(const Vector3& v);
	float Length(const Vector2& v);
	float Distance(const Vector3& v1, const Vector3& v2);
	Vector3 Lerp(const Vector3& befor, const Vector3& after, float t);
	Vector3 LerpInverse(Vector3 start, Vector3 end, Vector3 now);
	float LengthSquared(const Vector3& v);
	Vector2 Sign(const Vector2& value);
	Vector3 Sign(const Vector3& value);
	Vector3 CalculateOrbitPosition(Vector3 target, float distance, float yaw, float pitch);

} // namespace Math
