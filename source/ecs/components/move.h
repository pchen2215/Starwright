#ifndef __MOVE_COMPONENT_H
#define __MOVE_COMPONENT_H

namespace ecs::cmp {

    struct move {
        mat::vec2d pos;
        mat::vec2d vel;

        constexpr void apply() { pos += vel; }
    };

}

#endif
