#ifndef __GUI_UTILITY_H
#define __GUI_UTILITY_H

// =======================================================================================

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::util {

// =======================================================================================
// BORDER SETTING FUNCTIONS
// =======================================================================================

    /// <summary>
    /// Sets only the left border value for a renderer.
    /// </summary>
    /// <param name="r">The renderer.</param>
    /// <param name="val">The border value.</param>
    template <typename Renderer>
    void set_left_border(Renderer r, const tgui::Outline val) {
        const tgui::Borders b = r->getBorders();
        r->setBorders({ val, b.getTop(), b.getRight(), b.getBottom() });
    }

    /// <summary>
    /// Sets only the top border value for a renderer.
    /// </summary>
    /// <param name="r">The renderer.</param>
    /// <param name="val">The border value.</param>
    template <typename Renderer>
    void set_top_border(Renderer r, const tgui::Outline val) {
        const tgui::Borders b = r->getBorders();
        r->setBorders({ b.getLeft(), val, b.getRight(), b.getBottom() });
    }

    /// <summary>
    /// Sets only the right border value for a renderer.
    /// </summary>
    /// <param name="r">The renderer.</param>
    /// <param name="val">The border value.</param>
    template <typename Renderer>
    void set_right_border(Renderer r, const tgui::Outline val) {
        const tgui::Borders b = r->getBorders();
        r->setBorders({ b.getLeft(), b.getTop(), val, b.getBottom() });
    }

    /// <summary>
    /// Sets only the bottom border value for a renderer.
    /// </summary>
    /// <param name="r">The renderer.</param>
    /// <param name="val">The border value.</param>
    template <typename Renderer>
    void set_bottom_border(Renderer r, const tgui::Outline val) {
        const tgui::Borders b = r->getBorders();
        r->setBorders({ b.getLeft(), b.getTop(), b.getRight(), val});
    }

// =======================================================================================
// POSITION TRANSLATION FUNCTIONS
// =======================================================================================

    /// <summary>
    /// Converts a position in actual pixels relative to the window to the equivalent
    /// position in logical pixels relative to the window.
    /// </summary>
    /// <param name="gui">The GUI.</param>
    /// <param name="x">The x-value in actual pixels.</param>
    /// <param name="y">The y-value in actual pixels.</param>
    /// <returns>The window position in logical pixels.</returns>
    inline exl::vec2f to_window_pos(const tgui::BackendGui& gui, int x, int y) {
        auto [lx, ly] = gui.mapPixelToCoords({ x, y });
        return { lx, ly };
    }

    /// <summary>
    /// Converts a position in actual pixels relative to the window to the
    /// equivalent position in logical pixels relative to the widget.
    /// </summary>
    /// <param name="widget">The widget.</param>
    /// <param name="x">The x-value in actual pixels.</param>
    /// <param name="y">The y-value in actual pixels.</param>
    /// <returns>The relative position in logical pixels.</returns>
    inline exl::vec2f to_relative_pos(tgui::Widget::Ptr widget, int x, int y) {
        const tgui::BackendGui& gui = *widget->getParentGui();
        tgui::Vector2f pos = gui.mapPixelToCoords({ x, y });
        pos -= widget->getAbsolutePosition();
        return { pos.x, pos.y };
    }

}

// =======================================================================================
#endif
