#include "system_obj.h"

SystemObj::SystemObj(const System& system):
    GalaxyObj(), m_system(system) {
    Galaxy::add(*this);
}

Vec2 SystemObj::future_position(const Time& interval) const {
    return m_system.future_position(interval);
}
