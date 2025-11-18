#ifndef __MOVE_COMPONENT_H
#define __MOVE_COMPONENT_H

// Other-directory headers
#include "common/math/vec2.h"

namespace cmp {

    /// <summary>
    /// Struct cmp::move holds basic kinematic data for world objects.
    /// </summary>
    struct move {
        vec2 position;
        vec2 velocity;

        /// <summary>
        /// Applies the velocity of the move component to its position.
        /// </summary>
        constexpr void apply() { position += velocity; }
    };

    /// <summary>
    /// Struct cmp::orbit_move is an extension of the move component
    /// that holds both a move component and and auxiliary data related
    /// to movement processing for set-orbit objects.
    /// </summary>
    struct orbit_move {
        move move;
        vec2 delta_v;
        float mass = 0;
        uint32 num_satellites = 0;
    };

}

#endif
