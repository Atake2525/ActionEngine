#include "VectorMath.h"
#include "../Scalar/ScalarMath.h"
#include <cmath>

namespace Math {

	Vector2 Normalize(const Vector2& v) {
		float length = std::sqrt(v.x * v.x + v.y * v.y);
		if (length == 0) {
			// 長さがゼロの場合、ゼロベクトルを返す
			return Vector2(0.0f, 0.0f);
		}
		else {
			return Vector2(v.x / length, v.y / length);
		}
	}

	Vector3 Normalize(const Vector3& v) {
		float length = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
		if (length == 0) {
			// 長さがゼロの場合、ゼロベクトルを返す
			return Vector3(0.0f, 0.0f, 0.0f);
		}
		else {
			return Vector3(v.x / length, v.y / length, v.z / length);
		}
	}

	Vector3 Cross(const Vector3& v1, const Vector3& v2) { return { v1.y * v2.z - v1.z * v2.y, v1.z * v2.x - v1.x * v2.z, v1.x * v2.y - v1.y * v2.x }; }

	float Dot(const Vector3& v1, const Vector3& v2) { return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z); }

	Vector3 SwapDegree(Vector3 radian) { return { SwapDegree(radian.x), SwapDegree(radian.y), SwapDegree(radian.z) }; }

	Vector3 SwapRadian(Vector3 degree) { return { SwapRadian(degree.x), SwapRadian(degree.y), SwapRadian(degree.z) }; }

	Vector2 SwapDegree(Vector2 radian) { return { SwapDegree(radian.x), SwapDegree(radian.y) }; }

	Vector2 SwapRadian(Vector2 degree) { return { SwapRadian(degree.x), SwapRadian(degree.y) }; }

	float Length(const Vector3& v) { return sqrtf((v.x * v.x) + (v.y * v.y) + (v.z * v.z)); }

	float Length(const Vector2& v) { return sqrtf((v.x * v.x) + (v.y * v.y)); }

	float Distance(const Vector3& v1, const Vector3& v2) { return Length({ v1.x - v2.x, v1.y - v2.y, v1.z - v2.z }); }

	Vector3 Lerp(const Vector3& befor, const Vector3& after, float t) { return { t * after.x + (1.0f - t) * befor.x, t * after.y + (1.0f - t) * befor.y, t * after.z + (1.0f - t) * befor.z }; }

	Vector3 LerpInverse(Vector3 start, Vector3 end, Vector3 now) { return { LerpInverse(start.x, end.x, now.x), LerpInverse(start.y, end.y, now.y), LerpInverse(start.z, end.z, now.z) }; }

	float LengthSquared(const Vector3& v) { return v.x * v.x + v.y * v.y + v.z * v.z; }

	Vector2 Sign(const Vector2& value) { return { Sign(value.x), Sign(value.y) }; }

	Vector3 Sign(const Vector3& value) { return { Sign(value.x), Sign(value.y), Sign(value.z) }; }

	Vector3 CalculateOrbitPosition(Vector3 target, float distance, float yaw, float pitch) {
		Vector3 result = Vector3::Zero;

		result.x = -distance * std::sinf(yaw) * std::cosf(pitch);
		result.y = distance * std::sinf(pitch);
		result.z = -distance * std::cosf(yaw) * std::cosf(pitch);

		return target + result;
	}

} // namespace Math
