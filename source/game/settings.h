#ifndef __GAME_SETTINGS_H
#define __GAME_SETTINGS_H

#include <chrono>

class GameSettings {
public:
    uint16 window_x;
    uint16 window_y;
    float dpi_scaling;
    uint8 fps;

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
    /// Reset settings to default.
    /// </summary>
    void reset();

private:
    std::string _file;
};

#endif
