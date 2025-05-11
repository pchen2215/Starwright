#ifndef __COMPONENT_ORBITAL_H
#define __COMPONENT_ORBITAL_H

#include "generic.h"
#include "../../entity.h"
#include "utils/ellipse.h"

struct OrbitComponent: public GenericComponent {
    Entity anchor = NULL_ENTITY; // The Entity being orbited
    std::vector<Entity> dependents; // Entities orbiting this Entity
    float angular_speed = 0.0f;
    ellipse ellipse;
};

#endif
