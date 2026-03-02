#ifndef __GUI_LAYOUT_DOCKPANEL_H
#define __GUI_LAYOUT_DOCKPANEL_H

// =======================================================================================

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::lyt {

// =======================================================================================
// dockpanel CLASS DEFINITION
// =======================================================================================

    class dockpanel {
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

            // Create panel
            _panel = tgui::Panel::create();
            _panel->getRenderer()->setBorders(1);
            _base->add(_panel);

            // Create container for docked windows
            _docked = tgui::TabContainer::create();
            _panel->add(_docked);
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

        // =======================================================================
        // ACCESS OPERATORS

        // Dereference operator
        tgui::Group& operator*() {
            return *_base;
        }

        // Dereference operator
        const tgui::Group& operator*() const {
            return *_base;
        }

        // Arrow operator
        tgui::Group* operator->() {
            return _base.get();
        }

        // Arrow operator
        const tgui::Group* operator->() const {
            return _base.get();
        }

        // =======================================================================
        // TYPE CAST OPERATORS

        // tgui::Widget::Ptr cast operator
        operator tgui::Widget::Ptr() const {
            return _base;
        }

        // tgui::Group::Ptr cast operator
        operator tgui::Group::Ptr() const {
            return _base;
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        tgui::Group::Ptr _base;
        tgui::Panel::Ptr _panel;
        tgui::TabContainer::Ptr _docked;

    };

}

// =======================================================================================
#endif
