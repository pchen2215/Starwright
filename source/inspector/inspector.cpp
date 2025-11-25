#include "inspector.h"
#include "simulation/simulation.h"

Inspector::Inspector(): _simulation(nullptr) { }

Inspector::Inspector(const Simulation& simulation):
    _simulation(nullptr) {
    attach(simulation);
}

void Inspector::attach(const Simulation& simulation) {
    if (_simulation == &simulation) { return; }
    if (_simulation != nullptr) { detach(); }
    _simulation = &simulation;

    /* TODO: implement inspector-side state changes from attaching */

}

void Inspector::detach() {
    if (_simulation == nullptr) { return; }

    /* TODO: implement inspector-side state changes from detaching */

    _simulation = nullptr;
}

std::vector<id_t>& Inspector::query_map(AABB bounds) const {
    _map_query_result.clear();
    _simulation->_move_ctx.query(bounds, _map_query_result);
    return _map_query_result;
}

vec2 Inspector::query_position(id_t obj) const {
    return _simulation->_move_ctx.get_component(obj).position;
}
