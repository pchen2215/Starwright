#include "settings.h"
#include <filesystem>
#include <fstream>

constexpr uint32 MIN_FPS = 10;
constexpr uint32 MAX_FPS = 120;

// TEMP
#define WINDOW_WIDTH "window width"
#define WINDOW_HEIGHT "window height"
#define DPI_SCALING "dpi scaling"
#define FPS "fps"
// TEMP

GameSettings::GameSettings() { reset(); }

bool GameSettings::set_file(const std::string& filepath) {
    _file = filepath;
    return std::filesystem::exists(filepath);
}

void GameSettings::save() const {
    std::ofstream file(_file);
    file.clear();
    file << WINDOW_WIDTH << "=" << window_x << "\n";
    file << WINDOW_HEIGHT << "=" << window_y << "\n";
    file << DPI_SCALING << "=" << dpi_scaling << "\n";
    file << FPS << "=" << (int)fps << "\n";
    file.close();
}

void GameSettings::load() {
    std::ifstream file(_file);
    if (file.good()) {
        std::string line;
        while (std::getline(file, line)) {
            // Get property and value fields
            size_t cutoff = line.find('=');
            if (cutoff == std::string::npos) { continue; }
            std::string property = line.substr(0, cutoff);
            std::string value = line.substr(cutoff + 1);

            // Set property to value
            if (property == WINDOW_WIDTH) {
                window_x = std::stoi(value);
            } else if (property == WINDOW_HEIGHT) {
                window_y = std::stoi(value);
            } else if (property == DPI_SCALING) {
                dpi_scaling = std::stof(value);
            } else if (property == FPS) {
                fps = std::stoi(value);
            }
        }
    }
}

void GameSettings::reset() {
    window_x = 1920;
    window_y = 1080;
    dpi_scaling = 1.0;
    fps = 60;
}
