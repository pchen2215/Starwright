#include "orbit.h"

#include "../../utils/time.h"
#include "../galaxy_obj.h"
#include "../system/system.h"

// ================================================================================================
// CLASS ORBIT DEFINITION

Orbit::Orbit(GalaxyObj& object, const System* system = nullptr):
    Trajectory(object), c_system(system),
    m_offset(), m_radius(0.0), m_angular(0.0) { }

void Orbit::set_offset(const Vec2& offset) {
    m_offset = offset;
}
void Orbit::set_radius(long double radius) {
    m_radius = radius;
}
void Orbit::set_angular(double angular) {
    m_angular = angular;
}

Vec2 Orbit::advance() {
    assert(c_system != nullptr); // every orbit is part of a system except the root galaxy's orbit
    m_angular = m_angular + m_speed;
    Vec2 relative_pos = m_offset + Vec2(m_radius * cosl(m_angular), m_radius * sinl(m_angular));
    return (c_system->position() + relative_pos);
}

Vec2 Orbit::future_pos(const Time& interval) const {
    assert(false); // TODO: implement function
    return Vec2(0.0, 0.0);
}

// ================================================================================================
