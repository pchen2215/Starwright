#ifndef __GUI_SUBWINDOW_H
#define __GUI_SUBWINDOW_H

// Higher-level headers
#include "common/data_structures/slot_map.h"
#include "common/math/vec2.h"
#include "gfx/color.h"

// External headers
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {
    namespace lyt {

        class Subwindow {
            friend class SubwindowManager;
        public:
            tgui::ChildWindow::Ptr base;

            // Construction
            Subwindow() = delete;
            Subwindow(const std::string& title, tgui::Vector2f size,
                      tgui::Vector2f pos, gfx::rgba bg_color);

        private:
            // Position management
            tgui::Vector2f _pos; // position in parent as percentage of parent size
            void set_pos(tgui::Vector2f pos);

            // Collapse management
            float _h; // nonzero value is uncollapsed height, zero when uncollapsed
            void toggle_collapse();

            // Background color
            gfx::rgba _color;
        };

        class SubwindowManager {
        public:
            SubwindowManager() = default;
            ~SubwindowManager();

            /// <summary>
            /// Initializes the subwindow manager.
            /// </summary>
            /// <param name="base">The widget in which to nest
            /// all managed subwindows.</param>
            void initialize(tgui::Container::Ptr base);

            /// <summary>
            /// Adds a subwindow to the manager. The lifetime of the
            /// subwindow object will become the responsibility of
            /// the manager.
            /// </summary>
            /// <param name="sw">The subwindow.</param>
            /// <returns>The ID of the subwindow.</returns>
            uint32 add(Subwindow* sw);

            /// <summary>
            /// Retrieves a subwindow from the manager.
            /// </summary>
            /// <param name="id">The ID of the subwindow.</param>
            /// <returns>A pointer to the subwindow.</returns>
            Subwindow* get(uint32 id);

            /// <summary>
            /// Retrieves a subwindow from the manager.
            /// </summary>
            /// <param name="id">The ID of the subwindow.</param>
            /// <returns>A pointer to the subwindow.</returns>
            const Subwindow* get(uint32 id) const;

            /// <summary>
            /// Removes a subwindow from the GUI and deallocates
            /// it. The ID of the subwindow will be freed and
            /// become available for future subwindows to use.
            /// </summary>
            /// <param name="id"></param>
            void remove(uint32 id);

        private:
            tgui::Container::Ptr _base;
            std::vector<Subwindow*> _windows;

            /// <summary>
            /// Repositions all windows to proper relative position
            /// within the containing widget.
            /// </summary>
            void reposition_windows();
        };

    }
}

#endif
