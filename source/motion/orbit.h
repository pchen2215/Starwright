#ifndef ORBIT_H
#define ORBIT_H

#include "trajectory.h"
#include "../utils/time.h"
#include "../generation/system_generator.h"

class System;
class Orbit: public Trajectory {
    friend class SystemGenerator;
public:
    enum Direction {
        CLOCKWISE, COUNTERCLOCKWISE
    };
    /**
     * @brief Default constructor.
     * @param parent A pointer to the system that the constructed system belongs to.
     * @param distance The orbital distance from the barycenter of the parent system in AU.
     * @param period The duration over which a full orbital revolution is completed.
     * @param direction The direction of motion.
     */
    Orbit(System* parent, long double distance, const Time& period, Direction direction);

    /**
     * @brief Calculates the next position along the orbit.
     *
     * Overloaded from Trajectory::next()
     */
    Vec2 next();

    const System* parent() const {
        return c_parent;
    }
    long double distance() const {
        return m_distance;
    }
private:
    const System* c_parent;
    long double m_distance;
    long double m_angular = 0.0;
    long double m_angular_velocity;
};

#endif
