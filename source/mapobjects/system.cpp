#include "system.h"
#include "system_object.h"
#include "../motion/orbit.h"  

System::System():
    MapObject(Vec2()), m_primary(nullptr) {
    MapObject::set_trajectory(new Orbit);
}

void System::update_position() {
    // Progress along orbit
    MapObject::update_position();
    // Update primary
    if (m_primary != nullptr) {
        m_primary->set_position(MapObject::position());
    }
    // Update dependents
    for (MapObject* dep : m_dependents) {
        dep->update_position();
    }
}

const Vec2& System::barycenter() const {
    if (m_primary != nullptr) {
        return m_primary->position();
    } else return MapObject::position();
}
