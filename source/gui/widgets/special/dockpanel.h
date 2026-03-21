#ifndef __GUI_LAYOUT_DOCKPANEL_H
#define __GUI_LAYOUT_DOCKPANEL_H

// =======================================================================================

#include "gui/widgets/custom.h"
#include "gui/widgets/tabpanels.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::widget {

// =======================================================================================
// dockpanel CLASS DEFINITION
// =======================================================================================

    class dockpanel: public widget::custom<tgui::Group> {
    public: // ===================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the dockpanel.
        /// </summary>
        /// <param name="side">Which side of the GUI the dockpanel should
        /// occupy.</param>
        void init(const tgui::AutoLayout side) {
            // Create base
            _base = tgui::Panel::create();
            _base->setWidth("25%");
            set_side(side);

            // Create tabpanels
            _tpanels.init();
            _tpanels.set_size("100%");
            _tpanels.set_tabs_height(20);
            _tpanels.set_borders({ 1, 0, 1, 1 });
            _base->add(_tpanels);
        }

        // =======================================================================
        // MODIFIERS

        /// <summary>
        /// Sets which side of the GUI the dockpanel occupies.
        /// </summary>
        /// <param name="side">The side.</param>
        void set_side(const tgui::AutoLayout side) {
            assert(side == tgui::AutoLayout::Left
                   || side == tgui::AutoLayout::Right);
            _base->setAutoLayout(side);
            auto r = _base->getRenderer();
            if (side == tgui::AutoLayout::Left) {
                r->setPadding({ 0, 0, 5, 0 });
            } else r->setPadding({ 5, 0, 0, 0});
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        widget::tabpanels _tpanels;

    };

}

// =======================================================================================
#endif
