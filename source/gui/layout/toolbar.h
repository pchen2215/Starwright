#ifndef __GUI_LAYOUT_TOOLBAR_H
#define __GUI_LAYOUT_TOOLBAR_H

// =======================================================================================

#include "gui/updatable/clock.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui { class binder; }

namespace gui::lyt {

// =======================================================================================
// toolbar CLASS DEFINITION
// =======================================================================================

    class toolbar {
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
            {
                _base->setAutoLayout(tgui::AutoLayout::Top);
                _base->setHeight(HEIGHT);
                _base->getRenderer()->setPadding({ 0, 0, 0, 5 });
            }

            // Create right layout
            auto layout_r = tgui::GrowHorizontalLayout::create();
            {
                layout_r->setAutoLayout(tgui::AutoLayout::Right);
                layout_r->setHeight("100%");
                layout_r->getRenderer()->setSpaceBetweenWidgets(2);
                _base->add(layout_r);
            }

            // Create clock
            _clock.create();
            layout_r->add(_clock.wrapper);
        }

        // =======================================================================
        // STATE MANAGEMENT

        /// <summary>
        /// Updates the toolbar state to reflect the current game and
        /// simulation state.
        /// </summary>
        /// <param name="g">The game.</param>
        /// <param name="ins">The inspector to use for querying data from the
        /// simulation.</param>
        void update(const game& g, const Inspector& ins) {
            _clock.update(g, ins);
        }

        // =======================================================================
        // ACCESS OPERATORS

        // Dereference operator
        tgui::Panel& operator*() {
            return *_base;
        }

        // Dereference operator
        const tgui::Panel& operator*() const {
            return *_base;
        }

        // Arrow operator
        tgui::Panel* operator->() {
            return _base.get();
        }

        // Arrow operator
        const tgui::Panel* operator->() const {
            return _base.get();
        }

        // =======================================================================
        // TYPE CAST OPERATORS

        // tgui::Widget::Ptr cast operator
        operator tgui::Widget::Ptr() const {
            return _base;
        }

        // tgui::Panel::Ptr cast operator
        operator tgui::Panel::Ptr() const {
            return _base;
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        tgui::Panel::Ptr _base;
        Clock _clock;

    };

}

// =======================================================================================
#endif
