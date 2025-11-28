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

std::vector<id_t>& Inspector::query_map(rect bounds) const {
    _map_query_result.clear();
    _simulation->_move_ctx.query(bounds, _map_query_result);
    return _map_query_result;
}

vec2 Inspector::query_position(id_t obj) const {
    return _simulation->_move_ctx.get_component(obj).position;
}

obj_type Inspector::query_object_type(id_t obj) const {
    // TEMP this entire logic is hardcoded for the demo galaxy
    obj %= 27;
    if (obj == 0) { return obj_type::STAR; }
    if (obj == 1 || obj == 2 || obj == 3 ||
        obj == 5 || obj == 6 || obj == 11 ||
        obj == 19 || obj == 25) { return obj_type::PLANET; }
    return obj_type::MOON;
    // TEMP
}

std::string Inspector::query_object_name(id_t obj) const {
    // TEMP this entire logic is hardcoded for the demo galaxy
    static std::vector<std::string> NAMES = {
        "Sol",
        "Mercury",
        "Venus",
        "Earth", "Luna",
        "Mars",
        "Jupiter", "Io", "Europa", "Ganymede", "Callisto",
        "Saturn", "Mimas", "Enceladus", "Tethys", "Dione", "Rhea", "Titan", "Iapetus",
        "Uranus", "Miranda", "Ariel", "Umbriel", "Titania", "Oberon",
        "Neptune", "Triton"
    };
    return NAMES[obj % 27];
    // TEMP
}
