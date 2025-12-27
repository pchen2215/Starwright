#include "move_context.h"

void ctx::MoveStorage::initialize(rect area) {
    // Initialize tree
    _tree.initialize(*this, area);

    // Initialize kmove data storage
    _kmove_data.reserve(KMOVE_MAX);
    _kmove_chunks.push_back(0);
}

id_t ctx::MoveStorage::create_data(vec2 pos, vec2 vel) {
    id_t id = KMOVE_MAX;
    id += _move_data.emplace(pos, vel).idx();
    _tree.attach(id);
    return id;
}

sd::move& ctx::MoveStorage::get_data(id_t id) {
    return id < KMOVE_MAX ? _kmove_data[id].move : _move_data[id - KMOVE_MAX];
}

const sd::move& ctx::MoveStorage::get_data(id_t id) const {
    return id < KMOVE_MAX ? _kmove_data[id].move : _move_data[id - KMOVE_MAX];
}

void ctx::MoveStorage::destroy_component(id_t id) {
    assert(id >= KMOVE_MAX);
    _tree.detach(id);
    _move_data.erase(id - KMOVE_MAX);
}

void ctx::MoveStorage::query(rect bbox, std::vector<id_t>& vec) const {
    _tree.query(bbox, vec);
}

#include "common/math/physics.h"
#include "statedata/kepler_orbit.h"
void ctx::MoveStorage::test_generate_node(vec2 pos) {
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
    std::array<double, 8> PLANET_DISTANCES = {
        sd::KEPLER_ORBIT_MERCURY.r_periapsis,
        sd::KEPLER_ORBIT_VENUS.r_periapsis,
        sd::KEPLER_ORBIT_EARTH.r_periapsis,
        sd::KEPLER_ORBIT_MARS.r_periapsis,
        sd::KEPLER_ORBIT_JUPITER.r_periapsis,
        sd::KEPLER_ORBIT_SATURN.r_periapsis,
        sd::KEPLER_ORBIT_URANUS.r_periapsis,
        sd::KEPLER_ORBIT_NEPTUNE.r_periapsis
    };
    constexpr std::array<double, 8> PLANET_MASSES = { 0.0553, 0.815, 1.0, 0.107, 317.8, 95.2, 14.5, 17.1 };
    std::array<vec2, 8> planet_init_positions = {
        pos + sd::KEPLER_ORBIT_MERCURY.periapsis(),
        pos + sd::KEPLER_ORBIT_VENUS.periapsis(),
        pos + sd::KEPLER_ORBIT_EARTH.periapsis(),
        pos + sd::KEPLER_ORBIT_MARS.periapsis(),
        pos + sd::KEPLER_ORBIT_JUPITER.periapsis(),
        pos + sd::KEPLER_ORBIT_SATURN.periapsis(),
        pos + sd::KEPLER_ORBIT_URANUS.periapsis(),
        pos + sd::KEPLER_ORBIT_NEPTUNE.periapsis()
    };
    std::array<vec2, 8> planet_init_velocities = {
        sd::KEPLER_ORBIT_MERCURY.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL,
        sd::KEPLER_ORBIT_VENUS.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL,
        sd::KEPLER_ORBIT_EARTH.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL,
        sd::KEPLER_ORBIT_MARS.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL,
        sd::KEPLER_ORBIT_JUPITER.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL,
        sd::KEPLER_ORBIT_SATURN.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL,
        sd::KEPLER_ORBIT_URANUS.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL,
        sd::KEPLER_ORBIT_NEPTUNE.fit_init_velocity(STAR_MASS) * MOVEMENT_INTERVAL
    };

    // Preset data for moons
    constexpr std::array<uint8, 18> MOON_PLANETS = { 2, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 7 };
    std::array<double, 18> moon_distances = { };
    moon_distances[0] = units::km_to_au(384000.0);
    moon_distances[1] = units::km_to_au(421800.0);
    moon_distances[2] = units::km_to_au(671100.0);
    moon_distances[3] = units::km_to_au(1070400.0);
    moon_distances[4] = units::km_to_au(1882700.0);
    moon_distances[5] = units::km_to_au(186000.0);
    moon_distances[6] = units::km_to_au(238400.0);
    moon_distances[7] = units::km_to_au(295000.0);
    moon_distances[8] = units::km_to_au(377700.0);
    moon_distances[9] = units::km_to_au(527200.0);
    moon_distances[10] = units::km_to_au(1221900.0);
    moon_distances[11] = units::km_to_au(3561700.0);
    moon_distances[12] = units::km_to_au(129858.0);
    moon_distances[13] = units::km_to_au(190930.0);
    moon_distances[14] = units::km_to_au(265982.0);
    moon_distances[15] = units::km_to_au(436282.0);
    moon_distances[16] = units::km_to_au(583449.0);
    moon_distances[17] = units::km_to_au(354759.0);
    std::array<vec2, 18> moon_init_velocities;
    std::array<vec2, 18> moon_init_positions;
    static int i = 0;
    for (int i = 0; i < 18; i++) {
        moon_init_positions[i] = planet_init_positions[MOON_PLANETS[i]];
        moon_init_positions[i].x += moon_distances[i];
        moon_init_velocities[i].y = MOVEMENT_INTERVAL * phys::fit_init_velocity(PLANET_MASSES[MOON_PLANETS[i]], moon_distances[i]);
        moon_init_velocities[i] += planet_init_velocities[MOON_PLANETS[i]];
    }

    // Add star
    kmove& sun = _kmove_data.emplace_back();
    sun.mass = STAR_MASS;
    sun.move = { pos };
    sun.num_satellites = 8;

    // Add mercury
    kmove& mercury = _kmove_data.emplace_back();
    mercury.mass = PLANET_MASSES[MERCURY];
    mercury.move = { planet_init_positions[MERCURY], planet_init_velocities[MERCURY] };

    // Add venus
    kmove& venus = _kmove_data.emplace_back();
    venus.mass = PLANET_MASSES[VENUS];
    venus.move = { planet_init_positions[VENUS], planet_init_velocities[VENUS] };

    // Add earth
    kmove& earth = _kmove_data.emplace_back();
    earth.mass = PLANET_MASSES[EARTH];
    earth.move = { planet_init_positions[EARTH], planet_init_velocities[EARTH] };
    earth.num_satellites = 1;

    // Add moons
    for (int i = 0; i < 18; i++) {
        if (i == 1) {
            // add mars
            kmove& mars = _kmove_data.emplace_back();
            mars.mass = PLANET_MASSES[MARS];
            mars.move = { planet_init_positions[MARS], planet_init_velocities[MARS] };

            // add jupiter
            kmove& jupiter = _kmove_data.emplace_back();
            jupiter.mass = PLANET_MASSES[JUPITER];
            jupiter.move = { planet_init_positions[JUPITER], planet_init_velocities[JUPITER] };
            jupiter.num_satellites = 4;
        }
        if (i == 5) {
            // add saturn
            kmove& saturn = _kmove_data.emplace_back();
            saturn.mass = PLANET_MASSES[SATURN];
            saturn.move = { planet_init_positions[SATURN], planet_init_velocities[SATURN] };
            saturn.num_satellites = 7;
        }
        if (i == 12) {
            // add uranus
            kmove& uranus = _kmove_data.emplace_back();
            uranus.mass = PLANET_MASSES[URANUS];
            uranus.move = { planet_init_positions[URANUS], planet_init_velocities[URANUS] };
            uranus.num_satellites = 5;
        }
        if (i == 17) {
            // add neptune
            kmove& neptune = _kmove_data.emplace_back();
            neptune.mass = PLANET_MASSES[NEPTUNE];
            neptune.move = { planet_init_positions[NEPTUNE], planet_init_velocities[NEPTUNE] };
            neptune.num_satellites = 1;
        }

        kmove& moon = _kmove_data.emplace_back();
        moon = { moon_init_positions[i], moon_init_velocities[i] };
    }

    // Register chunk for star system
    _kmove_chunks.emplace_back(_kmove_data.size());
}
