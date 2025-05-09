#ifndef COMPONENT_ORBITAL_H
#define COMPONENT_ORBITAL_H

#include "generic.h"
#include "../../entity.h"

struct OrbitComponent: public GenericComponent {
    Entity anchor = NULL_ENTITY; // The Entity being orbited
    float angular = 0.0f;
    float angular_speed = 0.0f;
    float distance = 0.0f;
    std::vector<Entity> dependents; // Entities orbiting this Entity
};

#endif
