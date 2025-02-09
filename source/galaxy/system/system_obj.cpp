#include "system_obj.h"

SystemObj::SystemObj(const System& system):
    GalaxyObj(), m_system(system) {
    Galaxy::add(*this);
}
