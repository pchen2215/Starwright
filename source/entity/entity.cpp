#include "entity.h"

Entity::Entity() {
    for (unsigned int i = 0; i < COMPONENT_LIMIT; i++) {
        m_components[i] = -1;
    }
}

component_id_t Entity::add_component(component_type_t type) {
    // TODO: implement
    return -1;
}

component_id_t Entity::get_component(component_type_t type) {
    // TODO: implement
    return -1;
}
