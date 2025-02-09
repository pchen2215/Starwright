#include "galaxy_obj.h"

GalaxyObj::GalaxyObj():
    m_position() { }

const Vec2& GalaxyObj::position() const {
    return m_position;
}