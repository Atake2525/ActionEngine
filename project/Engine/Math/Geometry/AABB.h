#include "Vector3.h"

#pragma once

struct AABB final
{
	Math::Vector3 min;
	Math::Vector3 max;

	static const AABB Zero;
	static const Math::Vector3 GetSize(const AABB& aabb);
	static const AABB MakeAABB(const Math::Vector3& center, const Math::Vector3& size);
};

inline AABB operator+=(AABB& aabb, const float& value) { return { aabb.min += value, aabb.max += value }; }

inline AABB operator+=(AABB& aabb1, const AABB& aabb2) { return { aabb1.min += aabb2.min, aabb1.max += aabb2.max }; }

inline AABB operator+=(AABB& aabb, const Math::Vector3& value) { return { aabb.min += value, aabb.max += value }; }

inline AABB operator-=(AABB& aabb, const float& value) { return { aabb.min -= value, aabb.max -= value }; }

inline AABB operator-=(AABB& aabb1, const AABB& aabb2) { return { aabb1.min -= aabb2.min, aabb1.max -= aabb2.max }; }

inline AABB operator-=(AABB& aabb, const Math::Vector3& value) { return { aabb.min -= value, aabb.max -= value }; }

inline AABB AddSize(AABB& aabb, const float& value) { return { aabb.min -= value, aabb.max += value }; }

inline AABB operator+(const AABB& aabb, const Math::Vector3 value) { return { aabb.min + value, aabb.max + value }; }

//inline AABB operator*(const AABB& aabb, const Vector3 value) {
//	AABB result;
//	result.min = aabb.min * value;
//	result.max = aabb.max * value;
//	return result;
//}

inline const Math::Vector3 AABB::GetSize(const AABB& aabb) { return { aabb.max - aabb.min }; }

inline const AABB AABB::MakeAABB(const Math::Vector3& center, const Math::Vector3& size) {
	return {
		.min{center.x - size.x * 0.5f, center.y - size.y * 0.5f, center.z - size.z * 0.5f},
		.max{center.x + size.x * 0.5f, center.y + size.y * 0.5f, center.z + size.z * 0.5f}
	};
}

inline const AABB AABB::Zero = AABB{ Math::Vector3::Zero, Math::Vector3::Zero };
