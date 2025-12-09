#ifndef __STATEDATA_KEPLER_ORBIT_H
#define __STATEDATA_KEPLER_ORBIT_H

#include "common/math/vec2.h"

namespace sdata {

    struct kepler_orbit {
        vec2 periapsis;
        vec2 apoapsis;
        double semi_major = 0;
        double semi_minor = 0;
        uint32 period = 0; // in minutes
        float eccentricity = 0;
    };

}

#endif
