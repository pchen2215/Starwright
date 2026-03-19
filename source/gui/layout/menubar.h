#ifndef __GUI_LAYOUT_MENUBAR_H
#define __GUI_LAYOUT_MENUBAR_H

// =======================================================================================

#include "gui/widgets/custom.h"
#include "gui/widgets/mmc.h"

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

    class menubar: public widget::custom<tgui::Group> {
    public: // ===================================================================
        // PUBLIC MEMBERS

        friend class binder;
        friend class Layout;

        // Height of the menubar in logical pixels
        static constexpr f32 HEIGHT = 20;
        static constexpr f32 BUTTONS_WIDTH = 3 * widget::mmc::BUTTON_WIDTH;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the menubar.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        void init(const theme::data& th);

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        tgui::MenuBar::Ptr _menus;
        widget::mmc _mmc;

    };

}

// =======================================================================================
#endif
