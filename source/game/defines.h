#ifndef __GAME_DEFINES_H
#define __GAME_DEFINES_H

#include "utils/units.h"

// Permitted ranges
constexpr int MIN_FRAME_RATE = 10;
constexpr int MAX_FRAME_RATE = 120;
constexpr int MIN_SIMULATION_SPEED = 1;
constexpr int MAX_SIMULATION_SPEED = 43200; // 30 days per second
constexpr int MIN_AMBIENT_STARS = 0;
constexpr int MAX_AMBIENT_STARS = 4000;

// Default values
constexpr int DEFAULT_WINDOW_WIDTH = 1920;
constexpr int DEFAULT_WINDOW_HEIGHT = 1080;
constexpr int DEFAULT_FRAME_RATE = 60;
constexpr int DEFAULT_SIMULATION_SPEED = 6; // 1 hour per second
constexpr int DEFAULT_AMBIENT_STARS = 4000;

constexpr double DEFAULT_GALAXY_RADIUS = 5000.0 * units::LY_TO_AU;

// Hard settings
constexpr int SIMULATION_INTERVAL = 10; // minutes simulated per step
constexpr int MOVEMENT_INTERVAL = 10;
constexpr int AMBIENT_STAR_LAYERS = 4;
constexpr int SYSTEM_KEPLER_BODY_CAP = 50;

#endif
