#include "move_system.h"
#include "common/async.h"

MoveSystem::MoveSystem(): _tree(*this) { }
void MoveSystem::initialize(const BoundingBox& area) { _tree.initialize(area); }

void MoveSystem::run() {
    constexpr int JOBS_PER_WORKER = 2;
    const size_t num_jobs = async::pool.num_workers() * JOBS_PER_WORKER;
    const size_t job_size = _nodes.size() / num_jobs;

    // Queue async jobs
    for (int i = 0; i < num_jobs - JOBS_PER_WORKER; i++) {
        size_t begin = job_size * i;
        size_t end = begin + job_size;
        auto job = [j = begin, k = end, &nodes = _nodes]() mutable {
            for (; j < k; j++) { nodes[j].process(); }
        };
        async::pool.queue_job(job);
    }

    // Process some jobs on current thread
    for (size_t i = job_size * (num_jobs - JOBS_PER_WORKER); i < _nodes.size(); i++) {
        _nodes[i].process();
    }

    // Wait for asynchronous processing to finish
    async::pool.wait();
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
    for (ID& id: result) { id = _id_map[id].game_id; }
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
    static gameID id = 0;

    // Add node
    index_t node_index = _nodes.size();
    moveID node_move_id = _id_map.insert({ id++, NODE, node_index });
    _nodes.emplace_back();
    OrbitNode& node = _nodes[node_index];
    node.allocate(8, 18);
    node.set_id(node_move_id);
    node.set_component({ pos });
    _tree.attach(node_move_id);

    // Add star
    constexpr double STAR_MASS = 332946.0;
    node.set_focus(pos, STAR_MASS);
    moveID star_move_id = add(id++, { pos });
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
        OrbitNode::index_t index = node.set_planet(0, { planet_pos + pos, planet_init_velocities[i] }, planet_masses[i]);
        planet_move_ids[i] = _id_map.insert({ id++, node_index, index });
        _tree.attach(planet_move_ids[i]);
    }

    // Add moons
    std::array<double, 18> moon_distances;
    std::array<index_t, 18> moon_planets;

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
        OrbitNode::index_t index = node.set_moon(moon_planets[i], { moon_pos + pos, init_velocity });
        moveID moon_move_id = _id_map.insert({ id++, node_index, index });
        _tree.attach(moon_move_id);
    }
}
