#ifndef __GUI_LAYOUT_DOCKPANEL_H
#define __GUI_LAYOUT_DOCKPANEL_H

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {
    namespace lyt {

        struct dockpanel {
            tgui::Group::Ptr wrapper;
            tgui::Panel::Ptr base;
            tgui::TabContainer::Ptr docked;

            /// <summary>
            /// Sets which side of the GUI to nest the dockpanel.
            /// </summary>
            /// <param name="side">The side of the GUI.</param>
            void set_side(tgui::AutoLayout side);
        };

        /// <summary>
        /// Creates a dockpanel for the GUI layout.
        /// </summary>
        /// <param name="side">Which side of the screen
        /// to nest the dockpanel.</param>
        /// <returns>The created dockpanel.</returns>
        dockpanel create_dockpanel(tgui::AutoLayout side);

    }
}

#endif
