#ifndef COMPONENT_MOVE_H
#define COMPONENT_MOVE_H

#include "generic.h"

struct Acceleration {
    float magnitude = 0.0f; // TODO: label units
    float direction = 0.0f; // clockwise radians from positive x-axis
};

struct Velocity {
    float magnitude = 0.0f; // TODO: label units
    float direction = 0.0f; // clockwise radians from positive x-axis
};

struct MoveComponent: public GenericComponent {
    Acceleration acc;
    Velocity vel;
};

#endif
