#include "theme.h"
#include <fstream>
#include <filesystem>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

// =======================================================================================

/// <summary>
/// Writes a theme file for TGUI usage using the provided GUI color theme.
/// </summary>
/// <param name="file">The file to write.</param>
/// <param name="th">The theme.</param>
static void write_theme_file(const std::string& file, const gui::theme::data& th) {
    std::ofstream ostr;
    ostr.open(file);

    // Write colors
    const auto write_color = [&ostr](const std::string& label, const gfx::rgba color) {
        ostr << label + " = " + color.to_string() + ";\n";
    };
    write_color("BackgroundColor", th[gui::theme::CMP_BASE_1]);
    write_color("BackgroundColorDown", th[gui::theme::CMP_BASE_HEAVY]);
    write_color("BackgroundColorHover", th[gui::theme::CMP_BASE_HEAVY]);
    write_color("BackgroundColorDownHover", th[gui::theme::CMP_BASE_SUPERHEAVY]);
    write_color("BorderColor", th[gui::theme::CMP_BORDER]);
    write_color("BorderColorFocused", th[gui::theme::CMP_BORDER_HEAVY]);
    write_color("TextColor", th[gui::theme::CMP_TEXT]);
    write_color("TextColorHover", th[gui::theme::CMP_TEXT_HEAVY]);
    write_color("TextColorDownHover", th[gui::theme::CMP_TEXT_SUPERHEAVY]);
    write_color("CloseButtonBackgroundColorHover", th[gui::theme::CMP_EXIT_BUTTON]);
    write_color("CloseButtonBackgroundColorDownHover", th[gui::theme::CMP_TEXT_HEAVY]);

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

// =======================================================================================

gui::theme::data gui::theme::load(const std::string& file) {
    data th;

    // Parse file
    std::ifstream istr;
    istr.open(file);
    for (u32 i = 0; i < __CMP_COUNT; i++) {
        istr.ignore(std::numeric_limits<std::streamsize>::max(), '=');
        i32 r, g, b, a;
        istr >> r >> g >> b >> a;
        th[i] = { (u8)r, (u8)g, (u8)b, (u8)a };
    }
    istr.close();

    // Return
    return th;
}

// =======================================================================================

void gui::theme::apply(const data& th) {
    const std::string filepath = "~$themefile.tmp"; // TODO: make compile-time constant
    write_theme_file(filepath, th);
    tgui::Theme::setDefault(filepath);
    std::filesystem::remove(filepath);
}

// =======================================================================================
