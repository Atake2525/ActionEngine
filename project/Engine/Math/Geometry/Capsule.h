#pragma once

#include "Vector3.h"

struct Capsule {
    Math::Vector3 start;   // 始点（底側の球の中心）
    Math::Vector3 end;     // 終点（上側の球の中心）
    float radius;    // 両端の球、および円柱部分の半径
};
