#ifndef __KMOVE_DATA_H
#define __KMOVE_DATA_H

// =======================================================================================

#include "move.h"

namespace sdat {

// =======================================================================================
// kmove STRUCT DEFINITION
// =======================================================================================

    /// <summary>
    /// sdat::kmove wraps a sdat::move instance with data required by the orbit routine
    /// to update move data for bodies undertaking a permanent kepler orbit.
    /// </summary>
    struct kmove {
        move move;
        mat::vec2d dv;
        f64 mass = 0;
        u32 num_satellites = 0;
    };

}

// =======================================================================================
#endif
