#ifndef __GAME_SETTINGS_H
#define __GAME_SETTINGS_H

#include "utils/spatial/vec2.h"
#include <chrono>

class GameSettings {
public:
    uint16 window_x;
    uint16 window_y;
    float dpi_scaling;

    GameSettings();

    /// <summary>
    /// Retrieves the desired frame rate.
    /// </summary>
    /// <returns>The desired frame rate.</returns>
    uint32 frame_rate() const;

    /// <summary>
    /// Setter for desired frame rate.
    /// </summary>
    /// <param name="frame_rate">The desired frame rate in FPS.</param>
    void set_frame_rate(uint32 frame_rate);

    /// <summary>
    /// Retrieves the time allocated per frame.
    /// </summary>
    /// <returns>The time allocated for each frame in nanoseconds.</returns>
    std::chrono::nanoseconds frame_time() const;

    /// <summary>
    /// Reset settings to default.
    /// </summary>
    void reset();

private:
    uint32 _frame_rate;
    uint32 _frame_time;
};

#endif
