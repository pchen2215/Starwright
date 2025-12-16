#ifndef __UNITS_H
#define __UNITS_H

namespace units {

    /// <summary>
    /// Converts an angle from radians to degrees.
    /// </summary>
    /// <param name="r">The angle in radians.</param>
    /// <returns>The angle in degrees.</returns>
    constexpr double rtod(double r) { return r * 180 / std::numbers::pi; }

    /// <summary>
    /// Converts an angle from degrees to radians.
    /// </summary>
    /// <param name="d">The angle in degrees.</param>
    /// <returns>The angle in radians.</returns>
    constexpr double dtor(double d) { return d * std::numbers::pi / 180; }

    // Conversion constants
    constexpr double M_IN_LY = 9460730472580800.0;
    constexpr double M_IN_AU = 149597870700.0;
    constexpr double M_IN_KM = 1000.0;

    constexpr double KM_IN_LY = M_IN_LY / M_IN_KM;
    constexpr double KM_IN_AU = M_IN_AU / M_IN_KM;

    constexpr double AU_IN_LY = M_IN_LY / M_IN_AU;

    /// <summary>
    /// Converts a distance in light years to meters.
    /// </summary>
    /// <param name="ly">The distance in light years.</param>
    /// <returns>The distance in meters.</returns>
    template <typename T>
    constexpr T ly_to_m(T ly) { return ly * M_IN_LY; }

    /// <summary>
    /// Converts a distance in light years to kilometers.
    /// </summary>
    /// <param name="ly">The distance in light years.</param>
    /// <returns>The distance in kilometers.</returns>
    template <typename T>
    constexpr T ly_to_km(T ly) { return ly * KM_IN_LY; }

    /// <summary>
    /// Converts a distance in light years to astronomical units.
    /// </summary>
    /// <param name="ly">The distance in light years.</param>
    /// <returns>The distance in astronomical units.</returns>
    template <typename T>
    constexpr T ly_to_au(T ly) { return ly * AU_IN_LY; }

    /// <summary>
    /// Converts a distance in astronomical units to meters.
    /// </summary>
    /// <param name="au">The distance in astronomical units.</param>
    /// <returns>The distance in meters.</returns>
    template <typename T>
    constexpr T au_to_m(T au) { return au * M_IN_AU; }

    /// <summary>
    /// Converts a distance in astronomical units to kilometers.
    /// </summary>
    /// <param name="au">The distance in astronomical units.</param>
    /// <returns>The distance in kilometers.</returns>
    template <typename T>
    constexpr T au_to_km(T au) { return au * KM_IN_AU; }

    /// <summary>
    /// Converts a distance in astronomical units to light years.
    /// </summary>
    /// <param name="au">The distance in astronomical units.</param>
    /// <returns>The distance in light years.</returns>
    template <typename T>
    constexpr T au_to_ly(T au) { return au / AU_IN_LY; }

    /// <summary>
    /// Converts a distance in kilometers to meters.
    /// </summary>
    /// <param name="km">The distance in kilometers.</param>
    /// <returns>The distance in meters.</returns>
    template <typename T>
    constexpr T km_to_m(T km) { return km * M_IN_KM; }

    /// <summary>
    /// Converts a distance in kilometers to astronomical units.
    /// </summary>
    /// <param name="km">The distance in kilometers.</param>
    /// <returns>The distance in astronomical units.</returns>
    template <typename T>
    constexpr T km_to_au(T km) { return km / KM_IN_AU; }

    /// <summary>
    /// Converts a distance in kilometers to light years.
    /// </summary>
    /// <param name="km">The distance in kilometers.</param>
    /// <returns>The distance in light years.</returns>
    template <typename T>
    constexpr T km_to_ly(T km) { return km / KM_IN_LY; }

    /// <summary>
    /// Converts a distance in meters to kilometers.
    /// </summary>
    /// <param name="m">The distance in meters.</param>
    /// <returns>The distance in kilometers.</returns>
    template <typename T>
    constexpr T m_to_km(T m) { return m / M_IN_KM; }

    /// <summary>
    /// Converts a distance in meters to astronomical units.
    /// </summary>
    /// <param name="m">The distance in meters.</param>
    /// <returns>The distance in astronomical units.</returns>
    template <typename T>
    constexpr T m_to_au(T m) { return m / M_IN_AU; }

    /// <summary>
    /// Converts a distance in meters to light years.
    /// </summary>
    /// <param name="m">The distance in meters.</param>
    /// <returns>The distance in light years.</returns>
    template <typename T>
    constexpr T m_to_ly(T m) { return m / M_IN_LY; }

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
