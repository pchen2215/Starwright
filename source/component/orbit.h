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
    /// Holds orbital data for entities orbiting a fixed point.
    /// </summary>
    struct t1_orbit: public orbit {
        vec2 gravity; // Change in velocity due to gravity
    };

    /// <summary>
    /// Holds orbital data for entities orbiting a t1-orbit entity.
    /// </summary>
    struct t2_orbit: public orbit {
        vec2 gravity; // Change in velocity due to gravity
    };

    /// <summary>
    /// Holds orbital data for entities orbiting a t2-orbit entity.
    /// This should be the final orbital tier that includes
    /// celestial bodies.
    /// </summary>
    struct t3_orbit: public orbit {
        vec2 gravity; // Change in velocity due to gravity
    };

    /// <summary>
    /// Holds orbital data for entities orbiting a t3-orbit entity.
    /// Since ships and stations cannot be orbited, at this tier 
    /// there should only be ships and stations.
    /// </summary>
    struct t4_orbit: public orbit { };

}

#endif
