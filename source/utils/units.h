#ifndef __UNITS_H
#define __UNITS_H

namespace units {

    ///
    /// Due to the scale of the simulation, different kinds of objects must be
    /// represented with different units of distance and mass.
    /// Generally, there are two systems. For celestial bodies and galaxy mapping,
    /// we use Astronomial Units (AU) for the basic unit of distance,
    /// and Earth Masses for the basic unit of mass.
    /// This can adequately represent galactic-scale distances as well as the range
    /// of masses of celestial bodies (small moons to massive stars) within double
    /// precision range.
    /// For the human scale, we use kilometers and kilograms. These are used, for example,
    /// to represent ships, planet surfaces, etc.
    /// MECHANICALLY, there should be very little conversion between these two unit systems.
    /// Most of the conversion should happen at the user-level (for rendering the map,
    /// displaying data to the user in different units, etc.)
    /// Care should always be taken to not violate double precision limits.
    ///

    // Distance
    constexpr double LY_TO_M = 9460730472580800;
    constexpr double LY_TO_KM = 9460730472580.8;
    constexpr double LY_TO_AU = 63241.0770843;

    constexpr double AU_TO_M = 149597870700;
    constexpr double AU_TO_KM = 149597870.7;
    constexpr double AU_TO_LY = 1.0 / LY_TO_AU;

    constexpr double KM_TO_M = 1000;
    constexpr double KM_TO_AU = 1.0 / AU_TO_KM;
    constexpr double KM_TO_LY = 1.0 / LY_TO_KM;

    constexpr double M_TO_KM = 1.0 / KM_TO_M;
    constexpr double M_TO_AU = 1.0 / AU_TO_M;
    constexpr double M_TO_LY = 1.0 / LY_TO_M;

    // Mass
    constexpr double SOLAR_MASS_TO_KG = 1.988416e30;
    constexpr double SOLAR_MASS_TO_EARTH_MASS = 332945.313285;
    constexpr double SOLAR_MASS_TO_JUPITER_MASS = 1047.52713097;

    constexpr double JUPITER_MASS_TO_KG = 1.8982e27;
    constexpr double JUPITER_MASS_TO_EARTH_MASS = 317.839322193;
    constexpr double JUPITER_MASS_TO_SOLAR_MASS = 1.0 / SOLAR_MASS_TO_JUPITER_MASS;

    constexpr double EARTH_MASS_TO_KG = 5.9722e24;
    constexpr double EARTH_MASS_TO_SOLAR_MASS = 1.0 / SOLAR_MASS_TO_EARTH_MASS;
    constexpr double EARTH_MASS_TO_JUPITER_MASS = 1.0 / JUPITER_MASS_TO_EARTH_MASS;

    constexpr double KG_TO_EARTH_MASS = 1.0 / EARTH_MASS_TO_KG;
    constexpr double KG_TO_JUPITER_MASS = 1.0 / JUPITER_MASS_TO_KG;
    constexpr double KG_TO_SOLAR_MASS = 1.0 / SOLAR_MASS_TO_KG;

    // Time
    constexpr int MINUTES_PER_HOUR = 60;
    constexpr int MINUTES_PER_YEAR = 525600;
    constexpr int MINUTES_PER_LEAP_YEAR = 527040;
    constexpr int HOURS_PER_DAY = 24;
    constexpr int MONTHS_PER_YEAR = 12;

}

#endif
