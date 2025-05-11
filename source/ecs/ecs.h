#ifndef __ENTITY_COMPONENT_SYSTEM_H
#define __ENTITY_COMPONENT_SYSTEM_H

#include "entity.h"
#include "component/component.h"

/// <summary>
/// EntityComponentCtl provides an interface for the Entity-Component-System.
/// It handles creating/destroying entities and attaching/detaching components.
/// It provides access to views which allows read and write access into component lists.
/// </summary>
class EntityComponentCtl {
    using ComponentKey = const char*;
public:
    EntityComponentCtl();
    ~EntityComponentCtl();

    /// <summary>
    /// Initializes the Entity-Component control.
    /// If the control has already been initialized, this will do nothing.
    /// </summary>
    void initialize();

    /// <summary>
    /// Getter for entity count.
    /// </summary>
    /// <returns>The number of entities.</returns>
    size_t entity_count() const;

    /// <summary>
    /// Checks if an entity exists.
    /// </summary>
    /// <param name="e">The entity whose existence to check.</param>
    /// <returns>Whether or not the entity exists.</returns>
    bool entity_exists(Entity e) const;

    /// <summary>
    /// Getter for component count.
    /// </summary>
    /// <returns>The number of components in the ECS.</returns>
    size_t component_count() const;

    /// <summary>
    /// Creates a new entity.
    /// </summary>
    /// <returns>The new entity.</returns>
    Entity make_entity();

    /// <summary>
    /// Destroys an entity.
    /// </summary>
    /// <param name="e">The entity to destroy.</param>
    void destroy_entity(Entity e);

    /// <summary>
    /// Attaches a component of type C to an entity.
    /// The new component data will have default values.
    /// </summary>
    /// <typeparam name="C">The component to attach.</typeparam>
    /// <param name="e">The entity to attach the component to.</param>
    /// <returns>The component data that was attached.</returns>
    template <typename C>
    C& attach_component(Entity e);

    /// <summary>
    /// Detaches the component of type C from an entity.
    /// </summary>
    /// <typeparam name="C">The comonent to detach.</typeparam>
    /// <param name="e">The entity to detach the component from.</param>
    template <typename C>
    void detach_component(Entity e);

    /// <summary>
    /// Gets a read-only view of the list of components of type C.
    /// </summary>
    /// <typeparam name="C">The component whose list to get a view of.</typeparam>
    /// <returns>A read-only view of the list of components of type C.</returns>
    template <typename C>
    ComponentList<C>::View get_listview();

    /// <summary>
    /// Gets a writable view of the list of components of type C.
    /// </summary>
    /// <typeparam name="C">The component whose list to get a view of.</typeparam>
    /// <returns>A writable view of the list of components of type C.</returns>
    template <typename C>
    ComponentList<C>::WriteView get_listview_writable();
private:
    /* Entity Handlers */
    Entity _next_entity;
    ComponentID _next_component;

    /* Component Handlers */
    std::unordered_map<Entity, Signature> _signatures;
    std::unordered_map<ComponentKey, ComponentID> _component_ids;
    std::array<iComponentList*, COMPONENT_LIMIT> _component_lists;

    /* Private Helpers */
    template <typename C> ComponentKey key() const;
    template <typename C> void register_component();
    template <typename C> ComponentList<C>& get_list();
};

/* Templated Function Definition */

template <typename C>
C& EntityComponentCtl::attach_component(Entity e) {
    assert(entity_exists(e));
    // Update component signature
    ComponentID id = _component_ids[key<C>()];
    _signatures[e].set(id);
    // Attach component
    return get_list<C>().insert({ e });
}

template <typename C>
void EntityComponentCtl::detach_component(Entity e) {
    assert(entity_exists(e));
    // Update component signature
    ComponentID id = _component_ids[key<C>()];
    _signatures[e].reset(id);
    // Detach component
    get_list<C>().erase(e);
}

template <typename C>
ComponentList<C>::View EntityComponentCtl::get_listview() {
    return get_list<C>().get_view();
}

template <typename C>
ComponentList<C>::WriteView EntityComponentCtl::get_listview_writable() {
    return get_list<C>().get_write_view();
}

template <typename C>
EntityComponentCtl::ComponentKey EntityComponentCtl::key() const {
    static_assert(std::derived_from<C, GenericComponent>);
    static_assert(!std::is_same<C, GenericComponent>::value);

    ComponentKey key = typeid(C).name();
    return key;
}

template <typename C>
void EntityComponentCtl::register_component() {
    ComponentKey k = key<C>();
    if (!_component_ids.contains(k)) {
        _component_lists[_next_component] = new ComponentList<C>();
        _component_ids[k] = _next_component++;
    }
}

template <typename C>
ComponentList<C>& EntityComponentCtl::get_list() {
    ComponentID id = _component_ids[key<C>()];
    return *static_cast<ComponentList<C>*>(_component_lists[id]);
}

#endif
