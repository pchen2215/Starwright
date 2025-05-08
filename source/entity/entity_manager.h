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
     * @returns The number of existing entities.
     **/
    size_t count() const;

    /**
     * @brief Creates a new entity.
     * @returns The new entity or -1 if a new entity could not be created.
     **/
    Entity create();

    /**
     * @brief Destroys the given entity.
     * @param e The entity to destroy.
     **/
    void destroy(Entity e);

    /**
     * @brief Removes all entities from the manager.
     **/
    void clear();

    /**
     * @brief Gets the component signature of a given entity.
     * @param e The entity to get the signature of.
     **/
    ComponentSignature& get_signature(Entity e);

private:
    Entity m_count;
    Entity m_next;
    std::vector<Entity> m_avaliable;
    std::unordered_map<Entity, ComponentSignature> m_signatures;
};

#endif
