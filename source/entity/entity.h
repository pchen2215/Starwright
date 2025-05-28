#ifndef __ENTITY_H
#define __ENTITY_H

using entity = uint32_t;
constexpr entity null_entity = -1;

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
