#include "galaxy_obj.h"

GalaxyObj::GalaxyObj():
    m_position() { }

const Vec2& GalaxyObj::position() const {
    return m_position;
}

void GalaxyObj::advance() {
   // TODO;
}
Vec2 GalaxyObj::future_position(const Time& interval) {
   // TODO
    return Vec2();
}
