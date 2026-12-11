#include "GeametryMath.h"
#include <algorithm>

namespace Math {

	const Vector3 CenterAABB(const AABB& aabb) { return (aabb.max - aabb.min) / 2 + aabb.min; }

	Vector3 ClosestPoint(const AABB& aabb, const Vector3& segment) { return { std::clamp(segment.x, aabb.min.x, aabb.max.x), std::clamp(segment.y, aabb.min.y, aabb.max.y), std::clamp(segment.z, aabb.min.z, aabb.max.z) }; }

} // namespace Math
