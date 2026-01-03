#ifndef __GUI_UTILITY_H
#define __GUI_UTILITY_H

// Higher-level headers
#include "common/math/vec2.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {

    /// <summary>
    /// Converts a position in actual pixels relative to the window to the
    /// equivalent position in logical pixels relative to the window.
    /// </summary>
    /// <param name="gui">The GUI.</param>
    /// <param name="x">The x-value in actual pixels.</param>
    /// <param name="y">The y-value in actual pixels.</param>
    /// <returns>The window position in logical pixels.</returns>
    inline vec2 to_window_pos(const tgui::BackendGui& gui, int x, int y) {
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
    inline vec2 to_relative_pos(tgui::Widget::Ptr widget, int x, int y) {
        const tgui::BackendGui& gui = *widget->getParentGui();
        tgui::Vector2f pos = gui.mapPixelToCoords({ x, y });
        pos -= widget->getAbsolutePosition();
        return { pos.x, pos.y };
    }

}

#endif
