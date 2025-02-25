#include "trajectory.h"

Trajectory::Trajectory(const GalaxyObj& object):
    c_object(object),
    m_speed(0.0) { }

void Trajectory::set_speed(double speed) {
    m_speed = speed;
}

Vec2 Trajectory::advance() {
    // TODO
    return Vec2();
}
Vec2 Trajectory::future_pos(const Time& interval) {
    // TODO
    return Vec2();
}
