#ifndef ORBIT_H
#define ORBIT_H

#include "trajectory.h"

#include "../../utils/vec2.h"
#include "../../utils/time.h"

class GalaxyObj;

/**
 * @brief This class handles orbital trajectories and
 * translating orbital position to galaxy position.
 */
class Orbit: public Trajectory {
    friend class System;
public: // ========================================================================================
    Orbit(GalaxyObj& object, const System* system = nullptr);

    void set_offset(const Vec2& offset);
    void set_radius(long double radius);
    void set_angular(double angular);

    Vec2 advance();
    Vec2 future_pos(const Time& interval) const;
private: // =======================================================================================
    const System* c_system;
    Vec2 m_offset; // Taxicab path from barycenter of system to center of orbit
    long double m_radius; // Distance of orbit from barycenter
    double m_angular; // Angular position of the orbiter relative to positive x-axis (in radians)
}; // =============================================================================================

#endif
