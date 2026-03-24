#ifndef __GUI_LAYOUT_MENUBAR_H
#define __GUI_LAYOUT_MENUBAR_H

// =======================================================================================

#include "gui/widgets/custom.h"
#include "gui/widgets/mmc.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::theme { class data; }

namespace gui::widget {

// =======================================================================================
// menubar CLASS DEFINITION
// =======================================================================================

    class menubar: public widget::custom<tgui::Group> {
    public: // ===================================================================
        // PUBLIC MEMBERS

        // Constants
        static constexpr f32 HEIGHT = 20;
        static constexpr f32 BUTTONS_WIDTH = 3 * widget::mmc::BUTTON_WIDTH;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the menubar.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        void init(const theme::data& th);

        // =======================================================================
        // MMC CALLBACKS

        /// <summary>
        /// Manually triggers callbacks for the minimize button.
        /// </summary>
        void trigger_minimize() {
            _mmc.trigger_minimize();
        }

        /// <summary>
        /// Manually triggers callbacks for the maximize button.
        /// </summary>
        void trigger_maximize() {
            _mmc.trigger_maximize();
        }

        /// <summary>
        /// Manually triggers callbacks for the close button.
        /// </summary>
        void trigger_close() {
            _mmc.trigger_close();
        }

        /// <summary>
        /// Sets the callback for the minimize button.
        /// </summary>
        /// <param name="f">The function.</param>
        /// <param name="...args">The arguments.</param>
        template <typename Func, typename... Args>
        void on_minimize(const Func& f, Args&&... args) {
            _mmc.on_minimize(f, std::forward<Args>(args)...);
        }

        /// <summary>
        /// Sets the callback for the maximize button.
        /// </summary>
        /// <param name="f">The function.</param>
        /// <param name="...args">The arguments.</param>
        template <typename Func, typename... Args>
        void on_maximize(const Func& f, Args&&... args) {
            _mmc.on_maximize(f, std::forward<Args>(args)...);
        }

        /// <summary>
        /// Sets the callback for the close button.
        /// </summary>
        /// <param name="f">The function.</param>
        /// <param name="...args">The arguments.</param>
        template <typename Func, typename... Args>
        void on_close(const Func& f, Args&&... args) {
            _mmc.on_close(f, std::forward<Args>(args)...);
        }

        // =======================================================================
        // MENU CALLBACKS

        /// <summary>
        /// Sets the callback for a menu item.
        /// </summary>
        /// <param name="menu">The menu.</param>
        /// <param name="item">The item.</param>
        /// <param name="f">The callback.</param>
        template <typename Func>
        void set_callback(const tgui::String& menu, const tgui::String& item,
                          const Func& f) {
            _menus->connectMenuItem(menu, item, f);
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        tgui::MenuBar::Ptr _menus;
        widget::mmc _mmc;

    };

}

// =======================================================================================
#endif
