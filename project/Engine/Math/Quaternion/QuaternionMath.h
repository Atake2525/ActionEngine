#pragma once

#include "Quaternion.h"
#include "../Vector/Vector3.h"
#include "../Matrix/Matrix4x4.h"

namespace Math {

	Quaternion Conjugate(const Quaternion& quaternion);
	Quaternion Multiply(const Quaternion& lhs, const Quaternion& rhs);
	Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle);
	Vector3 RotateVector(const Vector3& vector, const Quaternion& quaternion);
	Matrix4x4 MakeRotateMatrix(const Quaternion& quaternion);
	Quaternion Slerp(const Quaternion& befor, const Quaternion& after, float t);
	Quaternion QuaternionNormalize(const Quaternion q);
	float Dot(const Quaternion& v1, const Quaternion& v2);
	Quaternion Inverse(const Quaternion& quaternion);
	float Norm(const Quaternion& quaternion);

} // namespace Math
