#ifndef COMPONENT_ORBITAL_H
#define COMPONENT_ORBITAL_H

#include "../entity/defines.h"

/* Component Type 002 */
struct OrbitalComponent {
    Entity anchor = -1; // The Entity being orbited
    float angular = 0.0f;
    float angular_speed = 0.0f;
    float distance = 0.0f;
    std::vector<Entity> dependents; // Entities orbiting this Entity
};

#endif
