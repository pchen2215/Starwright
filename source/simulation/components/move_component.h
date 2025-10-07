#ifndef __MOVE_COMPONENT_H
#define __MOVE_COMPONENT_H

// Other-directory headers
#include "common/math/vec2.h"

struct move_cmp {
    vec2 position;
    vec2 velocity;

    /// <summary>
    /// Applies the velocity of the move component to its position.
    /// </summary>
    constexpr void apply() { position += velocity; }
};

#endif
