#ifndef COMPONENT_MOVE_H
#define COMPONENT_MOVE_H

#include "generic.h"
#include "utils/vec2.h"

struct MoveComponent: public GenericComponent {
    vec2 pos;
    vec2 acc;
    vec2 vel;
};

#endif
