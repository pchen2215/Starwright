#include "move_context.h"

void ctx::MoveStorage::initialize(arcl::rectd area) {
    // Initialize tree
    _tree.initialize(*this, area);

    // Initialize kmove data storage
    _kmove_data.reserve(KMOVE_MAX);
    _kmove_chunks.push_back(0);
}

uint32 ctx::MoveStorage::create_data(arcl::vec2d pos, arcl::vec2d vel) {
    uint32 id = KMOVE_MAX;
    id += _move_data.emplace(pos, vel).idx();
    _tree.attach(id);
    return id;
}

sd::move& ctx::MoveStorage::get_data(uint32 id) {
    return id < KMOVE_MAX ? _kmove_data[id].move : _move_data[id - KMOVE_MAX];
}

const sd::move& ctx::MoveStorage::get_data(uint32 id) const {
    return id < KMOVE_MAX ? _kmove_data[id].move : _move_data[id - KMOVE_MAX];
}

void ctx::MoveStorage::destroy_component(uint32 id) {
    assert(id >= KMOVE_MAX);
    _tree.detach(id);
    _move_data.erase(id - KMOVE_MAX);
}

const std::vector<uint32>& ctx::MoveStorage::query(arcl::rectd bbox) const {
    return _tree.query(bbox);
}

#include "common/math/physics.h"
#include "statedata/kepler_orbit.h"
void ctx::MoveStorage::test_generate_node(arcl::vec2d pos) {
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
    std::array<arcl::vec2d, 8> planet_init_positions = {
        pos + sd::KEPLER_ORBIT_MERCURY.periapsis(),
        pos + sd::KEPLER_ORBIT_VENUS.periapsis(),
        pos + sd::KEPLER_ORBIT_EARTH.periapsis(),
        pos + sd::KEPLER_ORBIT_MARS.periapsis(),
        pos + sd::KEPLER_ORBIT_JUPITER.periapsis(),
        pos + sd::KEPLER_ORBIT_SATURN.periapsis(),
        pos + sd::KEPLER_ORBIT_URANUS.periapsis(),
        pos + sd::KEPLER_ORBIT_NEPTUNE.periapsis()
    };
    std::array<arcl::vec2d, 8> planet_init_velocities = {
        sd::KEPLER_ORBIT_MERCURY.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL,
        sd::KEPLER_ORBIT_VENUS.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL,
        sd::KEPLER_ORBIT_EARTH.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL,
        sd::KEPLER_ORBIT_MARS.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL,
        sd::KEPLER_ORBIT_JUPITER.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL,
        sd::KEPLER_ORBIT_SATURN.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL,
        sd::KEPLER_ORBIT_URANUS.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL,
        sd::KEPLER_ORBIT_NEPTUNE.fit_init_velocity(STAR_MASS) * MOVE_INTERVAL
    };

    // Preset data for moons
    constexpr std::array<uint8, 18> MOON_PLANETS = { 2, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 7 };
    std::array<arcl::vec2d, 18> moon_init_velocities = {
        sd::PRESET_KEPLER_ORBITS[3].fit_init_velocity(PLANET_MASSES[EARTH]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[6].fit_init_velocity(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[7].fit_init_velocity(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[8].fit_init_velocity(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[9].fit_init_velocity(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[11].fit_init_velocity(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[12].fit_init_velocity(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[13].fit_init_velocity(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[14].fit_init_velocity(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[15].fit_init_velocity(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[16].fit_init_velocity(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[17].fit_init_velocity(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[19].fit_init_velocity(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[20].fit_init_velocity(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[21].fit_init_velocity(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[22].fit_init_velocity(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[23].fit_init_velocity(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        sd::PRESET_KEPLER_ORBITS[25].fit_init_velocity(PLANET_MASSES[NEPTUNE]) * MOVE_INTERVAL
    };
    std::array<arcl::vec2d, 18> moon_init_positions = {
        sd::PRESET_KEPLER_ORBITS[3].periapsis(),
        sd::PRESET_KEPLER_ORBITS[6].periapsis(),
        sd::PRESET_KEPLER_ORBITS[7].periapsis(),
        sd::PRESET_KEPLER_ORBITS[8].periapsis(),
        sd::PRESET_KEPLER_ORBITS[9].periapsis(),
        sd::PRESET_KEPLER_ORBITS[11].periapsis(),
        sd::PRESET_KEPLER_ORBITS[12].periapsis(),
        sd::PRESET_KEPLER_ORBITS[13].periapsis(),
        sd::PRESET_KEPLER_ORBITS[14].periapsis(),
        sd::PRESET_KEPLER_ORBITS[15].periapsis(),
        sd::PRESET_KEPLER_ORBITS[16].periapsis(),
        sd::PRESET_KEPLER_ORBITS[17].periapsis(),
        sd::PRESET_KEPLER_ORBITS[19].periapsis(),
        sd::PRESET_KEPLER_ORBITS[20].periapsis(),
        sd::PRESET_KEPLER_ORBITS[21].periapsis(),
        sd::PRESET_KEPLER_ORBITS[22].periapsis(),
        sd::PRESET_KEPLER_ORBITS[23].periapsis(),
        sd::PRESET_KEPLER_ORBITS[25].periapsis()
    };
    for (int i = 0; i < 18; i++) {
        moon_init_positions[i] += planet_init_positions[MOON_PLANETS[i]];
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
