#ifndef __GENERATE_GALAXY_H
#define __GENERATE_GALAXY_H

namespace gen {

    struct galaxy_settings {
        f64 radius = units::dist::ly_to_au(5000);
        f64 max_offset = units::dist::ly_to_au(100);
        f64 neighbor_distance = units::dist::ly_to_au(25);
        f64 neighbor_chance = 0.75;
        f64 isolation_distance = units::dist::ly_to_au(75);
        f64 exclusion_distance = units::dist::ly_to_au(2);
        int extra_stars = 5000;
    };

    /// <summary>
    /// Generates star system positions for a galaxy using density wave theory.
    /// </summary>
    /// <param name="settings">The galaxy generation settings to use.</param>
    /// <param name="predefined">Positions to ensure star placement at.</param>
    /// <returns>The positions of all star systems in the galaxy.</returns>
    std::vector<mat::vec2d> generate_stars_pos(const galaxy_settings& settings, const std::vector<mat::vec2d>& predef);

}

#endif
