#ifndef COMPONENT_ORBITAL_H
#define COMPONENT_ORBITAL_H

struct OrbitalComponent {
    entity_id_t anchor; // The Entity being orbited
    float angular;
    float angular_speed;
    float distance;
    std::vector<entity_id_t> dependents; // Entities orbiting this entity
};

#endif
