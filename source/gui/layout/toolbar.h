#ifndef __GUI_LAYOUT_TOOLBAR_H
#define __GUI_LAYOUT_TOOLBAR_H

// Higher-level headers
#include "gui/updatable/clock.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::lyt {

    struct toolbar {
        tgui::Panel::Ptr wrapper;
        Clock clock;

        /// <summary>
        /// Updates the toolbar internal state to reflect the current
        /// simulation state.
        /// </summary>
        /// <param name="ins">The inspector to use for querying data
        /// from the simulation.</param>
        void update(const Inspector& ins);

        /// <summary>
        /// Creates a toolbar.
        /// </summary>
        /// <returns>The created toolbar.</returns>
        static toolbar create();
    };

}

#endif
