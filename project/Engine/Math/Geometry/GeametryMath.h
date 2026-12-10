#pragma once

#include "AABB.h"

namespace Math {

	const Vector3 CenterAABB(const AABB& aabb);
	Vector3 ClosestPoint(const AABB& aabb, const Vector3& segment);

} // namespace Math
