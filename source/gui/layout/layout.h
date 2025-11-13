#ifndef __GUI_LAYOUT_H
#define __GUI_LAYOUT_H

// Same-directory headers
#include "dockpanel.h"
#include "menubar.h"

// Other-directory headers
#include "common/math/vec2.h"
#include "gfx/gfx.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {

    struct layout {
        // Base GUI
        tgui::Gui base;

        // First-level wrappers
        tgui::Group::Ptr upper_wrapper;
        tgui::Group::Ptr lower_wrapper;

        // Major widget areas
        lyt::menubar menubar;
        tgui::Panel::Ptr top_bar;
        lyt::dockpanel dockpanel;
        tgui::Panel::Ptr viewport;

        /// <summary>
        /// Displays the GUI.
        /// </summary>
        void display() { base.draw(); }

        /// <summary>
        /// Toggles the dockpanel on or off.
        /// </summary>
        void toggle_dockpanel() {
            if (dockpanel.wrapper->getParentGui() == &base) {
                lower_wrapper->remove(dockpanel.wrapper);
            } else lower_wrapper->add(dockpanel.wrapper);
        }

        /// <summary>
        /// Checks if the viewport is directly under the mouse cursor.
        /// </summary>
        /// <param name="cursor">The position of the cursor in
        /// actual pixels.</param>
        /// <returns>true if the viewport is directly under the
        /// cursor, else false.</returns>
        bool over_viewport(vec2 cursor) const {
            tgui::Vector2i c = { (int)cursor.x, (int)cursor.y };
            return base.getWidgetBelowMouseCursor(c, true) == viewport;
        }

        /// <summary>
        /// Sets the DPI factor for the GUI.
        /// </summary>
        /// <param name="dpi">The DPI factor.</param>
        void set_dpi(float dpi) {
            base.setRelativeView({ 0, 0, 1 / dpi, 1 / dpi });
            tgui::getBackend()->setFontScale(dpi);
        }

        /// <summary>
        /// Sets the font for the GUI.
        /// </summary>
        /// <param name="file">The file containing the font.</param>
        void set_font(const std::string& file) { base.setFont(tgui::Font(file)); }
    };

    /// <summary>
    /// Initializes and sets up the main GUI layout.
    /// </summary>
    /// <param name="window">The window to create the GUI on.</param>
    /// <param name="renderer">The renderer to use for the GUI.</param>
    /// <param name="layout">The GUI layout to construct.</param>
    void setup(gfx::rwindow window, gfx::renderer renderer, layout& layout);

}

#endif
