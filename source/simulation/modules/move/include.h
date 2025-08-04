#ifndef __MOVE_MODULE_INCLUDE_H
#define __MOVE_MODULE_INCLUDE_H

#include "utils/spatial/vec2.h"
#include "common/id.h"

using move_ID = ID;
struct move_component { vec2 position; vec2 velocity; };

#endif
