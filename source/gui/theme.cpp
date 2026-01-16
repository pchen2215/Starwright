#include "theme.h"
#include <fstream>
#include <filesystem>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

/// <summary>
/// Writes a theme file for TGUI usage using the provided GUI color theme.
/// </summary>
/// <param name="file">The file to write.</param>
/// <param name="th">The theme.</param>
static void write_theme_file(const std::string& file, const gui::theme& th) {
    std::ofstream ostr;
    ostr.open(file);

    // Write colors
    ostr << "BackgroundColor = " + th.base_1.to_string() + ";\n";
    ostr << "BackgroundColorDown = " + th.base_heavy.to_string() + ";\n";
    ostr << "BackgroundColorHover = " + th.base_heavy.to_string() + ";\n";
    ostr << "BackgroundColorDownHover = " + th.base_superheavy.to_string() + ";\n";
    ostr << "BorderColor = " + th.border.to_string() + ";\n";
    ostr << "BorderColorFocused = " + th.border_heavy.to_string() + ";\n";
    ostr << "TextColor = " + th.text.to_string() + ";\n";
    ostr << "TextColorHover = " + th.text_heavy.to_string() + ";\n";
    ostr << "TextColorDownHover = " + th.text_superheavy.to_string() + ";\n";
    ostr << "CloseButtonBackgroundColorHover = " + th.exit_button.to_string() + ";\n";
    ostr << "CloseButtonBackgroundColorDownHover = " + th.exit_button_heavy.to_string() + ";\n";

    // Write widget settings
    ostr << "Button {\n";
    ostr << "   BackgroundColor = &BackgroundColor;\n";
    ostr << "   BackgroundColorHover = &BackgroundColorHover;\n";
    ostr << "   BackgroundColorDownHover = &BackgroundColorDownHover;\n";
    ostr << "   Borders = 1;\n";
    ostr << "   BorderColor = &BorderColor;\n";
    ostr << "}\n";
    ostr << "CloseButton: Button {\n";
    ostr << "   BackgroundColorHover = &CloseButtonBackgroundColorHover;\n";
    ostr << "   BackgroundColorDownHover = &CloseButtonBackgroundColorDownHover;\n";
    ostr << "}\n";
    ostr << "ToggleButton {\n";
    ostr << "   BackgroundColor = &BackgroundColor;\n";
    ostr << "   BackgroundColorDown = &BackgroundColorDown;\n";
    ostr << "   BackgroundColorHover = &BackgroundColorHover;\n";
    ostr << "   BackgroundColorDownHover = &BackgroundColorDownHover;\n";
    ostr << "   Borders = 1;\n";
    ostr << "   BorderColor = &BorderColor;\n";
    ostr << "}\n";
    ostr << "ChildWindow {\n";
    ostr << "   TitleBarColor = &BackgroundColor;\n";
    ostr << "   BackgroundColor = &BackgroundColor;\n";
    ostr << "   Borders = 1;\n";
    ostr << "   BorderColor = &BorderColor;\n";
    ostr << "   BorderColorFocused = &BorderColorFocused;\n";
    ostr << "   DistanceToSide = 2;\n";
    ostr << "   CloseButton = &CloseButton; \n";
    ostr << "}\n";
    ostr << "EditBox {\n";
    ostr << "   CaretWidth = 1;\n";
    ostr << "   CaretColor = &TextColor;\n";
    ostr << "   SelectedTextColor = &TextColor;\n";
    ostr << "   SelectedTextBackgroundColor = &BackgroundColorDownHover;\n";
    ostr << "}\n";
    ostr << "MenuBar {\n";
    ostr << "   BackgroundColor = &BackgroundColor;\n";
    ostr << "   SelectedBackgroundColor = &BackgroundColorHover;\n";
    ostr << "}\n";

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
        int r, g, b, a;
        istr >> r >> g >> b >> a;
        colors.emplace_back(r, g, b, a);
    }

    // Build theme
    theme th = {
        // Base colors
        colors[0], colors[1], colors[2], colors[3],
        // Border color
        colors[4], colors[5], colors[6],
        // Text colors
        colors[7], colors[8], colors[9],
        // Exit button colors
        colors[10], colors[11],
        // Viewport colors
        colors[12], colors[13], colors[14], colors[15],
        colors[16], colors[17], colors[18], colors[19],
        colors[20], colors[21],
    };

    // Return
    return th;
}

void gui::apply_theme(const theme& th) {
    // Create temporary TGUI theme file
    std::string filepath = "resources/themes/~backendtheme";
    write_theme_file(filepath, th);

    // Load theme into TGUI
    tgui::Theme::setDefault(filepath);

    // Clean up temporary file
    std::filesystem::remove(filepath);
}
