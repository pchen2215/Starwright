#include "move_module.h"
#include "common/async/async.h"

MoveModule::MoveModule(): _tree(*this) { }
void MoveModule::initialize(const AABB& area) {
    // Initialize tree
    _tree.initialize(area);

    // Initialize set-orbit data storage
    _orbit_components.reserve(ORBIT_MAX);
    _orbit_context.reserve(ORBIT_MAX);
    _orbit_chunks.emplace_back(0);
}

void MoveModule::run() {
    // Run orbit procedure
    proc::run_orbit_procedure(_orbit_components, _orbit_context, _orbit_chunks);
}

const move_component& MoveModule::get_component(move_ID id) const {
    return id < ORBIT_MAX ? _orbit_components[id] : _components[id - ORBIT_MAX];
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

    // Add star
    _orbit_components.emplace_back();
    _orbit_context.emplace_back();
    move_component& sun_move = _orbit_components.back();
    ctx::orbit_context& sun_orbit = _orbit_context.back();
    sun_orbit.mass = STAR_MASS;
    sun_move = { pos };
    sun_orbit.num_satellites = 8;

    // Add mercury
    _orbit_components.emplace_back();
    _orbit_context.emplace_back();
    move_component& mercury_move = _orbit_components.back();
    ctx::orbit_context& mercury_orbit = _orbit_context.back();
    mercury_orbit.mass = PLANET_MASSES[MERCURY];
    mercury_move = { planet_init_positions[MERCURY], planet_init_velocities[MERCURY] };

    // Add venus
    _orbit_components.emplace_back();
    _orbit_context.emplace_back();
    move_component& venus_move = _orbit_components.back();
    ctx::orbit_context& venus_orbit = _orbit_context.back();
    venus_orbit.mass = PLANET_MASSES[VENUS];
    venus_move = { planet_init_positions[VENUS], planet_init_velocities[VENUS] };

    // Add earth
    _orbit_components.emplace_back();
    _orbit_context.emplace_back();
    move_component& earth_move = _orbit_components.back();
    ctx::orbit_context& earth_orbit = _orbit_context.back();
    earth_orbit.mass = PLANET_MASSES[EARTH];
    earth_move = { planet_init_positions[EARTH], planet_init_velocities[EARTH] };
    earth_orbit.num_satellites = 1;

    // Add moons
    for (int i = 0; i < 18; i++) {
        if (i == 1) {
            // add mars
            _orbit_components.emplace_back();
            _orbit_context.emplace_back();
            move_component& mars_move = _orbit_components.back();
            ctx::orbit_context& mars_orbit = _orbit_context.back();
            mars_orbit.mass = PLANET_MASSES[MARS];
            mars_move = { planet_init_positions[MARS], planet_init_velocities[MARS] };

            // add jupiter
            _orbit_components.emplace_back();
            _orbit_context.emplace_back();
            move_component& jupiter_move = _orbit_components.back();
            ctx::orbit_context& jupiter_orbit = _orbit_context.back();
            jupiter_orbit.mass = PLANET_MASSES[JUPITER];
            jupiter_move = { planet_init_positions[JUPITER], planet_init_velocities[JUPITER] };
            jupiter_orbit.num_satellites = 4;
        }
        if (i == 5) {
            // add saturn
            _orbit_components.emplace_back();
            _orbit_context.emplace_back();
            move_component& saturn_move = _orbit_components.back();
            ctx::orbit_context& saturn_orbit = _orbit_context.back();
            saturn_orbit.mass = PLANET_MASSES[SATURN];
            saturn_move = { planet_init_positions[SATURN], planet_init_velocities[SATURN] };
            saturn_orbit.num_satellites = 7;
        }
        if (i == 12) {
            // add uranus
            _orbit_components.emplace_back();
            _orbit_context.emplace_back();
            move_component& uranus_move = _orbit_components.back();
            ctx::orbit_context& uranus_orbit = _orbit_context.back();
            uranus_orbit.mass = PLANET_MASSES[URANUS];
            uranus_move = { planet_init_positions[URANUS], planet_init_velocities[URANUS] };
            uranus_orbit.num_satellites = 5;
        }
        if (i == 17) {
            // add neptune
            _orbit_components.emplace_back();
            _orbit_context.emplace_back();
            move_component& neptune_move = _orbit_components.back();
            ctx::orbit_context& neptune_orbit = _orbit_context.back();
            neptune_orbit.mass = PLANET_MASSES[NEPTUNE];
            neptune_move = { planet_init_positions[NEPTUNE], planet_init_velocities[NEPTUNE] };
            neptune_orbit.num_satellites = 1;
        }

        _orbit_components.emplace_back();
        _orbit_context.emplace_back();
        move_component& moon = _orbit_components.back();
        moon = { moon_init_positions[i], moon_init_velocities[i] };
    }

    // Register chunk for star system
    _orbit_chunks.emplace_back(_orbit_context.size());
}
