#include "inspector.h"
#include "simulation/simulation.h"

Inspector::Inspector(): _simulation(nullptr) { }
Inspector::Inspector(const Simulation& simulation): _simulation(&simulation) { }

void Inspector::attach(const Simulation& simulation) {
    _simulation = &simulation;
}

void Inspector::detach() {
    /* TODO: implement this */
}

std::vector<id_t>& Inspector::query_map(AABB bounds) const {
    _map_query_result.clear();
    _simulation->_move_ctx.query(bounds, _map_query_result);
    return _map_query_result;
}

vec2 Inspector::query_position(id_t obj) const {
    return _simulation->_move_ctx.get_component(obj).position;
}
