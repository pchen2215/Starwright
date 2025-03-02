#include "orbit.h"
#include "../mapobjects/system.h"

Vec2 Orbit::next() {
    m_angular += m_angular_velocity;
    return Vec2(c_system->barycenter().x + m_radius * cosl(m_angular),
                c_system->barycenter().y + m_radius * sinl(m_angular));
}
