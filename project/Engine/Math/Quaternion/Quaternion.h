#pragma once

namespace Math {
	struct Quaternion
	{
		float x, y, z, w;
	};

	inline Quaternion operator/(const Quaternion& q1, float& n) { return { q1.x / n, q1.y / n, q1.z / n, q1.w / n }; }
	inline Quaternion operator-(const Quaternion& q1, float& n) { return { q1.x - n, q1.y - n, q1.z - n, q1.w - n }; }
	inline Quaternion operator*(const Quaternion q1, float n) { return { q1.x * n, q1.y * n, q1.z * n, q1.w * n }; }
	inline Quaternion operator*(float n, Quaternion q1) { return { q1.x * n, q1.y * n, q1.z * n, q1.w * n }; }
	inline Quaternion operator+(const Quaternion& q1, float n) { return { q1.x + n, q1.y + n, q1.z + n, q1.w + n }; }
	inline Quaternion operator-(const Quaternion& q1) { return { -q1.x, -q1.y, -q1.z, -q1.w }; }
	inline Quaternion operator-=(Quaternion& q1, const Quaternion& q2) { q1.w -= q2.w; q1.x -= q2.x; q1.y -= q2.y; q1.z -= q2.z; return q1; }
	inline Quaternion operator+(Quaternion q1, Quaternion q2) { return { q1.x + q2.x, q1.y + q2.y, q1.z + q2.z, q1.w + q2.w }; }
	inline Quaternion operator*(Quaternion q1, Quaternion q2) { return { q1.x * q2.x, q1.y * q2.y, q1.z * q2.z, q1.w * q2.w }; }
} // namespace Math
