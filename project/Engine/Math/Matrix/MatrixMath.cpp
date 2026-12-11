#include "MatrixMath.h"
#include "../Quaternion/QuaternionMath.h"
#include <cmath>

namespace Math {

	Matrix4x4 MakeIdentity4x4() {
		Matrix4x4 ans = { 0 };
		for (int a = 0; a < 4; a++) {
			for (int b = 0; b < 4; b++) {
				if (a == b)
				{
					ans.m[a][b] = 1;
				}
			}
		}
		return ans;
	}

	Matrix3x3 MakeRotateMatrix3x3(float radian) {
		Matrix3x3 ans = { 0 };
		ans.m[0][0] = std::cos(radian);
		ans.m[0][1] = std::sin(radian);
		ans.m[1][0] = -std::sin(radian);
		ans.m[1][1] = -std::cos(radian);
		ans.m[2][2] = 1;
		return ans;
	}

	Matrix3x3 Multiply3x3(const Matrix3x3& m1, const Matrix3x3& m2) {
		Matrix3x3 ans;
		for (int a = 0; a < 2; a++) {
			for (int b = 0; b < 2; b++) {
				ans.m[a][b] = m1.m[a][0] * m2.m[0][b] + m1.m[a][1] * m2.m[1][b] + m1.m[a][2] * m2.m[2][b];
			}
		}
		return ans;
	}

	Matrix4x4 MakeRotateAxisAngle(const Vector3& axis, float angle) {

		// 資料p20を参考に中身を埋める。nはaxisのこと
		float cos = std::cos(angle);
		float sin = std::sin(angle);

		Matrix4x4 rotateMatrix = {};
		rotateMatrix.m[0][0] = axis.x * axis.x * (1 - cos) + cos;
		rotateMatrix.m[0][1] = axis.x * axis.y * (1 - cos) + axis.z * sin;
		rotateMatrix.m[0][2] = axis.x * axis.z * (1 - cos) - axis.y * sin;
		rotateMatrix.m[0][3] = 0;

		rotateMatrix.m[1][0] = axis.x * axis.y * (1 - cos) - axis.z * sin;
		rotateMatrix.m[1][1] = axis.y * axis.y * (1 - cos) + cos;
		rotateMatrix.m[1][2] = axis.y * axis.z * (1 - cos) + axis.x * sin;
		rotateMatrix.m[1][3] = 0.0f;

		rotateMatrix.m[2][0] = axis.x * axis.z * (1 - cos) + axis.y * sin;
		rotateMatrix.m[2][1] = axis.y * axis.z * (1 - cos) - axis.x * sin;
		rotateMatrix.m[2][2] = axis.z * axis.z * (1 - cos) + cos;
		rotateMatrix.m[2][3] = 0.0f;

		rotateMatrix.m[3][0] = 0.0f;
		rotateMatrix.m[3][1] = 0.0f;
		rotateMatrix.m[3][2] = 0.0f;
		rotateMatrix.m[3][3] = 1.0f;

		return rotateMatrix;
	}

	Matrix3x3 MakeAffineMatrix3x3(const Vector2& scale, const Vector2& rotate, const Vector2& translate) {
		Matrix3x3 S = { 0 };
		Matrix3x3 R = { 0 };
		Matrix3x3 T = { 0 };
		Matrix3x3 ans = { 0 };

		S.m[0][0] = scale.x;
		S.m[1][1] = scale.y;
		S.m[2][2] = 1;

		R.m[0][0] = std::cos(rotate.x);
		R.m[1][0] = -std::sin(rotate.y);
		R.m[0][1] = std::sin(rotate.x);
		R.m[1][1] = std::cos(rotate.y);

		T.m[0][0] = 1;
		T.m[1][1] = 1;
		T.m[2][2] = 1;
		T.m[2][0] = translate.x;
		T.m[2][1] = translate.y;

		ans.m[0][0] = S.m[0][0] * R.m[0][0];
		ans.m[0][1] = S.m[0][1] * R.m[0][1];
		ans.m[1][0] = S.m[1][0] * R.m[1][0];
		ans.m[1][1] = S.m[1][1] * R.m[1][1];
		ans.m[2][0] = T.m[2][0];
		ans.m[2][1] = T.m[2][1];
		ans.m[2][2] = 1;

		return ans;
	}

	Matrix4x4 MakeRotateXMatrix(float radian) {
		Matrix4x4 ans = { 0 };

		ans.m[0][0] = 1;
		ans.m[1][1] = std::cos(radian);
		ans.m[1][2] = std::sin(radian);
		ans.m[2][1] = -std::sin(radian);
		ans.m[2][2] = std::cos(radian);
		ans.m[3][3] = 1;

		return ans;
	}

	Matrix4x4 MakeRotateYMatrix(float radian) {
		Matrix4x4 ans = { 0 };

		ans.m[0][0] = std::cos(radian);
		ans.m[0][2] = -std::sin(radian);
		ans.m[1][1] = 1;
		ans.m[2][0] = std::sin(radian);
		ans.m[2][2] = std::cos(radian);
		ans.m[3][3] = 1;

		return ans;
	}

	Matrix4x4 MakeRotateZMatrix(float radian) {
		Matrix4x4 ans = { 0 };

		ans.m[0][0] = std::cos(radian);
		ans.m[0][1] = std::sin(radian);
		ans.m[1][0] = -std::sin(radian);
		ans.m[1][1] = std::cos(radian);
		ans.m[2][2] = 1;
		ans.m[3][3] = 1;

		return ans;
	}

	Vector3 MatrixTransform(const Vector3& vector, const Matrix4x4& matrix) {
		Vector3 ans;

		ans.x = vector.x * matrix.m[0][0] + vector.y * matrix.m[1][0] + vector.z * matrix.m[2][0] + 1.0f * matrix.m[3][0];
		ans.y = vector.x * matrix.m[0][1] + vector.y * matrix.m[1][1] + vector.z * matrix.m[2][1] + 1.0f * matrix.m[3][1];
		ans.z = vector.x * matrix.m[0][2] + vector.y * matrix.m[1][2] + vector.z * matrix.m[2][2] + 1.0f * matrix.m[3][2];
		float w = vector.x * matrix.m[0][3] + vector.y * matrix.m[1][3] + vector.z * matrix.m[2][3] + 1.0f * matrix.m[3][3];
		if (w == 0.0f)
		{
			w = 1.0f;
		}
		ans.x /= w;
		ans.y /= w;
		ans.z /= w;

		return ans;
	}

	Matrix4x4 MakeScaleMatrix(Vector3 scale) {
		Matrix4x4 ans = { 0 };

		ans.m[0][0] = scale.x;
		ans.m[1][1] = scale.y;
		ans.m[2][2] = scale.z;
		ans.m[3][3] = 1;

		return ans;
	}

	Matrix4x4 MakeTranslateMatrix(Vector3 translate) {
		Matrix4x4 ans = { 0 };

		ans.m[0][0] = 1;
		ans.m[1][1] = 1;
		ans.m[2][2] = 1;
		ans.m[3][3] = 1;
		ans.m[3][0] = translate.x;
		ans.m[3][1] = translate.y;
		ans.m[3][2] = translate.z;

		return ans;
	}

	Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2) {
		Matrix4x4 ans;
		for (int a = 0; a < 4; a++) {
			for (int b = 0; b < 4; b++) {
				ans.m[a][b] = m1.m[a][0] * m2.m[0][b] + m1.m[a][1] * m2.m[1][b] + m1.m[a][2] * m2.m[2][b] + m1.m[a][3] * m2.m[3][b];
			}
		}
		return ans;
	}

	Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Vector3& rotate, const Vector3& translate) {
		Matrix4x4 R = { 0 };
		Matrix4x4 ans = { 0 };

		//R = Multiply(MakeRotateXMatrix(rotate.x), Multiply(MakeRotateYMatrix(rotate.y), MakeRotateZMatrix(rotate.z)));
		R = Multiply(MakeRotateZMatrix(rotate.z), Multiply(MakeRotateXMatrix(rotate.x), MakeRotateYMatrix(rotate.y)));

		ans.m[0][0] = scale.x * R.m[0][0];
		ans.m[0][1] = scale.x * R.m[0][1];
		ans.m[0][2] = scale.x * R.m[0][2];
		ans.m[1][0] = scale.y * R.m[1][0];
		ans.m[1][1] = scale.y * R.m[1][1];
		ans.m[1][2] = scale.y * R.m[1][2];
		ans.m[2][0] = scale.z * R.m[2][0];
		ans.m[2][1] = scale.z * R.m[2][1];
		ans.m[2][2] = scale.z * R.m[2][2];
		ans.m[3][3] = 1;
		ans.m[3][0] = translate.x;
		ans.m[3][1] = translate.y;
		ans.m[3][2] = translate.z;

		return ans;
	}

	Matrix4x4 MakeAffineMatrix(const Vector3& scale, const Quaternion& rotate, const Vector3& translate)
	{
		Matrix4x4 R = { 0 };
		Matrix4x4 ans = { 0 };

		//R = Multiply(MakeRotateXMatrix(rotate.x), Multiply(MakeRotateYMatrix(rotate.y), MakeRotateZMatrix(rotate.z)));

		R = MakeRotateMatrix(rotate);

		ans.m[0][0] = scale.x * R.m[0][0];
		ans.m[0][1] = scale.x * R.m[0][1];
		ans.m[0][2] = scale.x * R.m[0][2];
		ans.m[1][0] = scale.y * R.m[1][0];
		ans.m[1][1] = scale.y * R.m[1][1];
		ans.m[1][2] = scale.y * R.m[1][2];
		ans.m[2][0] = scale.z * R.m[2][0];
		ans.m[2][1] = scale.z * R.m[2][1];
		ans.m[2][2] = scale.z * R.m[2][2];
		ans.m[3][3] = 1;
		ans.m[3][0] = translate.x;
		ans.m[3][1] = translate.y;
		ans.m[3][2] = translate.z;

		return ans;
	}

	Matrix4x4 MakeAffineMatrix(Transform transform) { return MakeAffineMatrix(transform.scale, transform.rotate, transform.position); }

	Matrix4x4 MakeAffineMatrix(QuaternionTransform quaternionTransform) { return MakeAffineMatrix(quaternionTransform.scale, quaternionTransform.rotate, quaternionTransform.position); }

	Matrix4x4 MakeAffineMatrixInQuaternion(const Vector3& scale, const Matrix4x4& axisAngle, const Vector3& translate) {
		Matrix4x4 R = axisAngle;
		Matrix4x4 ans = { 0 };


		ans.m[0][0] = scale.x * R.m[0][0];
		ans.m[0][1] = scale.x * R.m[0][1];
		ans.m[0][2] = scale.x * R.m[0][2];
		ans.m[1][0] = scale.y * R.m[1][0];
		ans.m[1][1] = scale.y * R.m[1][1];
		ans.m[1][2] = scale.y * R.m[1][2];
		ans.m[2][0] = scale.z * R.m[2][0];
		ans.m[2][1] = scale.z * R.m[2][1];
		ans.m[2][2] = scale.z * R.m[2][2];
		ans.m[3][3] = 1;
		ans.m[3][0] = translate.x;
		ans.m[3][1] = translate.y;
		ans.m[3][2] = translate.z;

		return ans;
	}

	Matrix4x4 Inverse(const Matrix4x4& m) {
		Matrix4x4 ans;
		float inverse;
		inverse = m.m[0][0] * m.m[1][1] * m.m[2][2] * m.m[3][3] + m.m[0][0] * m.m[1][2] * m.m[2][3] * m.m[3][1] + m.m[0][0] * m.m[1][3] * m.m[2][1] * m.m[3][2]
			- m.m[0][0] * m.m[1][3] * m.m[2][2] * m.m[3][1] - m.m[0][0] * m.m[1][2] * m.m[2][1] * m.m[3][3] - m.m[0][0] * m.m[1][1] * m.m[2][3] * m.m[3][2]
			- m.m[0][1] * m.m[1][0] * m.m[2][2] * m.m[3][3] - m.m[0][2] * m.m[1][0] * m.m[2][3] * m.m[3][1] - m.m[0][3] * m.m[1][0] * m.m[2][1] * m.m[3][2]
			+ m.m[0][3] * m.m[1][0] * m.m[2][2] * m.m[3][1] + m.m[0][2] * m.m[1][0] * m.m[2][1] * m.m[3][3] + m.m[0][1] * m.m[1][0] * m.m[2][3] * m.m[3][2]
			+ m.m[0][1] * m.m[1][2] * m.m[2][0] * m.m[3][3] + m.m[0][2] * m.m[1][3] * m.m[2][0] * m.m[3][1] + m.m[0][3] * m.m[1][1] * m.m[2][0] * m.m[3][2]
			- m.m[0][3] * m.m[1][2] * m.m[2][0] * m.m[3][1] - m.m[0][2] * m.m[1][1] * m.m[2][0] * m.m[3][3] - m.m[0][1] * m.m[1][3] * m.m[2][0] * m.m[3][2]
			- m.m[0][1] * m.m[1][2] * m.m[2][3] * m.m[3][0] - m.m[0][2] * m.m[1][3] * m.m[2][1] * m.m[3][0] - m.m[0][3] * m.m[1][1] * m.m[2][2] * m.m[3][0]
			+ m.m[0][3] * m.m[1][2] * m.m[2][1] * m.m[3][0] + m.m[0][2] * m.m[1][1] * m.m[2][3] * m.m[3][0] + m.m[0][1] * m.m[1][3] * m.m[2][2] * m.m[3][0];

		ans.m[0][0] = 1 / inverse * (m.m[1][1] * m.m[2][2] * m.m[3][3] + m.m[1][2] * m.m[2][3] * m.m[3][1] + m.m[1][3] * m.m[2][1] * m.m[3][2] - m.m[1][3] * m.m[2][2] * m.m[3][1] - m.m[1][2] * m.m[2][1] * m.m[3][3] - m.m[1][1] * m.m[2][3] * m.m[3][2]);
		ans.m[0][1] = 1 / inverse * (-m.m[0][1] * m.m[2][2] * m.m[3][3] - m.m[0][2] * m.m[2][3] * m.m[3][1] - m.m[0][3] * m.m[2][1] * m.m[3][2] + m.m[0][3] * m.m[2][2] * m.m[3][1] + m.m[0][2] * m.m[2][1] * m.m[3][3] + m.m[0][1] * m.m[2][3] * m.m[3][2]);
		ans.m[0][2] = 1 / inverse * (m.m[0][1] * m.m[1][2] * m.m[3][3] + m.m[0][2] * m.m[1][3] * m.m[3][1] + m.m[0][3] * m.m[1][1] * m.m[3][2] - m.m[0][3] * m.m[1][2] * m.m[3][1] - m.m[0][2] * m.m[1][1] * m.m[3][3] - m.m[0][1] * m.m[1][3] * m.m[3][2]);
		ans.m[0][3] = 1 / inverse * (-m.m[0][1] * m.m[1][2] * m.m[2][3] - m.m[0][2] * m.m[1][3] * m.m[2][1] - m.m[0][3] * m.m[1][1] * m.m[2][2] + m.m[0][3] * m.m[1][2] * m.m[2][1] + m.m[0][2] * m.m[1][1] * m.m[2][3] + m.m[0][1] * m.m[1][3] * m.m[2][2]);

		ans.m[1][0] = 1 / inverse * (-m.m[1][0] * m.m[2][2] * m.m[3][3] - m.m[1][2] * m.m[2][3] * m.m[3][0] - m.m[1][3] * m.m[2][0] * m.m[3][2] + m.m[1][3] * m.m[2][2] * m.m[3][0] + m.m[1][2] * m.m[2][0] * m.m[3][3] + m.m[1][0] * m.m[2][3] * m.m[3][2]);
		ans.m[1][1] = 1 / inverse * (m.m[0][0] * m.m[2][2] * m.m[3][3] + m.m[0][2] * m.m[2][3] * m.m[3][0] + m.m[0][3] * m.m[2][0] * m.m[3][2] - m.m[0][3] * m.m[2][2] * m.m[3][0] - m.m[0][2] * m.m[2][0] * m.m[3][3] - m.m[0][0] * m.m[2][3] * m.m[3][2]);
		ans.m[1][2] = 1 / inverse * (-m.m[0][0] * m.m[1][2] * m.m[3][3] - m.m[0][2] * m.m[1][3] * m.m[3][0] - m.m[0][3] * m.m[1][0] * m.m[3][2] + m.m[0][3] * m.m[1][2] * m.m[3][0] + m.m[0][2] * m.m[1][0] * m.m[3][3] + m.m[0][0] * m.m[1][3] * m.m[3][2]);
		ans.m[1][3] = 1 / inverse * (m.m[0][0] * m.m[1][2] * m.m[2][3] + m.m[0][2] * m.m[1][3] * m.m[2][0] + m.m[0][3] * m.m[1][0] * m.m[2][2] - m.m[0][3] * m.m[1][2] * m.m[2][0] - m.m[0][2] * m.m[1][0] * m.m[2][3] - m.m[0][0] * m.m[1][3] * m.m[2][2]);

		ans.m[2][0] = 1 / inverse * (m.m[1][0] * m.m[2][1] * m.m[3][3] + m.m[1][1] * m.m[2][3] * m.m[3][0] + m.m[1][3] * m.m[2][0] * m.m[3][1] - m.m[1][3] * m.m[2][1] * m.m[3][0] - m.m[1][1] * m.m[2][0] * m.m[3][3] - m.m[1][0] * m.m[2][3] * m.m[3][1]);
		ans.m[2][1] = 1 / inverse * (-m.m[0][0] * m.m[2][1] * m.m[3][3] - m.m[0][1] * m.m[2][3] * m.m[3][0] - m.m[0][3] * m.m[2][0] * m.m[3][1] + m.m[0][3] * m.m[2][1] * m.m[3][0] + m.m[0][1] * m.m[2][0] * m.m[3][3] + m.m[0][0] * m.m[2][3] * m.m[3][1]);
		ans.m[2][2] = 1 / inverse * (m.m[0][0] * m.m[1][1] * m.m[3][3] + m.m[0][1] * m.m[1][3] * m.m[3][0] + m.m[0][3] * m.m[1][0] * m.m[3][1] - m.m[0][3] * m.m[1][1] * m.m[3][0] - m.m[0][1] * m.m[1][0] * m.m[3][3] - m.m[0][0] * m.m[1][3] * m.m[3][1]);
		ans.m[2][3] = 1 / inverse * (-m.m[0][0] * m.m[1][1] * m.m[2][3] - m.m[0][1] * m.m[1][3] * m.m[2][0] - m.m[0][3] * m.m[1][0] * m.m[2][1] + m.m[0][3] * m.m[1][1] * m.m[2][0] + m.m[0][1] * m.m[1][0] * m.m[2][3] + m.m[0][0] * m.m[1][3] * m.m[2][1]);

		ans.m[3][0] = 1 / inverse * (-m.m[1][0] * m.m[2][1] * m.m[3][2] - m.m[1][1] * m.m[2][2] * m.m[3][0] - m.m[1][2] * m.m[2][0] * m.m[3][1] + m.m[1][2] * m.m[2][1] * m.m[3][0] + m.m[1][1] * m.m[2][0] * m.m[3][2] + m.m[1][0] * m.m[2][2] * m.m[3][1]);
		ans.m[3][1] = 1 / inverse * (m.m[0][0] * m.m[2][1] * m.m[3][2] + m.m[0][1] * m.m[2][2] * m.m[3][0] + m.m[0][2] * m.m[2][0] * m.m[3][1] - m.m[0][2] * m.m[2][1] * m.m[3][0] - m.m[0][1] * m.m[2][0] * m.m[3][2] - m.m[0][0] * m.m[2][2] * m.m[3][1]);
		ans.m[3][2] = 1 / inverse * (-m.m[0][0] * m.m[1][1] * m.m[3][2] - m.m[0][1] * m.m[1][2] * m.m[3][0] - m.m[0][2] * m.m[1][0] * m.m[3][1] + m.m[0][2] * m.m[1][1] * m.m[3][0] + m.m[0][1] * m.m[1][0] * m.m[3][2] + m.m[0][0] * m.m[1][2] * m.m[3][1]);
		ans.m[3][3] = 1 / inverse * (m.m[0][0] * m.m[1][1] * m.m[2][2] + m.m[0][1] * m.m[1][2] * m.m[2][0] + m.m[0][2] * m.m[1][0] * m.m[2][1] - m.m[0][2] * m.m[1][1] * m.m[2][0] - m.m[0][1] * m.m[1][0] * m.m[2][2] - m.m[0][0] * m.m[1][2] * m.m[2][1]);

		return ans;
	}

	Matrix4x4 MakePrespectiveFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip) {
		Matrix4x4 ans = { 0 };

		float cot = 1 / std::tan(fovY / 2);
		ans.m[0][0] = (1 / aspectRatio) * cot;
		ans.m[1][1] = cot;
		ans.m[2][2] = farClip / (farClip - nearClip);
		ans.m[3][2] = (-nearClip * farClip) / (farClip - nearClip);
		ans.m[2][3] = 1;


		return ans;
	}

	Matrix4x4 MakeOrthographicMatrix(float left, float top, float right, float bottom, float nearClip, float farClip) {
		Matrix4x4 ans = { 0 };

		ans.m[0][0] = 2 / (right - left);
		ans.m[1][1] = 2 / (top - bottom);
		ans.m[2][2] = 1 / (farClip - nearClip);
		ans.m[3][0] = (left + right) / (left - right);
		ans.m[3][1] = (top + bottom) / (bottom - top);
		ans.m[3][2] = nearClip / (nearClip - farClip);
		ans.m[3][3] = 1;

		return ans;
	}

	Matrix4x4 MakeViewportMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {
		Matrix4x4 ans = { 0 };

		ans.m[0][0] = width / 2;
		ans.m[1][1] = height / 2 * -1;
		ans.m[2][2] = maxDepth - minDepth;
		ans.m[3][0] = left + width / 2;
		ans.m[3][1] = top + height / 2;
		ans.m[3][2] = minDepth;
		ans.m[3][3] = 1;

		return ans;
	}

	Vector3 TransformNormal(const Vector3& v, const Matrix4x4& m) {
		Vector3 result{
			v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
			v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
			v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2],
		};
		return result;
	}

} // namespace Math
