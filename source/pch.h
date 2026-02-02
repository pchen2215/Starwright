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

// ezlib headers
#include <ezlib/int.h>
#include <ezlib/vec2.h>

// Use ezlib fixed-width integer types
using ez::int8;
using ez::int16;
using ez::int32;
using ez::int64;
using ez::uint8;
using ez::uint16;
using ez::uint32;
using ez::uint64;

// Constants
static constexpr uint32 ID_NULL = -1; // null id

// TEMP
#include "util/units.h"
constexpr int MOVE_INTERVAL = 5;
// TEMP

#endif
