#include "system.h"

#include "../../utils/vec2.h"
#include "../galaxy.h"
#include "system_obj.h"

// ================================================================================================
// CLASS SYSTEM DEFINITION

System::System(bool has_primary):
    m_primary(has_primary ? new SystemObj(*this) : nullptr),
    m_barycenter(has_primary ? m_primary->m_position : m_position), m_orbit(*this) {
    Galaxy::add(*this);
}
System::~System() {
    delete m_primary;
}

const Vec2& System::position() const {
    return m_barycenter;
}

void System::advance() {
    m_barycenter = m_orbit.advance();
    for (GalaxyObj* sys : m_members) {
        sys->advance();
    }
}

Orbit* System::orbit() {
    return &m_orbit;
}

SystemObj* System::primary_body() {
    return m_primary;
}

void System::add_member(System* new_member) {
    m_members.push_back(new_member);
    new_member->m_orbit.c_system = this;
}

// ================================================================================================
