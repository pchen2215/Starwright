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
System::~System() { delete m_primary; }

void System::advance() {
	m_barycenter = m_orbit.advance();
	for (GalaxyObj* sys: m_members) {
		sys->advance();
	}
}

// ================================================================================================
