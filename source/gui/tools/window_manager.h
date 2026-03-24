#ifndef __GUI_WINDOW_MANAGER_H
#define __GUI_WINDOW_MANAGER_H

// =======================================================================================

#include "gui/widgets/subwindow.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui::theme { class data; }
namespace sys::evt { class router; }

namespace gui {

// =======================================================================================
// window_manager CLASS DEFINITION
// =======================================================================================

    class window_manager {
    private: // ==================================================================
        // PRIVATE MEMBERS

        struct window_data {
            exl::vec2f pos;
        };

    public: // ===================================================================
        // CONSTRUCTORS AND DESTRUCTOR

        // Default constructor
        window_manager():
            _dragging(nullptr) { }

        // Delete copy constructor
        window_manager(const window_manager&) = delete;

        // Delete move constructor
        window_manager(window_manager&&) = delete;

        // Destructor
        ~window_manager();

        // =======================================================================
        // INITIALIZATION

        /// <summary>
        /// Makes all necessary subscriptions to the event router.
        /// </summary>
        /// <param name="rt">The router.</param>
        void subscribe_to_router(sys::evt::router& rt);

        // =======================================================================
        // WINDOW MANAGEMENT

        /// <summary>
        /// Creates and initializes a blank window. The window manager has
        /// lifetime responsibility over the subwindow.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        /// <returns>A pointer to the created window.</returns>
        widget::subwindow* create(const theme::data& th);

        /// <summary>
        /// Repositions managed windows after the main window is resized.
        /// </summary>
        /// <param name="size">The new size of the main window.</param>
        void reposition_windows(const tgui::Vector2f size) {
            const auto [w, h] = size;
            for (auto& win: _windows) {
                const auto [x, y] = win.second.pos;
                win.first->_base->setPosition(x * w, y * h);
            }
        }

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        std::unordered_map<widget::subwindow*, window_data> _windows;
        widget::subwindow* _dragging;
        tgui::Vector2f _drag_offset;

    };

}

// =======================================================================================
#endif
