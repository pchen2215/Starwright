#ifndef __COMPONENT_ORBITAL_H
#define __COMPONENT_ORBITAL_H

#include <entt/entt.hpp>

namespace component {

    struct orbit {
        vec2 pos; // relative position to anchor
        vec2 vel;
        entt::entity anchor;
        float anchor_mass;
    };

}

#endif
