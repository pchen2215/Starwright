#ifndef __STATEDATA_MOVE_H
#define __STATEDATA_MOVE_H

// Higher-level headers
#include "common/math/vec2.h"

namespace sd {

    /// <summary>
    /// sd::move holds basic kinematic data for world objects.
    /// </summary>
    struct move {
        vec2 position;
        vec2 velocity;

        /// <summary>
        /// Applies the velocity to position.
        /// </summary>
        constexpr void apply() { position += velocity; }
    };

}

#endif
