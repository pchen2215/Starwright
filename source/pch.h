#ifndef __PCH_H
#define __PCH_H

// Data Structures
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

// Input/Output
#include <iostream>
#include <iomanip>

// Miscellaneous
#include <algorithm>
#include <utility>
#include <cmath>
#include <numbers>
#include <cassert>

// Utilities
#include "util/util.h"

// extendlib headers
#include <exl/int.h>
#include <exl/float.h>
#include <exl/vec2.h>

// Use extendlib type aliases
using exl::i8;
using exl::i16;
using exl::i32;
using exl::i64;
using exl::u8;
using exl::u16;
using exl::u32;
using exl::u64;

using exl::f32;
using exl::f64;

// Constants
static constexpr u32 ID_NULL = -1; // null id

// TEMP
#include "util/units.h"
inline constexpr i32 MOVE_INTERVAL = 5;
inline constexpr i32 MOVE_INTERVAL2 = MOVE_INTERVAL * MOVE_INTERVAL;
// TEMP

#endif
