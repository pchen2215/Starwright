#ifndef __MOVE_COMPONENTS_H
#define __MOVE_COMPONENTS_H

#include "utils/vec2.h"

namespace component {

    /// <summary>
    /// Holds position and velocity data.
    /// </summary>
    struct move {
        vec2 position;
        vec2 velocity;
    };

}

#endif
