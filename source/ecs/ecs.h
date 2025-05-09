#ifndef ENTITY_COMPONENT_SYSTEM_H
#define ENTITY_COMPONENT_SYSTEM_H

#include "entity.h"
#include "component/component.h"

/// <summary>
/// EntityComponentCtl provides an interface for the Entity-Component-System.
/// </summary>
class EntityComponentCtl {
    using ComponentKey = const char*;
public:
    EntityComponentCtl();
    ~EntityComponentCtl();

    void initialize();

    /**
     * @returns The number of entities.
     **/
    size_t entity_count() const;

    /**
     * @param e The entity whose existence to check.
     * @returns If the entity exists.
     **/
    bool entity_exists(Entity e) const;

    /**
     * @returns The number of component types.
     **/
    size_t component_count() const;

    /**
     * @returns A new entity.
     **/
    Entity make_entity();

    /**
     * @param e The entity to destroy.
     **/
    void destroy_entity(Entity e);

    /**
     * @param e The entity to attach the component to.
     * @returns The component data that was attached.
     **/
    template <typename C>
    C& attach_component(Entity e);

    /**
     * @param e The entity to attach the component to.
     * @param c The component data to attach to the entity.
     * @returns The component data that was attached.
     **/
    template <typename C>
    C& attach_component(Entity e, C c);

    /**
     * @param e The entity to detach the component from.
     **/
    template <typename C>
    void detach_component(Entity e);

    /**
     * @returns A view of the list of components of type C.
     **/
    template <typename C>
    ComponentList<C>::View get_listview();

    /**
     * @returns A read-only view of the list of components of type C.
     **/
    template <typename C>
    ComponentList<C>::ConstView get_listview_const();

    /**
     * @param required The minimum combination of components that is accepted.
     * @param check The component signature to check.
     **/
    static bool check_signature(const Signature& required, const Signature& check) {
        for (ComponentID id = 0; id < COMPONENT_LIMIT; id++) {
            if (required[id] && !check[id]) {
                return false;
            }
        }
        return true;
    }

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

/* Templated Function Implementation */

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
C& EntityComponentCtl::attach_component(Entity e, C c) {
    assert(entity_exists(e));
    // Update component signature
    ComponentID id = _component_ids[key<C>()];
    _signatures[e].set(id);
    // Attach component
    c.entity = e;
    return get_list<C>().insert(c);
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
ComponentList<C>::ConstView EntityComponentCtl::get_listview_const() {
    return get_list<C>().get_const_view();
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
