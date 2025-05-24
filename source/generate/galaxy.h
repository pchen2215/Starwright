#ifndef __GENERATE_GALAXY_H
#define __GENERATE_GALAXY_H

#include "utils/ellipse.h"
#include "utils/vec2.h"

namespace generate {

    enum GalaxySpin { CLOCKWISE, COUNTERCLOCKWISE };

    /// <summary>
    /// Generates a galaxy using density wave theory.
    /// </summary>
    /// <param name="radius">The approximate radius of the galaxy in AU.</param>
    /// <param name="density_waves">The density waves generate using.</param>
    /// <param name="predefined">Predefined system positions.</param>
    /// <returns>The positions of every star system in the galaxy.</returns>
    std::vector<vec2>
    make_galaxy(double radius, const std::vector<ellipse>& density_waves,
                const std::vector<vec2>& predefined = std::vector<vec2>());

    /// <summary>
    /// Generates density waves for star placement in a galaxy.
    /// </summary>
    /// <param name="spin">The direction of spin of the density waves.</param>
    /// <returns>The density waves in vector form.</returns>
    std::vector<ellipse> make_density_waves(GalaxySpin spin);

} // namespace generate

#endif
