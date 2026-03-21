#ifndef __GUI_LAYOUT_TOOLBAR_H
#define __GUI_LAYOUT_TOOLBAR_H

// =======================================================================================

#include "gui/updatable.h"
#include "gui/widgets/custom.h"
#include "gui/widgets/special/clock.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui { class binder; }

namespace gui::widget {

// =======================================================================================
// toolbar CLASS DEFINITION
// =======================================================================================

    class toolbar: public custom<tgui::Group>, public updatable {
    public: // ===================================================================
        // PUBLIC MEMBERS

        friend class binder;

        // Height of the toolbar in logical pixels
        static constexpr int HEIGHT = 65;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the toolbar.
        /// </summary>
        void init() {
            // Create base
            _base = tgui::Panel::create();
            _base->setAutoLayout(tgui::AutoLayout::Top);
            _base->setHeight(HEIGHT);
            _base->getRenderer()->setPadding({ 0, 0, 0, 4 });

            // Create right layout
            auto layout = tgui::GrowHorizontalLayout::create();
            layout->setAutoLayout(tgui::AutoLayout::Right);
            layout->setHeight("100%");
            layout->getRenderer()->setSpaceBetweenWidgets(2);
            _base->add(layout);

            // Create clock
            _clock.init();
            layout->add(_clock);
        }

        // =======================================================================
        // STATE MANAGEMENT

        /// <summary>
        /// Updates the widget to the current game and simulation state.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="v">The data view of the simulation.</param>
        void update(const game& g, const sim::view& v) final {
            _clock.update(g, v);
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        widget::clock _clock;

    };

}

// =======================================================================================
#endif
