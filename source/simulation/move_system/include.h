#ifndef __MOVE_SYSTEM_INCLUDE_H
#define __MOVE_SYSTEM_INCLUDE_H

#include "utils/spatial/vec2.h"
#include "common/id.h"

using moveID = ID;
struct move_component { vec2 position; vec2 velocity; };

#endif
