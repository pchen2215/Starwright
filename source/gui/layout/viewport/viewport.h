#ifndef __GUI_VIEWPORT_H
#define __GUI_VIEWPORT_H

// Lower-level headers
#include "display_info.h"

// Higher-level headers
#include "common/math/aabb.h"
#include "common/math/vec2.h"
#include "gfx/gfx.h"
#include "gui/theme.h"

// External headers
#include <functional>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

namespace gui {
    namespace lyt {

        class Viewport {
        public:
            tgui::Panel::Ptr base;
            tgui::Label::Ptr scale_label_top;
            tgui::Label::Ptr scale_label_bot;

            // Construction
            Viewport();

            /// <summary>
            /// Creates the viewport.
            /// </summary>
            /// <param name="th">The theme to use.</param>
            void create(theme th);

            /// <summary>
            /// Binds the callback for fetching objects to display through
            /// the viewport.
            /// </summary>
            /// <param name="func">The function. It should accept an AABB
            /// and return a vector of objects to display in the viewport.</param>
            void bind(std::function<std::vector<display_info>&(AABB)> func);

            /// <summary>
            /// Displays the map through the viewport.
            /// </summary>
            /// <param name="r">The renderer to use.</param>
            void display(gfx::renderer r);

            /// <summary>
            /// Converts a point on screen in logical pixels to
            /// the corresponding point on the map.
            /// </summary>
            /// <param name="pt">The point on screen.</param>
            /// <returns>The corresponding point on the map.</returns>
            vec2 to_map(vec2 pt) const;

            /// <summary>
            /// Converts a point on the map to the corresponding
            /// point on screen in logical pixels.
            /// </summary>
            /// <param name="pt">The point on the map.</param>
            /// <returns>The corresponding point on screen.</returns>
            vec2 to_screen(vec2 pt) const;

            /// <summary>
            /// Retrieves the bounds of the viewport on the map.
            /// </summary>
            /// <returns>The bounds of the viewport.</returns>
            const AABB& bounds() const;

            /// <summary>
            /// Sets the bounds of the viewport on the map.
            /// </summary>
            /// <param name="bounds">The bounds of the viewport.</param>
            void set_bounds(const AABB& bounds);

            /// <summary>
            /// Sets the center of the viewport to the provided map coordinates.
            /// The current zoom level will be preserved.
            /// </summary>
            /// <param name="pt">The map coordinates to center the viewport on.</param>
            void set_center(vec2 pt);

            /// <summary>
            /// Shifts the viewport through the map.
            /// </summary>
            /// <param name="x">The x-value of the shift.</param>
            /// <param name="y">The y-value of the shift.</param>
            void shift(double x, double y);

            /// <summary>
            /// Shifts the viewport through the map.
            /// </summary>
            /// <param name="val">The value of the shift.</param>
            void shift(vec2 val);

            /// <summary>
            /// Retrieves the zoom level of the viewport in AU per pixel.
            /// </summary>
            /// <returns>The zoom level in AU per pixel.</returns>
            double zoom() const;

            /// <summary>
            /// Sets the zoom level. The viewport bounds will be adjusted
            /// while preserving the center point on the map.
            /// </summary>
            /// <param name="zoom">The new zoom level.</param>
            void set_zoom(double z);

            /// <summary>
            /// Zooms the viewport by a certain percentage. The viewport bounds
            /// will be adjusted while preserving the center point on the map.
            /// </summary>
            /// <param name="z">The percentage to zoom.</param>
            void zoom_in(double z);

            /// <summary>
            /// Zooms the viewport by a certain percentage. The viewport bounds
            /// will be adjusted while preserving the provided point on the map,
            /// i.e. the return value of to_map(pt) is preserved before and
            /// after the zoom.
            /// </summary>
            /// <param name="z">The percentage to zoom.</param>
            /// <param name="pt">The point on screen to preserve.</param>
            void zoom_into(double z, vec2 pt);

        private:
            theme _theme;
            AABB _bounds;
            double _zoom;

            // Utility members for display functionality
            std::function<std::vector<display_info>&(AABB)> _fetch_for_display;
            std::unordered_map<id_t, tgui::Label::Ptr> _labels;
            std::unordered_set<id_t> _displayed;

            /// <summary>
            /// Reconstructs the bounding box with the current screen dimensions
            /// and zoom level. This function is used as a callback whenever the
            /// viewport size changes.
            /// </summary>
            void rebuild_bounds();
        };

    }
}

#endif
