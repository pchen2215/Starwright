#include "orbit.h"

#include "../../utils/time.h"
#include "../galaxy_obj.h"
#include "../system/system.h"

// ================================================================================================
// CLASS ORBIT DEFINITION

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
