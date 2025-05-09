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
    EntityComponentCtl(): _next_entity(0), _next_component(0) {
        for (ComponentID i = 0; i < COMPONENT_LIMIT; i++) {
            _component_lists[i] = nullptr;
        }
    }
    ~EntityComponentCtl() {
        for (iComponentList* list : _component_lists) {
            delete list;
        }
    }

    void initialize() {
        register_component<PositionComponent>();
        register_component<MoveComponent>();
        register_component<OrbitComponent>();
    }

    /**
     * @returns The number of entities.
     **/
    size_t entity_count() const {
        return _signatures.size();
    }

    /**
     * @param e The entity whose existence to check.
     * @returns If the entity exists.
     **/
    bool entity_exists(Entity e) const {
        return _signatures.contains(e);
    }

    /**
     * @returns The number of component types.
     **/
    size_t component_count() const {
        return _next_component;
    }

    /**
     * @returns A new entity.
     **/
    Entity make_entity() {
        _signatures[_next_entity] = Signature();
        return _next_entity++;
    }

    /**
     * @param e The entity to destroy.
     **/
    void destroy_entity(Entity e) {
        _signatures.erase(e);
        for (iComponentList* list : _component_lists) {
            list->delete_entity(e);
        }
    }

    /**
     * @param e The entity to attach the component to.
     * @returns The component data that was attached.
     **/
    template <typename C>
    C& attach_component(Entity e) {
        assert(entity_exists(e));
        // Update component signature
        ComponentID id = _component_ids[key<C>()];
        _signatures[e].set(id);
        // Attach component
        return get_list<C>().insert({ e });
    }

    /**
     * @param e The entity to attach the component to.
     * @param c The component data to attach to the entity.
     * @returns The component data that was attached.
     **/
    template <typename C>
    C& attach_component(Entity e, C c) {
        assert(entity_exists(e));
        // Update component signature
        ComponentID id = _component_ids[key<C>()];
        _signatures[e].set(id);
        // Attach component
        c.entity = e;
        return get_list<C>().insert(c);
    }

    /**
     * @param e The entity to detach the component from.
     **/
    template <typename C>
    void detach_component(Entity e) {
        assert(entity_exists(e));
        // Update component signature
        ComponentID id = _component_ids[key<C>()];
        _signatures[e].reset(id);
        // Detach component
        get_list<C>().erase(e);
    }

    /**
     * @returns A view of the list of components of type C.
     **/
    template <typename C>
    ComponentList<C>::View get_listview() {
        return get_list<C>().get_view();
    }

    /**
     * @returns A read-only view of the list of components of type C.
     **/
    template <typename C>
    ComponentList<C>::ConstView get_listview_const() {
        return get_list<C>().get_const_view();
    }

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
    Entity _next_entity;
    ComponentID _next_component;

    std::unordered_map<Entity, Signature> _signatures;
    std::unordered_map<ComponentKey, ComponentID> _component_ids;
    std::array<iComponentList*, COMPONENT_LIMIT> _component_lists;

    template <typename C>
    ComponentKey key() const {
        static_assert(std::derived_from<C, GenericComponent>);
        static_assert(!std::is_same<C, GenericComponent>::value);

        ComponentKey key = typeid(C).name();
        return key;
    }

    template <typename C>
    void register_component() {
        ComponentKey k = key<C>();
        if (!_component_ids.contains(k)) {
            _component_lists[_next_component] = new ComponentList<C>();
            _component_ids[k] = _next_component++;
        }
    }

    template <typename C>
    ComponentList<C>& get_list() {
        ComponentID id = _component_ids[key<C>()];
        return *static_cast<ComponentList<C>*>(_component_lists[id]);
    }
};

#endif
