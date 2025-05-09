#ifndef COMPONENT_POSITION_H
#define COMPONENT_POSITION_H

#include "generic.h"
#include "util/vec2.h"

struct PositionComponent: public GenericComponent {
    vec2 position;
    double direction = 0.0; // Direction in clockwise radians from positive x-axis
};

#endif
