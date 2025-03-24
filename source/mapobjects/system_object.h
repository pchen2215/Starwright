#ifndef SYSTEM_OBJECT_H
#define SYSTEM_OBJECT_H

#include "map_object.h"

class System;
class SystemObject: public MapObject {
public:
    SystemObject(System* system):
        MapObject(), c_system(system) { }

    const System* system() const {
        return c_system;
    }

    // TEMPORARY PUBLIC MEMBER
    double radius; // TEMPORARY MEMBER MEMBER
    // TEMPORARY PUBLIC MEMBER
private:
    const System* c_system;
};

#endif
