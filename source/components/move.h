#ifndef COMPONENT_MOVE_H
#define COMPONENT_MOVE_H

struct Acceleration {
    float magnitude;
    float direction;
};

struct Velocity {
    float magnitude;
    float direction;
};

struct MoveComponent {
    Acceleration acceleration;
    Velocity velocity;
};

#endif
