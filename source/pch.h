#ifndef __PCH_H
#define __PCH_H

// Primitives
#include "utils/types/int.h"
#include "utils/types/id.h"
#include <cfloat>

// Data Structures
#include <string>
#include <array>
#include <vector>
#include <stack>
#include <queue>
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

// Defines
#include "utils/units.h"
#define CRASH abort()
#define CONTEXT_MODULE friend class ctxproc
constexpr int MOVEMENT_INTERVAL = 10;

#endif
