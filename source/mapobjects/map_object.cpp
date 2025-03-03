#include "map_object.h"

MapObject::~MapObject() {
    delete m_trajectory;
}

MapObject::MapObject(const Vec2& position, Trajectory* trajectory):
    m_position(position), m_trajectory(trajectory) { }

const Vec2& MapObject::position() const {
    return m_position;
}
void MapObject::set_position(const Vec2& position) {
    m_position = position;
}
void MapObject::update_position() {
    if (m_trajectory != nullptr) {
        m_position = m_trajectory->next();
    }
}

Trajectory* MapObject::trajectory() const {
    return m_trajectory;
}
void MapObject::set_trajectory(Trajectory* trajectory) {
    m_trajectory = trajectory;
}
