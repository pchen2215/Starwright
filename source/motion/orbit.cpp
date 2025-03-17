#include "orbit.h"
#include "../mapobjects/system.h"

Orbit::Orbit(System* parent, long double distance, const Time& period, Direction direction):
    c_parent(parent), m_distance(distance),
    m_angular_velocity(2 * std::numbers::pi / period.minutes()) {
    if (direction == COUNTERCLOCKWISE) {
        m_angular_velocity *= -1.0;
    }
}

Vec2 Orbit::next() {
    m_angular += m_angular_velocity;
    return Vec2(c_parent->barycenter().x + m_distance * cosl(m_angular),
                c_parent->barycenter().y + m_distance * sinl(m_angular));
}
