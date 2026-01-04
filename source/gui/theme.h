#ifndef __GUI_THEME_H
#define __GUI_THEME_H

// Higher-level headers
#include "gfx/color.h"

namespace gui {

    /// <summary>
    /// gui::theme stores a set of named color values that are
    /// used to color GUI elements.
    /// </summary>
    struct theme {
        // Base colors
        gfx::rgba base_1;
        gfx::rgba base_2;
        gfx::rgba base_heavy;
        gfx::rgba base_superheavy;

        // Border color
        gfx::rgba border;
        gfx::rgba border_heavy;
        gfx::rgba border_superheavy;

        // Text colors
        gfx::rgba text;
        gfx::rgba text_heavy;
        gfx::rgba text_superheavy;

        // Exit button colors
        gfx::rgba exit_button;
        gfx::rgba exit_button_heavy;

        // Viewport colors
        gfx::rgba vp_background;
        gfx::rgba vp_trajectory_1;
        gfx::rgba vp_trajectory_2;
        gfx::rgba vp_entity_neutral;
        gfx::rgba vp_entity_self;
        gfx::rgba vp_entity_ally;
        gfx::rgba vp_entity_enemy;
        gfx::rgba vp_entity_outline;
        gfx::rgba vp_box_select;
        gfx::rgba vp_box_select_outline;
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
    void apply_theme(const theme& th);

}

#endif
