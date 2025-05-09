#include "ecs.h"

EntityComponentCtl::EntityComponentCtl(): _next_entity(0), _next_component(0) {
    for (ComponentID i = 0; i < COMPONENT_LIMIT; i++) {
        _component_lists[i] = nullptr;
    }
}
EntityComponentCtl::~EntityComponentCtl() {
    for (iComponentList* list : _component_lists) {
        delete list;
    }
}

void EntityComponentCtl::initialize() {
    register_component<PositionComponent>();
    register_component<MoveComponent>();
    register_component<OrbitComponent>();
}

size_t EntityComponentCtl::entity_count() const {
    return _signatures.size();
}

bool EntityComponentCtl::entity_exists(Entity e) const {
    return _signatures.contains(e);
}

size_t EntityComponentCtl::component_count() const {
    return _next_component;
}

Entity EntityComponentCtl::make_entity() {
    _signatures[_next_entity] = Signature();
    return _next_entity++;
}

void EntityComponentCtl::destroy_entity(Entity e) {
    _signatures.erase(e);
    for (iComponentList* list : _component_lists) {
        list->delete_entity(e);
    }
}
