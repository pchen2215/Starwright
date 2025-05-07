#ifndef ENTITY_H
#define ENTITY_H

#include "defines.h"
#include "../component/component.h"
#include <bitset>

class EntityUtil {
public:
    EntityUtil() = delete;

    /**
     * @brief Initializes the EntityUtil system.
     *
     * This will destroy all existing Entities.
     **/
    static void initialize();

    /**
     * @returns The number of existing Entities.
     **/
    static size_t count();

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
     * @brief Adds the specified Component to an Entity.
     *
     * If the Entity already has the Component, this will do nothing.
     * @param e The Entity to add the Component to.
     * @param c The Component to add to the Entity.
     **/
    static void add_component(Entity e, Component c);

private:
    static int32_t m_count;
    static std::queue<Entity> m_avaliable;
    static std::array<std::bitset<NUM_COMPONENTS>, ENTITY_LIMIT> m_taken;
};

#endif
