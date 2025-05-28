#ifndef __CONSTANTS_H
#define __CONSTANTS_H

#include "units.h"

namespace constants {

    // Gravitational constant in (m^3)/(kg * s^2)
    constexpr inline double G_SURFACE = 6.6743e-11;
    // Gravitational constant in (AU^3)/(earth masses * minute^2)
    constexpr inline double G_SPACE = (3600 * G_SURFACE * units::M_TO_AU
                                       * units::M_TO_AU * units::M_TO_AU
                                       / units::KG_TO_EARTH_MASS);

}

#endif
