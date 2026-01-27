#ifndef __STATEDATA_MOVE_H
#define __STATEDATA_MOVE_H

namespace sd {

    /// <summary>
    /// sd::move holds basic kinematic data for world objects.
    /// </summary>
    struct move {
        arcl::vec2d position;
        arcl::vec2d velocity;

        /// <summary>
        /// Applies the velocity to position.
        /// </summary>
        constexpr void apply() { position += velocity; }
    };

}

#endif
