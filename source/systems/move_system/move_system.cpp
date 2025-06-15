#include "move_system.h"

// TEMP IMPLEMENTATION
void MoveSystem::run() {
    for (moveID i = 0; i < _nodes.size(); i++) if (_nodes.valid(i)) { _nodes[i].process(); }
}

component::move& MoveSystem::get_component(moveID id) {
    switch (_id_map[id].outer) {
        case FREE_MOVING: return _data[_id_map[id].inner];
        case NODE: return _nodes[_id_map[id].inner].component();
        default: return _nodes[_id_map[id].outer][_id_map[id].inner];
    }
}

const component::move& MoveSystem::get_component(moveID id) const {
    switch (_id_map[id].outer) {
        case FREE_MOVING: return _data[_id_map[id].inner];
        case NODE: return _nodes[_id_map[id].inner].component();
        default: return _nodes[_id_map[id].outer][_id_map[id].inner];
    }
}

std::vector<gameID> MoveSystem::query(const BoundingBox& bbox) const {
    std::vector<ID> result = _tree.query(bbox);
    // for (ID& id: result) { id = _id_map[id].game_id; }
    return result;
}

moveID MoveSystem::add(gameID id, const component::move& component) {
    moveID move_id = _id_map.insert({ id, FREE_MOVING, _data.insert(component) });
    _tree.attach(move_id);
    return move_id;
}

void MoveSystem::remove(moveID id) {
    _tree.detach(id);
    _data.recycle(id);
    _id_map.recycle(id);
}

// TEMP
#include "utils/gravity.h"
void MoveSystem::test_generate_node(const vec2& pos) {
    static gameID gid = id::null - 1;
    moveID n = _id_map.insert({ gid--, NODE, _nodes.insert() });
    OrbitNode& node = _nodes[_id_map[n].inner];
    node.allocate(1, 1);
    node.set_id(n);
    node.set_component({ pos });

    std::vector<gameID> add_to_tree;
    add_to_tree.emplace_back(n);

    constexpr double STAR_MASS = 332946.0;
    node.set_focus(pos, STAR_MASS);
    moveID star = add(gid--);

    constexpr double PLANET_MASS = 1.0;
    constexpr double PLANET_DIST = 1.0;
    vec2 planet_velocity = { 0, MOVEMENT_INTERVAL * gravity::init_velocity(STAR_MASS, PLANET_DIST) };
    moveID planet = _id_map.insert({ gid--, _nodes.size() - 1, node.set_planet(0, { pos + vec2(PLANET_DIST, 0), planet_velocity }, PLANET_MASS) });
    add_to_tree.emplace_back(planet);

    constexpr double MOON_DIST = PLANET_DIST + (384400 * units::KM_TO_AU);
    vec2 moon_velocity = { 0, MOVEMENT_INTERVAL * gravity::init_velocity(PLANET_MASS, MOON_DIST - PLANET_DIST) };
    moon_velocity += planet_velocity;
    moveID moon = _id_map.insert({ gid--, _nodes.size() - 1, node.set_moon(0, { pos + vec2(MOON_DIST, 0), moon_velocity }) });
    add_to_tree.emplace_back(moon);

    for (gameID id: add_to_tree) { _tree.attach(id); }
}
