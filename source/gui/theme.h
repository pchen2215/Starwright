#ifndef __GUI_THEME_H
#define __GUI_THEME_H

// Other-directory headers
#include "gfx/color.h"

namespace gui {

    /// <summary>
    /// Struct gui::theme stores a set of named color values
    /// that are used to color GUI elements.
    /// </summary>
    struct theme {
        gfx::rgba base_1;
        gfx::rgba base_2;
        gfx::rgba base_heavy;
        gfx::rgba base_superheavy;

        gfx::rgba border;

        gfx::rgba text;
        gfx::rgba text_heavy;
        gfx::rgba text_superheavy;

        gfx::rgba exit_button;
        gfx::rgba exit_button_heavy;
    };

    /// <summary>
    /// Loads a GUI theme from the provided file.
    /// </summary>
    /// <param name="file">The file containing the theme.</param>
    /// <returns>The loaded theme.</returns>
    theme load_theme(const std::string& file);

    /// <summary>
    /// Applies a theme for the GUI. This function should only be
    /// called once over the lifetime of the program.
    /// </summary>
    /// <param name="th">The theme.</param>
    void apply_theme(theme th);

}

#endif
