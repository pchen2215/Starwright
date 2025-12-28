#ifndef __GENERATE_GALAXY_H
#define __GENERATE_GALAXY_H

// Higher-level headers
#include "common/math/ellipse.h"
#include "common/math/vec2.h"

namespace generation {

    /// <summary>
    /// Generates a galaxy using density wave theory.
    /// </summary>
    /// <param name="radius">The approximate radius of the galaxy in AU.</param>
    /// <param name="predefined">Positions to ensure star system placement at.</param>
    /// <returns>A vector containing the position of every star system in the galaxy.</returns>
    std::vector<vec2> create_galaxy(double radius, const std::vector<vec2>& predefined);

}

#endif
