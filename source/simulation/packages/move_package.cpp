#include "move_package.h"
#include "common/constants/simulation_constants.h"
#include "common/math/physics.h"
#include "data/rdat/orbit.h"

// =======================================================================================

void sim::move_package::test_generate_node(exl::vec2d pos) {
    // Register chunk for star system
    _kmove_chunks.emplace_back(_kmove_data.size());

    constexpr u8 MERCURY = 0;
    constexpr u8 VENUS = 1;
    constexpr u8 EARTH = 2;
    constexpr u8 MARS = 3;
    constexpr u8 JUPITER = 4;
    constexpr u8 SATURN = 5;
    constexpr u8 URANUS = 6;
    constexpr u8 NEPTUNE = 7;

    // Preset data for star
    constexpr f64 STAR_MASS = 332946.0;

    // Preset data for planets
    std::array<f64, 8> PLANET_DISTANCES = {
        rdat::KEPLER_ORBIT_MERCURY.rp,
        rdat::KEPLER_ORBIT_VENUS.rp,
        rdat::KEPLER_ORBIT_EARTH.rp,
        rdat::KEPLER_ORBIT_MARS.rp,
        rdat::KEPLER_ORBIT_JUPITER.rp,
        rdat::KEPLER_ORBIT_SATURN.rp,
        rdat::KEPLER_ORBIT_URANUS.rp,
        rdat::KEPLER_ORBIT_NEPTUNE.rp
    };
    constexpr std::array<f64, 8> PLANET_MASSES = { 0.0553, 0.815, 1.0, 0.107, 317.8, 95.2, 14.5, 17.1 };
    std::array<exl::vec2d, 8> planet_init_positions = {
        pos + rdat::KEPLER_ORBIT_MERCURY.periapsis(),
        pos + rdat::KEPLER_ORBIT_VENUS.periapsis(),
        pos + rdat::KEPLER_ORBIT_EARTH.periapsis(),
        pos + rdat::KEPLER_ORBIT_MARS.periapsis(),
        pos + rdat::KEPLER_ORBIT_JUPITER.periapsis(),
        pos + rdat::KEPLER_ORBIT_SATURN.periapsis(),
        pos + rdat::KEPLER_ORBIT_URANUS.periapsis(),
        pos + rdat::KEPLER_ORBIT_NEPTUNE.periapsis()
    };
    std::array<exl::vec2d, 8> planet_init_velocities = {
        rdat::KEPLER_ORBIT_MERCURY.vel_p(STAR_MASS) * MOVE_INTERVAL,
        rdat::KEPLER_ORBIT_VENUS.vel_p(STAR_MASS) * MOVE_INTERVAL,
        rdat::KEPLER_ORBIT_EARTH.vel_p(STAR_MASS) * MOVE_INTERVAL,
        rdat::KEPLER_ORBIT_MARS.vel_p(STAR_MASS) * MOVE_INTERVAL,
        rdat::KEPLER_ORBIT_JUPITER.vel_p(STAR_MASS) * MOVE_INTERVAL,
        rdat::KEPLER_ORBIT_SATURN.vel_p(STAR_MASS) * MOVE_INTERVAL,
        rdat::KEPLER_ORBIT_URANUS.vel_p(STAR_MASS) * MOVE_INTERVAL,
        rdat::KEPLER_ORBIT_NEPTUNE.vel_p(STAR_MASS) * MOVE_INTERVAL
    };

    // Preset data for moons
    constexpr std::array<u8, 18> MOON_PLANETS = { 2, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 7 };
    std::array<exl::vec2d, 18> moon_init_velocities = {
        rdat::PRESET_KEPLER_ORBITS[3].vel_p(PLANET_MASSES[EARTH]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[6].vel_p(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[7].vel_p(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[8].vel_p(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[9].vel_p(PLANET_MASSES[JUPITER]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[11].vel_p(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[12].vel_p(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[13].vel_p(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[14].vel_p(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[15].vel_p(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[16].vel_p(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[17].vel_p(PLANET_MASSES[SATURN]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[19].vel_p(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[20].vel_p(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[21].vel_p(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[22].vel_p(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[23].vel_p(PLANET_MASSES[URANUS]) * MOVE_INTERVAL,
        rdat::PRESET_KEPLER_ORBITS[25].vel_p(PLANET_MASSES[NEPTUNE]) * MOVE_INTERVAL
    };
    std::array<exl::vec2d, 18> moon_init_positions = {
        rdat::PRESET_KEPLER_ORBITS[3].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[6].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[7].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[8].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[9].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[11].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[12].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[13].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[14].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[15].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[16].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[17].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[19].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[20].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[21].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[22].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[23].periapsis(),
        rdat::PRESET_KEPLER_ORBITS[25].periapsis()
    };
    for (int i = 0; i < 18; i++) {
        moon_init_positions[i] += planet_init_positions[MOON_PLANETS[i]];
        moon_init_velocities[i] += planet_init_velocities[MOON_PLANETS[i]];
    }

    // Add star
    sdat::kmove& sun = _kmove_data.emplace_back();
    sun.mass = STAR_MASS;
    sun.move = { pos };
    sun.num_satellites = 8;

    // Add mercury
    sdat::kmove& mercury = _kmove_data.emplace_back();
    mercury.mass = PLANET_MASSES[MERCURY];
    mercury.move = { planet_init_positions[MERCURY], planet_init_velocities[MERCURY] };

    // Add venus
    sdat::kmove& venus = _kmove_data.emplace_back();
    venus.mass = PLANET_MASSES[VENUS];
    venus.move = { planet_init_positions[VENUS], planet_init_velocities[VENUS] };

    // Add earth
    sdat::kmove& earth = _kmove_data.emplace_back();
    earth.mass = PLANET_MASSES[EARTH];
    earth.move = { planet_init_positions[EARTH], planet_init_velocities[EARTH] };
    earth.num_satellites = 1;

    // Add moons
    for (int i = 0; i < 18; i++) {
        if (i == 1) {
            // add mars
            sdat::kmove& mars = _kmove_data.emplace_back();
            mars.mass = PLANET_MASSES[MARS];
            mars.move = { planet_init_positions[MARS], planet_init_velocities[MARS] };

            // add jupiter
            sdat::kmove& jupiter = _kmove_data.emplace_back();
            jupiter.mass = PLANET_MASSES[JUPITER];
            jupiter.move = { planet_init_positions[JUPITER], planet_init_velocities[JUPITER] };
            jupiter.num_satellites = 4;
        }
        if (i == 5) {
            // add saturn
            sdat::kmove& saturn = _kmove_data.emplace_back();
            saturn.mass = PLANET_MASSES[SATURN];
            saturn.move = { planet_init_positions[SATURN], planet_init_velocities[SATURN] };
            saturn.num_satellites = 7;
        }
        if (i == 12) {
            // add uranus
            sdat::kmove& uranus = _kmove_data.emplace_back();
            uranus.mass = PLANET_MASSES[URANUS];
            uranus.move = { planet_init_positions[URANUS], planet_init_velocities[URANUS] };
            uranus.num_satellites = 5;
        }
        if (i == 17) {
            // add neptune
            sdat::kmove& neptune = _kmove_data.emplace_back();
            neptune.mass = PLANET_MASSES[NEPTUNE];
            neptune.move = { planet_init_positions[NEPTUNE], planet_init_velocities[NEPTUNE] };
            neptune.num_satellites = 1;
        }
        sdat::kmove& moon = _kmove_data.emplace_back();
        moon = { moon_init_positions[i], moon_init_velocities[i] };
    }
}

// =======================================================================================
