#ifndef __COMPONENT_MOVE_H
#define __COMPONENT_MOVE_H

#include "utils/vec2.h"

namespace component {

    /// <summary>
    /// Holds position and velocity data.
    /// </summary>
    struct move {
        vec2 position;
        vec2 velocity;
    };

} // namespace component

#endif
