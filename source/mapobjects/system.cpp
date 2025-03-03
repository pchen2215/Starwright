#include "system.h"
#include "system_object.h"
#include "../motion/orbit.h"
#include <type_traits>

System::System():
    MapObject(), m_primary(nullptr) { }
System::~System() {
    delete m_primary;
    for (MapObject* obj : m_dependents) {
        delete obj;
    }
}

void System::update_position() {
    // Progress along orbit
    MapObject::update_position();
    // Update primary
    if (m_primary != nullptr) {
        m_primary->set_position(MapObject::position());
    }
    // Update dependents
    for (MapObject* dependent : m_dependents) {
        dependent->update_position();
    }
}

const Vec2& System::barycenter() const {
    if (m_primary != nullptr) {
        return m_primary->position();
    } else return MapObject::position();
}

std::vector<SystemObject*> System::get_objects() const {
    std::vector<SystemObject*> objects;
    if (m_primary != nullptr) {
        objects.push_back(m_primary);
    }
    for (MapObject* obj : m_dependents) {
        if (dynamic_cast<System*>(obj) != nullptr) {
            for (SystemObject* subsytem_obj : dynamic_cast<System*>(obj)->get_objects()) {
                objects.push_back(subsytem_obj);
            }
        } else if (dynamic_cast<SystemObject*>(obj) != nullptr) {
            objects.push_back(dynamic_cast<SystemObject*>(obj));
        }
    }
    return objects;
}
