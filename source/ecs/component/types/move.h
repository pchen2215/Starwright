#ifndef __COMPONENT_MOVE_H
#define __COMPONENT_MOVE_H

#include "generic.h"
#include "utils/vec2.h"

struct MoveComponent: public GenericComponent {
    vec2 pos;
    vec2 acc;
    vec2 vel;
};

#endif
