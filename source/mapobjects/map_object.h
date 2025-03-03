#ifndef MAP_OBJECT_H
#define MAP_OBJECT_H

#include "../utils/vec2.h"
#include "../motion/trajectory.h"

class MapObject {
public:
    // @brief Destructor.
    virtual ~MapObject();

    // @brief Getter for position
    const Vec2& position() const;
    // @brief Setter for position
    void set_position(const Vec2& position);
    // @brief Updates position according to current trajectory
    virtual void update_position();

    // @brief Getter for trajectory
    Trajectory* trajectory() const;
    // @brief Setter for trajectory
    void set_trajectory(Trajectory* trajectory);
protected:
    // @brief Protected default constructor. MapObject should never be directly instantiated.
    MapObject(const Vec2& position = Vec2(0, 0), Trajectory* trajectory = nullptr);
private:
    Vec2 m_position;
    Trajectory* m_trajectory;
};

#endif
