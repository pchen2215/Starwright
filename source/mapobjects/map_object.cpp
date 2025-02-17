#include "map_object.h"

MapObject::MapObject():
    m_position(0.0L, 0.0L) {
}

const Vec2& MapObject::position() const {
    return m_position;
}

void MapObject::set_position(const Vec2& new_position) {
    m_position = new_position;
}
