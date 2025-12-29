#ifndef __GENERATE_GALAXY_H
#define __GENERATE_GALAXY_H

// Higher-level headers
#include "common/math/ellipse.h"
#include "common/math/vec2.h"
#include "common/random/random.h"

namespace gen {

    struct galaxy_settings {
        double radius = units::ly_to_au(5000);
        double max_offset = units::ly_to_au(100);
        double neighbor_distance = units::ly_to_au(10);
        double neighbor_chance = 0.75;
        double neighborhood_distance = units::ly_to_au(50);
        double exclusion_distance = units::ly_to_au(2);
        int extra_stars = 5000;
    };

    /// <summary>
    /// Generates star system positions for a galaxy using density wave theory.
    /// </summary>
    /// <param name="rng">The random number generation engine to use.</param>
    /// <param name="settings">The galaxy generation settings to use.</param>
    /// <param name="predefined">Positions to ensure star placement at.</param>
    /// <returns>The positions of all star systems in the galaxy.</returns>
    std::vector<vec2> generate_stars_pos(random::engine& rng,
                                         const galaxy_settings& settings,
                                         const std::vector<vec2>& predefined);

}

#endif
