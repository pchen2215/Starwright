#ifndef __GUI_WINDOW_BUTTONS_H
#define __GUI_WINDOW_BUTTONS_H

// =======================================================================================

#include "custom.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::theme { class data; }

namespace gui::widget {

// =======================================================================================
// window_buttons CLASS DEFINITION
// =======================================================================================

    class window_buttons: public custom<tgui::HorizontalLayout> {
    public: // ===================================================================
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
        template <typename Func>
        void on_minimize(const Func& f) {
            _minimize->onPress(f);
        }

        /// <summary>
        /// Sets the callback for the maximize button.
        /// </summary>
        /// <param name="f">The function.</param>
        template <typename Func>
        void on_maximize(const Func& f) {
            _maximize->onPress(f);
        }

        /// <summary>
        /// Sets the callback for the close button.
        /// </summary>
        /// <param name="f">The function.</param>
        template <typename Func>
        void on_close(const Func& f) {
            _close->onPress(f);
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
