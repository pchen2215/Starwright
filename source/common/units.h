#ifndef __UNITS_H
#define __UNITS_H

#include "common/types.h"

// ================================================================================================
// DISTANCE

namespace units::dist {

    namespace detail {

        inline constexpr i64 M_IN_LY = 9460730472580800;
        inline constexpr i64 M_IN_AU = 149597870700;
        inline constexpr i64 M_IN_KM = 1000;
        inline constexpr f64 KM_IN_LY = (f64)M_IN_LY / M_IN_KM;
        inline constexpr f64 KM_IN_AU = (f64)M_IN_AU / M_IN_KM;
        inline constexpr f64 AU_IN_LY = (f64)M_IN_LY / M_IN_AU;

    }

    inline constexpr f64 ly_to_m(f64 ly)    { return ly * detail::M_IN_LY; }
    inline constexpr f64 ly_to_km(f64 ly)   { return ly * detail::KM_IN_LY; }
    inline constexpr f64 ly_to_au(f64 ly)   { return ly * detail::AU_IN_LY; }

    inline constexpr f64 au_to_m(f64 au)    { return au * detail::M_IN_AU; }
    inline constexpr f64 au_to_km(f64 au)   { return au * detail::KM_IN_AU; }
    inline constexpr f64 au_to_ly(f64 au)   { return au / detail::AU_IN_LY; }

    inline constexpr f64 km_to_m(f64 km)    { return km * detail::M_IN_KM; }
    inline constexpr f64 km_to_au(f64 km)   { return km / detail::KM_IN_AU; }
    inline constexpr f64 km_to_ly(f64 km)   { return km / detail::KM_IN_LY; }

    inline constexpr f64 m_to_km(f64 m)     { return m / detail::M_IN_KM; }
    inline constexpr f64 m_to_au(f64 m)     { return m / detail::M_IN_AU; }
    inline constexpr f64 m_to_ly(f64 m)     { return m / detail::M_IN_LY; }

}

// ================================================================================================
// MASS

namespace units::mass {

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

}

// ================================================================================================
// TIME

namespace units::time {

    namespace detail {

        inline constexpr i64 MIN_IN_HR = 60;
        inline constexpr i64 HR_IN_D = 24;
        inline constexpr i64 D_IN_YR = 365;

        inline constexpr i64 MIN_IN_D = MIN_IN_HR * HR_IN_D;
        inline constexpr i64 MIN_IN_YR = MIN_IN_D * D_IN_YR;

        inline constexpr i64 HR_IN_YR = HR_IN_D * D_IN_YR;

    }

    inline constexpr f64 yr_to_min(f64 yr)      { return yr * detail::MIN_IN_YR; }
    inline constexpr f64 yr_to_hr(f64 yr)       { return yr * detail::HR_IN_YR; }
    inline constexpr f64 yr_to_d(f64 yr)        { return yr * detail::D_IN_YR; }

    inline constexpr f64 d_to_min(f64 d)        { return d * detail::MIN_IN_D; }
    inline constexpr f64 d_to_hr(f64 d)         { return d * detail::HR_IN_D; }
    inline constexpr f64 d_to_yr(f64 d)         { return d / detail::D_IN_YR; }

    inline constexpr f64 hr_to_min(f64 hr)      { return hr * detail::MIN_IN_HR; }
    inline constexpr f64 hr_to_d(f64 hr)        { return hr / detail::HR_IN_D; }
    inline constexpr f64 hr_to_yr(f64 hr)       { return hr / detail::HR_IN_YR; }

    inline constexpr f64 min_to_hr(f64 min)     { return min / detail::MIN_IN_HR; }
    inline constexpr f64 min_to_d(f64 min)      { return min / detail::MIN_IN_D; }
    inline constexpr f64 min_to_year(f64 min)   { return min / detail::MIN_IN_YR; }
}

#endif
