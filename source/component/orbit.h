#ifndef __COMPONENT_ORBITAL_H
#define __COMPONENT_ORBITAL_H

#include <entt/entt.hpp>

struct OrbitComponent {
    entt::entity anchor = entt::null; // The Entity being orbited
};

#endif
