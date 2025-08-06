#include "move_module.h"
#include "common/async/async.h"

MoveModule::MoveModule(): _tree(*this) { }
void MoveModule::initialize(const BoundingBox& area) { _tree.initialize(area); }

void MoveModule::run() {
    constexpr int JOBS_PER_WORKER = 2;
    const size_t num_jobs = async::worker_count() * JOBS_PER_WORKER;
    const size_t job_size = _nodes.size() / num_jobs;

    // Queue async jobs
    for (size_t i = 0; i < num_jobs; i++) {
        size_t begin = job_size * i;
        size_t end = begin + job_size;
        auto job = [j = begin, k = end, &nodes = _nodes]() mutable {
            for (; j < k; j++) { nodes[j].process(); }
        };
        async::queue_job(job);
    }

    // Compute remaining nodes and wait for async jobs to finish
    for (size_t i = job_size * num_jobs; i < _nodes.size(); i++) { _nodes[i].process(); }
    async::wait();
}

move_component& MoveModule::get_component(move_ID id) {
    switch (_component_info_map[id].outer) {
        case FREE: return _data[_component_info_map[id].inner];
        case NODE: return _nodes[_component_info_map[id].inner].component();
        default: return _nodes[_component_info_map[id].outer][_component_info_map[id].inner];
    }
}

const move_component& MoveModule::get_component(move_ID id) const {
    switch (_component_info_map[id].outer) {
        case FREE: return _data[_component_info_map[id].inner];
        case NODE: return _nodes[_component_info_map[id].inner].component();
        default: return _nodes[_component_info_map[id].outer][_component_info_map[id].inner];
    }
}

std::vector<entity_ID> MoveModule::query(const BoundingBox& bbox) const {
    std::vector<ID> result = _tree.query(bbox);
    for (ID& id: result) { id = _component_info_map[id].entity_id; }
    return result;
}

move_ID MoveModule::create_component(entity_ID id, const vec2& position, const vec2& velocity) {
    // TODO: come back and make this make sense (instead of adding as free by default make it check if it should be in a node)
    move_ID move_id = _component_info_map.insert(id, FREE, _data.insert(position, velocity));
    _tree.attach(move_id);
    return move_id;
}

void MoveModule::destroy_component(move_ID id) {
    _tree.detach(id);
    _data.erase(id);
    _component_info_map.erase(id);
}

// TEMP
#include "utils/gravity.h"
void MoveModule::test_generate_node(const vec2& pos) {
    static entity_ID id = 0;

    // Add node
    idx_t node_index = _nodes.size();
    move_ID node_move_id = _component_info_map.insert(id++, NODE, node_index);
    _nodes.emplace_back();
    OrbitNode& node = _nodes[node_index];
    node.allocate(8, 18);
    node.set_id(node_move_id);
    node.set_position(pos);
    _tree.attach(node_move_id);

    // Add star
    constexpr double STAR_MASS = 332946.0;
    node.set_focus(pos, STAR_MASS);
    move_ID star_move_id = create_component(id++, pos);
    _tree.attach(star_move_id);

    // Add planets
    std::array<double, 8> planet_distances;
    planet_distances[0] = 0.39;
    planet_distances[1] = 0.72;
    planet_distances[2] = 1.0;
    planet_distances[3] = 1.52;
    planet_distances[4] = 5.2;
    planet_distances[5] = 9.54;
    planet_distances[6] = 19.2;
    planet_distances[7] = 30.06;

    std::array<double, 8> planet_masses;
    planet_masses[0] = 0.0553;
    planet_masses[1] = 0.815;
    planet_masses[2] = 1.0;
    planet_masses[3] = 0.107;
    planet_masses[4] = 317.8;
    planet_masses[5] = 95.2;
    planet_masses[6] = 14.5;
    planet_masses[7] = 17.1;

    std::array<double, 8> planet_move_ids;
    std::array<vec2, 8> planet_init_velocities;
    for (int i = 0; i < 8; i++) {
        planet_init_velocities[i].y = MOVEMENT_INTERVAL * gravity::init_velocity(STAR_MASS, planet_distances[i]);
        vec2 planet_pos = { planet_distances[i], 0 };
        OrbitNode::idx_t index = node.set_planet(0, { planet_pos + pos, planet_init_velocities[i] }, planet_masses[i]);
        planet_move_ids[i] = _component_info_map.insert(id++, node_index, index);
        _tree.attach(planet_move_ids[i]);
    }

    // Add moons
    std::array<double, 18> moon_distances;
    std::array<idx_t, 18> moon_planets;

    // Luna
    moon_distances[0] = 384000 * units::KM_TO_AU;
    moon_planets[0] = 2;

    // Jovian moons
    moon_distances[1] = 421800 * units::KM_TO_AU;
    moon_distances[2] = 671100 * units::KM_TO_AU;
    moon_distances[3] = 1070400 * units::KM_TO_AU;
    moon_distances[4] = 1882700 * units::KM_TO_AU;
    for (int i = 1; i <= 4; i++) { moon_planets[i] = 4; }

    // Saturnian moons
    moon_distances[5] = 186000 * units::KM_TO_AU;
    moon_distances[6] = 238400 * units::KM_TO_AU;
    moon_distances[7] = 295000 * units::KM_TO_AU;
    moon_distances[8] = 377700 * units::KM_TO_AU;
    moon_distances[9] = 527200 * units::KM_TO_AU;
    moon_distances[10] = 1221900 * units::KM_TO_AU;
    moon_distances[11] = 3561700 * units::KM_TO_AU;
    for (int i = 5; i <= 11; i++) { moon_planets[i] = 5; }

    // Uranian moons
    moon_distances[12] = 129858 * units::KM_TO_AU;
    moon_distances[13] = 190930 * units::KM_TO_AU;
    moon_distances[14] = 265982 * units::KM_TO_AU;
    moon_distances[15] = 436282 * units::KM_TO_AU;
    moon_distances[16] = 583449 * units::KM_TO_AU;
    for (int i = 12; i <= 16; i++) { moon_planets[i] = 6; }

    // Triton
    moon_distances[17] = 354759 * units::KM_TO_AU;
    moon_planets[17] = 7;

    for (int i = 0; i < 18; i++) {
        vec2 init_velocity = { 0, MOVEMENT_INTERVAL * gravity::init_velocity(planet_masses[moon_planets[i]], moon_distances[i]) };
        init_velocity += planet_init_velocities[moon_planets[i]];
        vec2 moon_pos = { moon_distances[i] + planet_distances[moon_planets[i]], 0 };
        OrbitNode::idx_t index = node.set_moon(moon_planets[i], { moon_pos + pos, init_velocity });
        move_ID moon_move_id = _component_info_map.insert(id++, node_index, index);
        _tree.attach(moon_move_id);
    }
}
