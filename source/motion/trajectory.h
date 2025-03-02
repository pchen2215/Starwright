#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include "../utils/vec2.h"

class Trajectory {
public:
    /**
     * @brief Calculates the next position along the trajectory.
     */
    virtual Vec2 next() = 0;
private:

};

#endif
