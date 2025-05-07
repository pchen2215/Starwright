#ifndef ENTITY_H
#define ENTITY_H

#include "../component/component.h"
#include <bitset>

using Entity = int32_t;
constexpr int32_t ENTITY_LIMIT = 1000000;

class EntityUtil {
public:
    /**
     * @brief Initializes the EntityUtil system.
     * 
     * This will destroy all existing Entities.
     **/
    static void initialize();

    /**
     * @returns The number of existing Entities.
     **/
    static int32_t count();

    /**
     * @brief Creates a new Entity.
     * @returns The new Entity or -1 if a new Entity could not be created.
     **/
    static Entity create();

    /**
     * @brief Destroys the given Entity.
     * @param e The ID of the Entity to destroy.
     **/
    static void destroy(Entity e);

    /**
     * @brief Destroys all existing Entries.
     **/
    static void destroy_all();

    /**
     * @brief Adds the specified component to an Entity.
     * 
     * If the Entity already has the component, this will do nothing.
     * @param c The component to add to the Entity.
     **/
    static void add_component(Component c);

private:
    static int32_t m_count;
    static std::queue<Entity> m_avaliable;
    static std::array<std::bitset<COMPONENT_LIMIT>, ENTITY_LIMIT> m_taken;
};

#endif
