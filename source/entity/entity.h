#ifndef ENTITY_H
#define ENTITY_H

class Entity {
public:
    /**
     * @brief Default constructor.
     **/
    Entity();

    /**
     * @brief Adds a component to the entity.
     * @param type The type of the component to add.
     * @returns The ID of the added component,
     * or -1 if the entity already has a component of that type.
     **/
    component_id_t add_component(component_type_t type);

    /**
     * @brief Gets the entity component of the given type.
     * @param type The type of the component to get.
     * @returns The ID of the component of the given type,
     * or -1 if the entity does not have a component of that type.
     **/
    component_id_t get_component(component_type_t type);

private:
    std::array<component_id_t, COMPONENT_LIMIT> m_components;
};

#endif
