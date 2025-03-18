#include "system.h"
#include "system_object.h"
#include "../motion/orbit.h"
#include <type_traits>

System::System():
    MapObject(), m_primary(nullptr) { }
System::~System() {
    delete m_primary;
    for (MapObject* member : m_members) {
        delete member;
    }
}

void System::update_position() {
    // Progress along orbit
    MapObject::update_position();
    // Update primary
    if (m_primary != nullptr) {
        m_primary->set_position(MapObject::position());
    }
    // Update members
    for (MapObject* member : m_members) {
        member->update_position();
    }
}

const Vec2& System::barycenter() const {
    if (m_primary != nullptr) {
        return m_primary->position();
    } else return MapObject::position();
}

SystemObject* System::primary() const {
    return m_primary;
}

const std::vector<System*>& System::members() const {
    return m_members;
}
