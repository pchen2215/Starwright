#include "settings.h"

constexpr uint32 MIN_FPS = 10;
constexpr uint32 MAX_FPS = 120;

GameSettings::GameSettings() { reset(); }

uint32 GameSettings::frame_rate() const { return _frame_rate; }

void GameSettings::set_frame_rate(uint32 frame_rate) {
    _frame_rate = std::clamp(frame_rate, MIN_FPS, MAX_FPS);
    _frame_time = 1000000000 / _frame_rate;
}

std::chrono::nanoseconds GameSettings::frame_time() const {
    return std::chrono::nanoseconds(_frame_time);
}

void GameSettings::reset() {
    window_x = 1920;
    window_y = 1080;
    dpi_scaling = 1.0;
    set_frame_rate(60);
}
