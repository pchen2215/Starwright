#include "system.h"
#include "system_object.h"

System::System():
    MapObject(Vec2()), c_primary(nullptr) { }

long double System::gravity_well() const {
    return m_gravity_well;
}
