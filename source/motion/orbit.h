#ifndef ORBIT_H
#define ORBIT_H

#include "trajectory.h"
#include "../generation/system_generator.h"

class System;
class Orbit: public Trajectory {
    friend class SystemGenerator;
public:
    /**
     * @brief Calculates the next position along the orbit.
     *
     * Overloaded from Trajectory::next()
     */
    Vec2 next();
private:
    const System* c_system = nullptr;
    long double m_radius = 1.0 / 63240;
    long double m_angular = 0.0;
    long double m_angular_velocity = 2 * std::numbers::pi / (365 * 24);
};

#endif
