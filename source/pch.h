#ifndef __PCH_H
#define __PCH_H

// ==============================================
// Standard Library

#include <string>
#include <array>
#include <vector>
#include <stack>
#include <queue>
#include <list>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

#include <iostream>
#include <iomanip>

#include <algorithm>
#include <cassert>
#include <cmath>
#include <numbers>
#include <ranges>
#include <utility>

// ==============================================
// Internal

#include "common/types.h"
#include "common/math/vec2.h"

#include "util/util.h"

#include "util/units.h" // TEMP

// TEMP find better place to put these
static constexpr i32 MOVE_INTERVAL = 10; 
static constexpr i32 MOVE_INTERVAL2 = MOVE_INTERVAL * MOVE_INTERVAL;

#endif
