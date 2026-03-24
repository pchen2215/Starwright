#ifndef __GUI_WIDGET_MMC_H
#define __GUI_WIDGET_MMC_H

// =======================================================================================

#include "custom.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::theme { class data; }

namespace gui::widget {

// =======================================================================================
// mmc CLASS DEFINITION
// =======================================================================================

    /// <summary>
    /// gui::widget::mmc implemnts a group of buttons meant for use as
    /// minimize-maximize-close controls on a window.
    /// </summary>
    class mmc: public custom<tgui::HorizontalLayout> {
    public: // ===================================================================
        // PUBLIC MEMBERS

        // Constants
        static constexpr f32 BUTTON_WIDTH = 50;

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Initializes the window buttons.
        /// </summary>
        /// <param name="th">The theme.</param>
        /// <param name="min">true to have a minimize button, else false.</param>
        /// <param name="max">true to have a maximize button, else false.</param>
        /// <param name="close">true to have a close button, else false.</param>
        void init(const theme::data& th, const bool min, const bool max,
                  const bool close);

        // =======================================================================
        // CALLBACKS

        /// <summary>
        /// Manually triggers callbacks for the minimize button.
        /// </summary>
        void trigger_minimize() {
            _minimize->onPress.emit(_minimize.get(), _minimize->getText());
        }

        /// <summary>
        /// Manually triggers callbacks for the maximize button.
        /// </summary>
        void trigger_maximize() {
            _maximize->onPress.emit(_maximize.get(), _maximize->getText());
        }

        /// <summary>
        /// Manually triggers callbacks for the close button.
        /// </summary>
        void trigger_close() {
            _close->onPress.emit(_close.get(), _close->getText());
        }

        /// <summary>
        /// Sets the callback for the minimize button.
        /// </summary>
        /// <param name="f">The function.</param>
        /// <param name="...args">The arguments.</param>
        template <typename Func, typename... Args>
        void on_minimize(const Func& f, Args&&... args) {
            _minimize->onPress(f, std::forward<Args>(args)...);
        }

        /// <summary>
        /// Sets the callback for the maximize button.
        /// </summary>
        /// <param name="f">The function.</param>
        /// <param name="...args">The arguments.</param>
        template <typename Func, typename... Args>
        void on_maximize(const Func& f, Args&&... args) {
            _maximize->onPress(f, std::forward<Args>(args)...);
        }

        /// <summary>
        /// Sets the callback for the close button.
        /// </summary>
        /// <param name="f">The function.</param>
        /// <param name="...args">The arguments.</param>
        template <typename Func, typename... Args>
        void on_close(const Func& f, Args&&... args) {
            _close->onPress(f, std::forward<Args>(args)...);
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        tgui::Button::Ptr _minimize;
        tgui::Button::Ptr _maximize;
        tgui::Button::Ptr _close;

    };

}

// =======================================================================================
#endif
