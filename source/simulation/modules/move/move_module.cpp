#include "move_module.h"
#include "common/async/async.h"

MoveModule::MoveModule(): _tree(*this) { }
void MoveModule::initialize(const AABB& area) { _tree.initialize(area); }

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

move_object MoveModule::get_object(move_ID id) const {
    const object_info& obj = _object_info_map[id];
    return { obj.type, obj.id };
}

const move_state& MoveModule::get_state(move_ID id) const {
    const object_info& obj = _object_info_map[id];
    switch (obj.outer) {
        case FREE: return _free_data[obj.inner];
        case NODE: return _nodes[obj.inner].state();
        default: return _nodes[obj.outer][obj.inner];
    }
}

move_ID MoveModule::create_system(ID id, const vec2& pos) {
    _nodes.emplace_back(pos);
    id = _object_info_map.insert(move_object_type::SYSTEM, id, NODE, (idx_t)_nodes.size() - 1);
    _tree.attach(id);
    return id;
}

move_ID MoveModule::create_star(ID id, move_ID system, const vec2& pos, float mass) {
    const object_info& system_info = _object_info_map[system];

    // Find orbit node
    assert(system_info.type == move_object_type::SYSTEM);
    assert(system_info.outer == NODE);
    OrbitNode& node = _nodes[system_info.inner];

    // Add to module and return
    OrbitNode::idx_t idx = node.add_star(pos, mass);
    id = _object_info_map.insert(move_object_type::STAR, id, system_info.inner, idx);
    _tree.attach(id);
    return id;
}

move_ID MoveModule::create_planet(ID id, move_ID system, const vec2& pos,
                                  const vec2& vel, float mass) {
    const object_info& system_info = _object_info_map[system];

    // Find orbit node
    assert(system_info.type == move_object_type::SYSTEM);
    assert(system_info.outer == NODE);
    OrbitNode& node = _nodes[system_info.inner];

    // Add to module and return
    OrbitNode::idx_t idx = node.add_planet(pos, vel, mass);
    id = _object_info_map.insert(move_object_type::PLANET, id, system_info.inner, idx);
    _tree.attach(id);
    return id;
}

move_ID MoveModule::create_moon(ID id, move_ID planet, const vec2& pos,
                                const vec2& vel, float mass) {
    const object_info& planet_info = _object_info_map[planet];

    // Find orbit node
    assert(planet_info.type == move_object_type::PLANET);
    OrbitNode& node = _nodes[planet_info.outer];

    // Add to module and return
    OrbitNode::idx_t idx = node.add_moon(planet_info.inner, pos, vel, mass);
    id = _object_info_map.insert(move_object_type::PLANET, id, planet_info.outer, idx);
    _tree.attach(id);
    return id;
}

void MoveModule::destroy_object(move_ID id) {
    _tree.detach(id);
    _free_data.erase(id);
    _object_info_map.erase(id);
}

std::vector<move_ID> MoveModule::query(const AABB& bbox) const { return _tree.query(bbox); }

#include "common/math/physics.h"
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
        planet_init_velocities[i].y = MOVEMENT_INTERVAL * physics::base_init_velocity(STAR_MASS, PLANET_DISTANCES[i]);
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
        moon_init_velocities[i].y = MOVEMENT_INTERVAL * physics::base_init_velocity(PLANET_MASSES[MOON_PLANETS[i]], moon_distances[i]);
        moon_init_velocities[i] += planet_init_velocities[MOON_PLANETS[i]];
    }

    move_ID system = create_system(id::null, pos);
    move_ID star = create_star(id::null, system, pos, STAR_MASS);
    std::array<move_ID, 8> planet_move_ids;
    for (int i = 0; i < 8; i++) { planet_move_ids[i] = create_planet(id::null, system, planet_init_positions[i], planet_init_velocities[i], PLANET_MASSES[i]); }
    for (int i = 0; i < 18; i++) {
        int planet = MOON_PLANETS[i];
        create_moon(id::null, planet_move_ids[planet], moon_init_positions[i], moon_init_velocities[i], 0);
    }
}
