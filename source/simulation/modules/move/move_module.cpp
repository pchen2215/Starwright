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

const move_state& MoveModule::get_state(move_ID id) const {
    const state_info& state = _state_info_map[id];
    switch (state.outer) {
        case FREE: return _free_data[state.inner];
        case NODE: return _nodes[state.inner].state();
        default: return _nodes[state.outer][state.inner];
    }
}

move_ID MoveModule::create_system(const vec2& pos) {
    move_ID id = _state_info_map.next();
    _nodes.emplace_back(pos);
    _state_info_map.insert(id, NODE, (idx_t)_nodes.size() - 1);
    _tree.attach(id);
    return id;
}

move_ID MoveModule::create_focus(move_ID system, const vec2& pos, float mass) {
    const state_info& node_info = _state_info_map[system];

    // Find orbit node
    assert(node_info.outer == NODE);
    OrbitNode& node = _nodes[node_info.inner];

    // Add to module and return
    move_ID id = _state_info_map.next();
    _state_info_map.insert(id, node_info.inner, node.add_focus(pos, mass));
    _tree.attach(id);
    return id;
}

move_ID MoveModule::create_planet(move_ID star, const vec2& pos, const vec2& vel, float mass) {
    const state_info& primary = _state_info_map[star];

    // Find orbit node
    OrbitNode& node = _nodes[primary.outer];

    // Add to module and return
    move_ID id = _state_info_map.next();
    _state_info_map.insert(id, primary.outer, node.add_planet(primary.inner, pos, vel, mass));
    _tree.attach(id);
    return id;
}

move_ID MoveModule::create_moon(move_ID planet, const vec2& pos, const vec2& vel, float mass) {
    const state_info& primary = _state_info_map[planet];

    // Find orbit node
    OrbitNode& node = _nodes[primary.outer];

    // Add to module and return
    move_ID id = _state_info_map.next();
    _state_info_map.insert(id, primary.outer, node.add_moon(primary.inner, pos, vel, mass));
    _tree.attach(id);
    return id;
}

std::vector<move_ID> MoveModule::query(const BoundingBox& bbox) const { return _tree.query(bbox); }

move_ID MoveModule::create_state(const vec2& position, const vec2& velocity) {
    // TODO: come back and make this make sense (instead of adding as free by default make it check if it should be in a node)
    move_ID id = _state_info_map.next();
    _state_info_map.insert(id, FREE, _free_data.insert(position, velocity));
    _tree.attach(id);
    return id;
}

void MoveModule::destroy_component(move_ID id) {
    _tree.detach(id);
    _free_data.erase(id);
    _state_info_map.erase(id);
}

#include "utils/gravity.h"
void MoveModule::test_generate_node(const vec2& pos) {
    constexpr uint8 MERCURY = 0;
    constexpr uint8 VENUS = 1;
    constexpr uint8 EARTH = 2;
    constexpr uint8 MARS = 3;
    constexpr uint8 JUPITER = 4;
    constexpr uint8 SATURN = 5;
    constexpr uint8 URANUS = 6;
    constexpr uint8 NEPTUNE = 7;

    // Preset data for star
    constexpr double STAR_MASS = 332946.0;

    // Preset data for planets
    constexpr std::array<double, 8> PLANET_DISTANCES = { 0.39, 0.72, 1.0, 1.52, 5.2, 9.54, 19.2, 30.06 };
    constexpr std::array<double, 8> PLANET_MASSES = { 0.0553, 0.815, 1.0, 0.107, 317.8, 95.2, 14.5, 17.1 };
    std::array<vec2, 8> planet_init_velocities;
    std::array<vec2, 8> planet_init_positions;
    for (int i = 0; i < 8; i++) {
        planet_init_positions[i] = pos;
        planet_init_positions[i].x += PLANET_DISTANCES[i];
        planet_init_velocities[i].y = MOVEMENT_INTERVAL * gravity::init_velocity(STAR_MASS, PLANET_DISTANCES[i]);
    }

    // Preset data for moons
    constexpr std::array<uint8, 18> MOON_PLANETS = { 2, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 7 };
    std::array<double, 18> moon_distances;
    moon_distances[0] = 384000 * units::KM_TO_AU;
    moon_distances[1] = 421800 * units::KM_TO_AU;
    moon_distances[2] = 671100 * units::KM_TO_AU;
    moon_distances[3] = 1070400 * units::KM_TO_AU;
    moon_distances[4] = 1882700 * units::KM_TO_AU;
    moon_distances[5] = 186000 * units::KM_TO_AU;
    moon_distances[6] = 238400 * units::KM_TO_AU;
    moon_distances[7] = 295000 * units::KM_TO_AU;
    moon_distances[8] = 377700 * units::KM_TO_AU;
    moon_distances[9] = 527200 * units::KM_TO_AU;
    moon_distances[10] = 1221900 * units::KM_TO_AU;
    moon_distances[11] = 3561700 * units::KM_TO_AU;
    moon_distances[12] = 129858 * units::KM_TO_AU;
    moon_distances[13] = 190930 * units::KM_TO_AU;
    moon_distances[14] = 265982 * units::KM_TO_AU;
    moon_distances[15] = 436282 * units::KM_TO_AU;
    moon_distances[16] = 583449 * units::KM_TO_AU;
    moon_distances[17] = 354759 * units::KM_TO_AU;
    std::array<vec2, 18> moon_init_velocities;
    std::array<vec2, 18> moon_init_positions;
    static int i = 0;
    for (int i = 0; i < 18; i++) {
        moon_init_positions[i] = planet_init_positions[MOON_PLANETS[i]];
        moon_init_positions[i].x += moon_distances[i];
        moon_init_velocities[i].y = MOVEMENT_INTERVAL * gravity::init_velocity(PLANET_MASSES[MOON_PLANETS[i]], moon_distances[i]);
        moon_init_velocities[i] += planet_init_velocities[MOON_PLANETS[i]];
    }

    move_ID system = create_system(pos);
    move_ID star = create_focus(system, pos, STAR_MASS);
    std::array<move_ID, 8> planet_move_ids;
    for (int i = 0; i < 8; i++) { planet_move_ids[i] = create_planet(star, planet_init_positions[i], planet_init_velocities[i], PLANET_MASSES[i]); }
    for (int i = 0; i < 18; i++) {
        int planet = MOON_PLANETS[i];
        create_moon(planet_move_ids[planet], moon_init_positions[i], moon_init_velocities[i], 0);
    }
}
