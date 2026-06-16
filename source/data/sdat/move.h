#ifndef __MOVE_DATA_H
#define __MOVE_DATA_H

// =======================================================================================

namespace sdat {

// =======================================================================================
// move STRUCT DEFINITION
// =======================================================================================

    /// <summary>
    /// sdat::move wraps a position and velocity component for simulation operations.
    /// </summary>
    struct move {
        mat::vec2d pos;
        mat::vec2d vel;

        /// <summary>
        /// Applies the velocity component to the position component.
        /// </summary>
        constexpr void apply() {
            pos += vel;
        }
    };

}

// =======================================================================================
#endif
