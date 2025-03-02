#ifndef SYSTEM_OBJECT_H
#define SYSTEM_OBJECT_H

#include "map_object.h"

class SystemObject: public MapObject {
public:
    SystemObject():
        MapObject(Vec2()) { }
private:
};

#endif
