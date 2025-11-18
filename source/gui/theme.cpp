#include "theme.h"
#include <fstream>
#include <filesystem>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

/// <summary>
/// Converts a color to string representation.
/// </summary>
/// <param name="color">The color to convert.</param>
/// <returns>The string representation of the color in the form:
/// "rgba(r, g, b, a)"</returns>
static std::string to_string(gfx::rgba color) {
    std::string r = std::to_string(color.r);
    std::string g = std::to_string(color.g);
    std::string b = std::to_string(color.b);
    std::string a = std::to_string(color.a);
    return "rgba(" + r + ", " + g + ", " + b + ", " + a + ")";
}

/// <summary>
/// Writes a theme file for TGUI usage using the provided GUI color theme.
/// </summary>
/// <param name="file">The file to write.</param>
/// <param name="th">The theme.</param>
static void write_theme_file(const std::string& file, const gui::theme& th) {
    std::ofstream ostr;
    ostr.open(file);

    // Write colors
    ostr << "BackgroundColor = " + to_string(th.base_1) + ";\n" +
            "BackgroundColorHover = " + to_string(th.base_heavy) + ";\n" +
            "BackgroundColorDownHover = " + to_string(th.base_superheavy) + ";\n" +
            "BorderColor = " + to_string(th.border) + ";\n" +
            "TextColor = " + to_string(th.text) + ";\n" +
            "TextColorHover = " + to_string(th.text_heavy) + ";\n" +
            "TextColorDownHover = " + to_string(th.text_superheavy) + ";\n" +
            "CloseButtonBackgroundColorHover = " + to_string(th.exit_button) + ";\n" +
            "CloseButtonBackgroundColorDownHover = " + to_string(th.exit_button_heavy) + ";\n";

    // Write widget settings
    ostr << "Button {\n"
	        "    BackgroundColor = &BackgroundColor;\n"
	        "    BackgroundColorHover = &BackgroundColorHover;\n"
            "    BackgroundColorDownHover = &BackgroundColorDownHover;\n"
            "    Borders = 1;\n"
            "    BorderColor = &BorderColor;\n"
            "}\n"
            "CloseButton: Button {\n"
            "    BackgroundColorHover = &CloseButtonBackgroundColorHover;\n"
            "    BackgroundColorDownHover = &CloseButtonBackgroundColorDownHover;\n"
            "}\n"
            "ChildWindow {\n"
            "    TitleBarColor = &BackgroundColor;\n"
            "    BackgroundColor = &BackgroundColor;\n"
            "    Borders = 1;\n"
            "    BorderColor = &BorderColor;\n"
            "    DistanceToSide = 2;\n"
            "    CloseButton = &CloseButton;\n"
            "}\n"
            "MenuBar {\n"
            "    BackgroundColor = &BackgroundColor;\n"
            "    SelectedBackgroundColor = &BackgroundColorHover;\n"
            "    SelectedTextColor = &TextColorHover;\n"
            "}\n";

    // Close file
    ostr.close();
}

gui::theme gui::load_theme(const std::string& file) {
    std::ifstream istr;
    istr.open(file);

    // Parse file
    std::vector<gfx::rgba> colors;
    std::string buffer;
    while (istr >> buffer) if (buffer == "=") {
        std::string r;
        std::string g;
        std::string b;
        istr >> r >> g >> b;
        colors.emplace_back(std::stoi(r), std::stoi(g), std::stoi(b), 255);
    }

    // Build theme
    theme th = {
        // Base colors
        colors[0], colors[1], colors[2], colors[3],
        // Border color
        colors[4],
        // Text colors
        colors[5], colors[6], colors[7],
        // Exit button colors
        colors[8], colors[9],
    };

    // Return
    return th;
}

void gui::apply_theme(theme th) {
    // Create temporary TGUI theme file
    std::string filepath = "resources/themes/~backendtheme";
    write_theme_file(filepath, th);

    // Load theme into TGUI
    tgui::Theme::setDefault(filepath);

    // Clean up temporary file
    std::filesystem::remove(filepath);
}
