#include "QuaternionMath.h"
#include <algorithm>
#include <cassert>
#include <cmath>

namespace Math {

	Quaternion Conjugate(const Quaternion& quaternion) { return { quaternion.x * -1, quaternion.y * -1, quaternion.z * -1, quaternion.w }; }

	Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs) {
		Quaternion result;
		result.w = lhs.w * rhs.w - lhs.x * rhs.x - lhs.y * rhs.y - lhs.z * rhs.z;
		result.x = (lhs.y * rhs.z - lhs.z * rhs.y + rhs.w * lhs.x + lhs.w * rhs.x);
		result.y = (lhs.z * rhs.x - lhs.x * rhs.z + rhs.w * lhs.y + lhs.w * rhs.y);
		result.z = (lhs.x * rhs.y - lhs.y * rhs.x + rhs.w * lhs.z + lhs.w * rhs.z);
		return result;
	}

	Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle) {
		Quaternion result;
		result.w = cos(angle / 2);
		result.x = axis.x * sin(angle / 2);
		result.y = axis.y * sin(angle / 2);
		result.z = axis.z * sin(angle / 2);
		return result;
	}

	Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion) {
		Vector3 result;
		Quaternion r{ .x = vector.x, .y = vector.y, .z = vector.z, .w = 0 };
		Quaternion r1 = Multiply(Multiply(quaternion, r), Conjugate(quaternion));
		result.x = r1.x;
		result.y = r1.y;
		result.z = r1.z;
		return result;
	}

	Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion) {
		Matrix4x4 result;
		result.m[0][0] = (quaternion.w * quaternion.w) + (quaternion.x * quaternion.x) - (quaternion.y * quaternion.y) - (quaternion.z * quaternion.z);
		result.m[0][1] = 2 * (quaternion.x * quaternion.y + quaternion.w * quaternion.z);
		result.m[0][2] = 2 * (quaternion.x * quaternion.z - quaternion.w * quaternion.y);
		result.m[0][3] = 0.0f;
		result.m[1][0] = 2 * (quaternion.x * quaternion.y - quaternion.w * quaternion.z);
		result.m[1][1] = (quaternion.w * quaternion.w) - (quaternion.x * quaternion.x) + (quaternion.y * quaternion.y) - (quaternion.z * quaternion.z);
		result.m[1][2] = 2 * (quaternion.y * quaternion.z + quaternion.w * quaternion.x);
		result.m[1][3] = 0.0f;
		result.m[2][0] = 2 * (quaternion.x * quaternion.z + quaternion.w * quaternion.y);
		result.m[2][1] = 2 * (quaternion.y * quaternion.z - quaternion.w * quaternion.x);
		result.m[2][2] = (quaternion.w * quaternion.w) - (quaternion.x * quaternion.x) - (quaternion.y * quaternion.y) + (quaternion.z * quaternion.z);
		result.m[2][3] = 0.0f;
		result.m[3][0] = 0.0f;
		result.m[3][1] = 0.0f;
		result.m[3][2] = 0.0f;
		result.m[3][3] = 1.0f;

		return result;
	}

	Quaternion Slerp(const Quaternion& befor, const Quaternion& after, float t) {

		Quaternion quat0 = befor;
		Quaternion quat1 = after;


		float dot = Dot(quat0, quat1);
		if (dot < 0.0f)
		{
			quat1 = -quat1;
			dot = -dot;
		}

		dot = std::clamp(dot, -1.0f, 1.0f);

		const float epsilon = 1e-6f;

		if (dot > 1.0f - epsilon)
		{
			return QuaternionNormalize((1.0f - t) * quat0 + t * quat1);
		}

		// なす角を求める
		float theta = std::acos(dot);

		float scale0 = sin((1.0f - t) * theta) / sin(theta);
		float scale1 = sin(t * theta) / sin(theta);

		return QuaternionNormalize(scale0 * quat0 + scale1 * quat1);

	}

	Quaternion QuaternionNormalize(const Quaternion q) {
		float result = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
		if (result == 0.0f) return { 0, 0, 0, 1 }; // 回転なしの単位クォータニオン

		return {
			q.x / result,
			q.y / result,
			q.z / result,
			q.w / result
		};

	}

	float Dot(const Quaternion& v1, const Quaternion& v2) { return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z + v1.w * v2.w; }

	Quaternion Inverse(const Quaternion& quaternion) {
		Quaternion result;
		Quaternion q = Conjugate(quaternion);
		float length = Norm(quaternion) * Norm(quaternion);
		assert(length != 0.0f);
		result = q / length;

		return result;
	}

	float Norm(const Quaternion& quaternion) { return sqrtf((quaternion.w * quaternion.w) + (quaternion.x * quaternion.x) + (quaternion.y * quaternion.y) + (quaternion.z * quaternion.z)); }

} // namespace Math
