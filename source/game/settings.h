#ifndef __GAME_SETTINGS_H
#define __GAME_SETTINGS_H

#include <chrono>

class GameSettings {
public:
    uint16 window_x;
    uint16 window_y;
    float dpi_scaling;

    GameSettings();

    /// <summary>
    /// Setter for settings file.
    /// </summary>
    /// <param name="filepath">the path to the settings file,
    /// relative to the executable directory.</param>
    /// <returns>true if the file exists, false otherwise.</returns>
    bool set_file(const std::string& filepath);

    /// <summary>
    /// Saves the current settings to the settings file.
    /// </summary>
    void save() const;

    /// <summary>
    /// Loads settings from the settings file.
    /// </summary>
    void load();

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
    std::string _file;
    uint32 _frame_rate;
    uint32 _frame_time;
};

#endif
