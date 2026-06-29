#pragma once
#include "common/types.h"
#include "common/math/vec2.h"

#define IM_VEC2_CLASS_EXTRA \
    ImVec2(const mat::vec2f& v): x(v.x), y(v.y) { } \
    operator mat::vec2f() const { return mat::vec2f(x, y); }
