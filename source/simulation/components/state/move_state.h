#ifndef __MOVE_STATE_H
#define __MOVE_STATE_H

// Other-directory headers
#include "common/math/vec2.h"

namespace comp {

    struct move_state {
        vec2 position;
        vec2 velocity;
    };

}

#endif
