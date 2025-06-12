#include "move_system.h"

// TODO: this needs to be rewritten once the move system is implemented for real
const component::move& MoveSystem::get_component(moveID id) const { return _data[id]; }

std::vector<gameID> MoveSystem::query(const BoundingBox& bbox) const {
    std::vector<ID> result = _tree.query(bbox);
    for (ID& id: result) { id = _id_map[id].game_id; }
    return result;
}

std::vector<gameID> MoveSystem::query(const vec2& pt, double r) const {
    BoundingBox bbox;
    bbox.set_x_max(pt.x + r);
    bbox.set_x_min(pt.x - r);
    bbox.set_y_max(pt.y + r);
    bbox.set_y_min(pt.y - r);
    std::vector<ID> result = _tree.query(bbox);
    for (size_t i = 0; i < result.size();) {
        if (vec2::distance(get_component(result[i]).position, pt) > r) {
            result[i] = result.back();
            result.pop_back();
        } else i++;
    }
    return result;
}

moveID MoveSystem::add(gameID id, const component::move& component) {
    moveID move_id = _id_map.insert({ id });
    moveID verify = _data.insert(component);
    assert(verify == move_id);
    _tree.attach(move_id);
    return move_id;
}

void MoveSystem::remove(moveID id) {
    _tree.detach(id);
    _id_map.recycle(id);
    _data.recycle(id);
}
