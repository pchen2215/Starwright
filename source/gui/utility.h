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
    /// Converts a position in actual pixels relative to the window
    /// to the corresponding position in logical pixels relative to
    /// the window.
    /// </summary>
    /// <param name="gui">The GUI.</param>
    /// <param name="pos">The position in actual pixels relative to
    /// the window.</param>
    /// <returns>The position in logical pixels relative to the
    /// window.</returns>
    inline vec2 get_window_pos(const tgui::BackendGui& gui, vec2 pos) {
        tgui::Vector2i actual_pos = { (int)pos.x, (int)pos.y };
        tgui::Vector2f logical_pos = gui.mapPixelToCoords(actual_pos);
        return { logical_pos.x, logical_pos.y };
    }

    /// <summary>
    /// Converts a position in actual pixels relative to the window
    /// to the corresponding position in logical pixels relative to a
    /// widget.
    /// </summary>
    /// <param name="widget">The widget.</param>
    /// <param name="pos">The position in actual pixels relative to
    /// the parent window.</param>
    /// <returns>The position in logical pixels relative to the
    /// provided widget.</returns>
    inline vec2 get_relative_pos(tgui::Widget::Ptr widget, vec2 pos) {
        const tgui::BackendGui& gui = *widget->getParentGui();
        tgui::Vector2i actual_pos = { (int)pos.x, (int)pos.y };
        tgui::Vector2f logical_pos = gui.mapPixelToCoords(actual_pos);
        logical_pos -= widget->getAbsolutePosition();
        return { logical_pos.x, logical_pos.y };
    }

}

#endif
