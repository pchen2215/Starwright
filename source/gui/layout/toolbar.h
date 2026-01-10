#ifndef __GUI_LAYOUT_TOOLBAR_H
#define __GUI_LAYOUT_TOOLBAR_H

// Higher-level headers
#include "gui/updatable/clock.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

// Forward declarations
namespace gui { class binder; }
class Game;

namespace gui::lyt {

    class Toolbar {
        friend class binder;
    public:
        // Constants
        static constexpr int HEIGHT = 65;

        // Toolbar wrapper
        tgui::Panel::Ptr wrapper;

        /// <summary>
        /// Creates the toolbar.
        /// </summary>
        void create();

        /// <summary>
        /// Updates the toolbar state to reflect the current game and
        /// simulation state.
        /// </summary>
        /// <param name="game">The game.</param>
        /// <param name="ins">The inspector to use for querying data
        /// from the simulation.</param>
        void update(const Game& game, const Inspector& ins);

    private:
        Clock _clock;
    };

}

#endif
