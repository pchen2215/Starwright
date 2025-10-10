#ifndef __MOVE_COMPONENT_H
#define __MOVE_COMPONENT_H

// Other-directory headers
#include "common/math/vec2.h"
#include "common/id.h"

// Component ID for move components
using move_cmp_ID = ID;

/// <summary>
/// struct move_cmp holds basic kinematic data for world objects.
/// </summary>
struct move_cmp {
    vec2 position;
    vec2 velocity;

    /// <summary>
    /// Applies the velocity of the move component to its position.
    /// </summary>
    constexpr void apply() { position += velocity; }
};

/// <summary>
/// struct orbit_move_cmp is an extension of the move component
/// that holds both a move_cmp and and auxiliary data related to
/// movement processing for set-orbit objects.
/// </summary>
struct orbit_move_cmp {
    move_cmp move;
    vec2 delta_v;
    float mass = 0;
    uint32 num_satellites = 0;
};

#endif
