#ifndef MAP_OBJECT_H
#define MAP_OBJECT_H

#include "../utils/vec2.h"

class MapObject {
public:
    // @brief Getter for position
    const Vec2& position() const;
    // @brief Setter for position
    void set_position(const Vec2& new_position);
protected:
    // @brief Protected constructor; class MapObject should never be directly instantiated
    MapObject(const Vec2& position);
private:
    Vec2 m_position;
};

#endif
