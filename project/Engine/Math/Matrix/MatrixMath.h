#pragma once

#include "Matrix3x3.h"
#include "Matrix4x4.h"
#include "../Vector/Vector2.h"
#include "../Vector/Vector3.h"
#include "../Quaternion/Quaternion.h"
#include "../Transform.h"

namespace Math {

	Matrix4x4 MakeIdentity4x4();
	Matrix3x3 MakeRotateMatrix3x3(float radian);
	Matrix3x3 Multiply3x3(const Matrix3x3& m1, const Matrix3x3& m2);
	Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle);
	Matrix3x3 MakeAffineMatrix3x3(const Vector2& scale, const Vector2& rotate, const Vector2& translate);
	Matrix4x4 MakeRotateXMatrix(float radian);
	Matrix4x4 MakeRotateYMatrix(float radian);
	Matrix4x4 MakeRotateZMatrix(float radian);
	Vector3 MatrixTransform(const Vector3& vector, const Matrix4x4& matrix);
	Matrix4x4 MakeScaleMatrix(Vector3 scale);
	Matrix4x4 MakeTranslateMatrix(Vector3 translate);
	Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2);
	Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate);
	Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Quaternion& rotate, const Vector3& translate);
	Matrix4x4 MakeAffineMatrix(Transform transform);
	Matrix4x4 MakeAffineMatrix(QuaternionTransform quaternionTransform);
	Matrix4x4 MakeAffineMatrixInQuaternion(const Vector3& scale, const Matrix4x4& axisAngle, const Vector3& translate);
	Matrix4x4 Inverse(const Matrix4x4& m);
	Matrix4x4 MakePrespectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip);
	Matrix4x4 MakeOrthographicMatrix(float left, float top, float right, float bottom, float nearClip, float farClip);
	Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth);
	Vector3 TransformNormal(const Vector3& v, const Matrix4x4& m);

} // namespace Math
