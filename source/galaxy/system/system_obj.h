#ifndef SYSTEM_OBJ_H
#define SYSTEM_OBJ_H

#include "../galaxy_obj.h"
#include "../../utils/vec2.h"
#include "galaxy/galaxy.h"

class System;

class SystemObj: public GalaxyObj {
    friend class Galaxy;
    friend class System;
public:
    SystemObj(const System& system);

    Vec2 future_position(const Time& interval) const;
private:
    const System& m_system;
    size_t m_id;
};

#endif
