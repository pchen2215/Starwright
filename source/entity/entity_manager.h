#ifndef ENTITY_MANAGER_H
#define ENTITY_MANAGER_H

#include "defines.h"
#include "component/component.h"
#include <bitset>

class EntityManager {
public:
    /**
     * @brief Default constructor.
     **/
    EntityManager();

    /**
     * @returns The number of existing Entities.
     **/
    size_t count() const;

    /**
     * @brief Creates a new Entity.
     * @returns The new Entity or -1 if a new Entity could not be created.
     **/
    Entity create();

    /**
     * @brief Destroys the given Entity.
     * @param e The ID of the Entity to destroy.
     **/
    void destroy(Entity e);

    /**
     * @brief Removes all Entities from the EntityManager.
     **/
    void clear();

    /**
     * @brief Gets the ComponentSignature of a given Entity.
     * @param e The Entity to get the signature of.
     **/
    ComponentSignature& get_signature(Entity e);

private:
    Entity m_count;
    Entity m_next;
    std::vector<Entity> m_avaliable;
    std::unordered_map<Entity, ComponentSignature> m_signatures;
};

#endif
