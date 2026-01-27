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

// arclib headers
#include <arclib/int.h>
#include <arclib/vec2.h>

// Use arclib fixed-width integer types
using arcl::int8;
using arcl::int16;
using arcl::int32;
using arcl::int64;
using arcl::uint8;
using arcl::uint16;
using arcl::uint32;
using arcl::uint64;

// Constants
static constexpr uint32 ID_NULL = -1; // null id

// TEMP
#include "util/units.h"
constexpr int MOVE_INTERVAL = 5;
// TEMP

#endif
