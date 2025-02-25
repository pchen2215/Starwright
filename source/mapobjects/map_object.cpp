#include "map_object.h"

MapObject::MapObject(const Vec2& position):
    m_position(position) { }

const Vec2& MapObject::position() const {
    return m_position;
}
void MapObject::set_position(const Vec2& new_position) {
    m_position = new_position;
}
