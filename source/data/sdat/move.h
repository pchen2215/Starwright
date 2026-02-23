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
        exl::vec2d pos;
        exl::vec2d vel;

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
