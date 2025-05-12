#ifndef __COMPONENT_MOVE_H
#define __COMPONENT_MOVE_H

#include "utils/vec2.h"
#include <entt/entt.hpp>

struct MoveComponent {
    vec2 pos;
    vec2 vel;
    entt::entity anchor;
};

#endif
