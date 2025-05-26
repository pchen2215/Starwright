#ifndef __ENTITY_CREATOR
#define __ENTITY_CREATOR

#include "entity.h"

class EntityCreator {
public:
    EntityCreator();

    /// <summary>
    /// Creates a new entity.
    /// </summary>
    /// <returns>The new entity.</returns>
    entity create();

    /// <summary>
    /// Destroys an entity.
    /// The EntityCreator will not check if the specified entity actually exists.
    /// </summary>
    /// <param name="e">The entity to destroy.</param>
    void destroy(entity e);
private:
    entity _next;
    std::queue<entity> _recycle;
};

#endif
