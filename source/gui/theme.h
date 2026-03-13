#ifndef __GUI_THEME_H
#define __GUI_THEME_H

// =======================================================================================

#include "gfx/color.h"

namespace gui::theme {

// =======================================================================================
// THEME COMPONENTS
// =======================================================================================

    enum component: u32 {
        CMP_BASE_1 = 0,
        CMP_BASE_2,
        CMP_BASE_LIGHT,
        CMP_BASE_HEAVY,
        CMP_BASE_SUPERHEAVY,

        CMP_BORDER,
        CMP_BORDER_HEAVY,
        CMP_BORDER_SUPERHEAVY,

        CMP_TEXT,
        CMP_TEXT_LIGHT,
        CMP_TEXT_HEAVY,
        CMP_TEXT_SUPERHEAVY,

        CMP_EXIT_BUTTON,
        CMP_EXIT_BUTTON_HEAVY,

        CMP_VP_BACKGROUND,
        CMP_VP_TRAJECTORY_1,
        CMP_VP_TRAJECTORY_2,
        CMP_VP_ENTITY_NEUTRAL,
        CMP_VP_ENTITY_SELF,
        CMP_VP_ENTITY_ALLY,
        CMP_VP_ENTITY_ENEMY,
        CMP_VP_ENTITY_OUTLINE,
        CMP_VP_BOX_SELECT,
        CMP_VP_BOX_SELECT_OUTLINE,

        __CMP_COUNT
    };


// =======================================================================================
// data CLASS DEFINITION
// =======================================================================================

    class data {
    public: // ===================================================================
        // ACCESS OPERATORS

        // Subscript operator
        constexpr gfx::rgba& operator[](const u32 c) {
            return _components[c];
        }

        // Subscript operator
        constexpr const gfx::rgba& operator[](const u32 c) const {
            return _components[c];
        }

        // Subscript operator
        constexpr gfx::rgba& operator[](const component c) {
            return _components[c];
        }

        // Subscript operator
        constexpr const gfx::rgba& operator[](const component c) const {
            return _components[c];
        }

    private: // ==================================================================
        // UNDERLYING ARRAY

        gfx::rgba _components[__CMP_COUNT];

    };

// =======================================================================================
// THEME FUNCTIONS
// =======================================================================================

    /// <summary>
    /// Loads a GUI theme from the provided file.
    /// </summary>
    /// <param name="file">The file containing the theme.</param>
    /// <returns>The loaded theme.</returns>
    data load(const std::string& file);

    /// <summary>
    /// Applies a theme for the GUI. This function should only be
    /// called once over the lifetime of the program.
    /// </summary>
    /// <param name="th">The theme.</param>
    void apply(const data& th);

}

// =======================================================================================
#endif
