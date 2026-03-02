#ifndef __GUI_LAYOUT_MENUBAR_H
#define __GUI_LAYOUT_MENUBAR_H

// =======================================================================================

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui { class binder; }
namespace gui { class Layout; }
namespace gui::theme { class data; }

namespace gui::lyt {

// =======================================================================================
// menubar CLASS DEFINITION
// =======================================================================================

    class menubar {
    public: // ===================================================================
        // PUBLIC MEMBERS

        friend class binder;
        friend class Layout;

        // Height of the menubar in logical pixels
        static constexpr i32 HEIGHT = 20;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the menubar.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        void init(const theme::data& th);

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
        tgui::MenuBar::Ptr _menus;
        tgui::Button::Ptr _minimize_button;
        tgui::Button::Ptr _maximize_button;
        tgui::Button::Ptr _exit_button;

    };

}

// =======================================================================================
#endif
