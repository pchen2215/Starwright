#ifndef __COMPONENT_ORBITAL_H
#define __COMPONENT_ORBITAL_H

#include <entt/entt.hpp>

namespace component {

    /// <summary>
    /// Holds data about the entity being orbited.
    /// </summary>
    struct orbit {
        entt::entity anchor;
        float anchor_mass;
    };

    /// <summary>
    /// Holds data for natural satellites.
    /// </summary>
    struct n_orbit: public orbit { };

    /// <summary>
    /// Holds data for artificial satellites.
    /// </summary>
    struct a_orbit: public orbit { };

    /// <summary>
    /// Holds orbital data for natural satellites of stars.
    /// </summary>
    struct n1_orbit: public n_orbit {
        vec2 gravity; // Change in velocity due to gravity
    };

    /// <summary>
    /// Holds orbital data for natural satellites of planets.
    /// </summary>
    struct n2_orbit: public n_orbit {
        vec2 gravity; // Change in velocity due to gravity
    };

    /// <summary>
    /// Holds orbital data for artificial satellites of stars.
    /// </summary>
    struct a1_orbit: public a_orbit { };

    /// <summary>
    /// Holds orbital data for artificial satellites of planets.
    /// </summary>
    struct a2_orbit: public a_orbit { };

    /// <summary>
    /// Holds orbital data for artificial satellites of moons.
    /// </summary>
    struct a3_orbit: public a_orbit { };

} // namespace component

#endif
