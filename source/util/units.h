#ifndef __UNITS_H
#define __UNITS_H

namespace units {

    // Conversion constants
    constexpr i64 M_IN_LY = 9460730472580800;
    constexpr i64 M_IN_AU = 149597870700;
    constexpr i64 M_IN_KM = 1000;

    constexpr f64 KM_IN_LY = (f64)M_IN_LY / M_IN_KM;
    constexpr f64 KM_IN_AU = (f64)M_IN_AU / M_IN_KM;

    constexpr f64 AU_IN_LY = M_IN_LY / M_IN_AU;

    inline constexpr f64 ly_to_m(f64 ly) { return ly * M_IN_LY; }

    inline constexpr f64 ly_to_km(f64 ly) { return ly * KM_IN_LY; }

    inline constexpr f64 ly_to_au(f64 ly) { return ly * AU_IN_LY; }

    inline constexpr f64 au_to_m(f64 au) { return au * M_IN_AU; }

    inline constexpr f64 au_to_km(f64 au) { return au * KM_IN_AU; }
    
    inline constexpr f64 au_to_ly(f64 au) { return au / AU_IN_LY; }

    inline constexpr f64 km_to_m(f64 km) { return km * M_IN_KM; }

    inline constexpr f64 km_to_au(f64 km) { return km / KM_IN_AU; }

    inline constexpr f64 km_to_ly(f64 km) { return km / KM_IN_LY; }

    inline constexpr f64 m_to_km(f64 m) { return m / M_IN_KM; }

    inline constexpr f64 m_to_au(f64 m) { return m / M_IN_AU; }

    inline constexpr f64 m_to_ly(f64 m) { return m / M_IN_LY; }

    // Mass
    constexpr f64 SOLAR_MASS_TO_KG = 1.988416e30;
    constexpr f64 SOLAR_MASS_TO_EARTH_MASS = 332945.313285;
    constexpr f64 SOLAR_MASS_TO_JUPITER_MASS = 1047.52713097;

    constexpr f64 JUPITER_MASS_TO_KG = 1.8982e27;
    constexpr f64 JUPITER_MASS_TO_EARTH_MASS = 317.839322193;
    constexpr f64 JUPITER_MASS_TO_SOLAR_MASS = 1.0 / SOLAR_MASS_TO_JUPITER_MASS;

    constexpr f64 EARTH_MASS_TO_KG = 5.9722e24;
    constexpr f64 EARTH_MASS_TO_SOLAR_MASS = 1.0 / SOLAR_MASS_TO_EARTH_MASS;
    constexpr f64 EARTH_MASS_TO_JUPITER_MASS = 1.0 / JUPITER_MASS_TO_EARTH_MASS;

    constexpr f64 KG_TO_EARTH_MASS = 1.0 / EARTH_MASS_TO_KG;
    constexpr f64 KG_TO_JUPITER_MASS = 1.0 / JUPITER_MASS_TO_KG;
    constexpr f64 KG_TO_SOLAR_MASS = 1.0 / SOLAR_MASS_TO_KG;

    // Time
    constexpr int MINUTES_PER_HOUR = 60;
    constexpr int MINUTES_PER_YEAR = 525600;
    constexpr int MINUTES_PER_LEAP_YEAR = 527040;
    constexpr int HOURS_PER_DAY = 24;
    constexpr int MONTHS_PER_YEAR = 12;

}

#endif
