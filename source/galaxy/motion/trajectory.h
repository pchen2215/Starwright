#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include "../../utils/time.h"
#include "../../utils/vec2.h"

class GalaxyObj;

class Trajectory {
public: // ========================================================================================
    Trajectory(const GalaxyObj& object);

    void set_speed(double speed);
    virtual Vec2 advance();
    virtual Vec2 future_pos(const Time& interval);
protected: // =====================================================================================
    const GalaxyObj& c_object; // object undertaking the motion
    double m_speed; // distance traveled per advancement interval
}; // =============================================================================================

#endif
