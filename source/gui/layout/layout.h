#ifndef __GUI_LAYOUT_H
#define __GUI_LAYOUT_H

// Same-directory headers
#include "dockpanel.h"

// Other-directory headers
#include "gfx/gfx.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {

    struct layout {
        static constexpr std::string UPPER_WRAPPER = "0";
        static constexpr std::string LOWER_WRAPPER = "1";

        static constexpr std::string MENUBAR = "10";
        static constexpr std::string TOPBAR = "11";
        static constexpr std::string DOCKPANEL = "12";
        static constexpr std::string VIEWPORT = "13";

        tgui::Gui base;
        tgui::Panel::Ptr menu_bar;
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
            auto wrapper = base.get<tgui::Group>(LOWER_WRAPPER);
            if (wrapper->get(DOCKPANEL)) {
                wrapper->remove(dockpanel.wrapper);
            } else wrapper->add(dockpanel.wrapper, DOCKPANEL);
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
        void set_font(const std::string& file) {
            base.setFont(tgui::Font(file));
        }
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
