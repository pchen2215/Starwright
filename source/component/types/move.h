#ifndef COMPONENT_MOVE_H
#define COMPONENT_MOVE_H

struct Acceleration {
    float magnitude = 0.0f;
    float direction = 0.0f;
};

struct Velocity {
    float magnitude = 0.0f;
    float direction = 0.0f;
};

/* Component Type 001 */
struct MoveComponent {
    Acceleration acceleration;
    Velocity velocity;
};

#endif
