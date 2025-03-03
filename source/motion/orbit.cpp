#include "orbit.h"
#include "../mapobjects/system.h"

Orbit::Orbit(System* parent, long double distance, const Time& period):
    c_parent(parent), m_distance(distance / 63240),
    m_angular_velocity(120 * std::numbers::pi / period.minutes()) { }

Vec2 Orbit::next() {
    m_angular += m_angular_velocity;
    return Vec2(c_parent->barycenter().x + m_distance * cosl(m_angular),
                c_parent->barycenter().y + m_distance * sinl(m_angular));
}
