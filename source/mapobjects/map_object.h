#ifndef MAP_OBJECT_H
#define MAP_OBJECT_H

#include "../utils/vec2.h"
#include "../motion/trajectory.h"

class MapObject {
public:
    // @brief Getter for position
    const Vec2& position() const;
    // @brief Setter for position
    void set_position(const Vec2& new_position);
    // @brief Updates position according to current trajectory
    virtual void update_position();

    // @brief Getter for trajectory
    Trajectory* trajectory() const;
    // @brief Setter for trajectory
    void set_trajectory(Trajectory* new_trajectory);

    virtual std::vector<Vec2> get_positions() const {
        std::vector<Vec2> pos;
        pos.push_back(m_position);
        return pos;
    }


protected:
    // @brief Protected constructor; class MapObject should never be directly instantiated
    MapObject(const Vec2& position);
private:
    Vec2 m_position;
    Trajectory* m_trajectory;
};

#endif
