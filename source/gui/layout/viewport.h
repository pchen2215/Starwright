#ifndef __GUI_VIEWPORT_H
#define __GUI_VIEWPORT_H

// Higher-level headers
#include "common/math/rect.h"
#include "common/math/vec2.h"
#include "gfx/gfx.h"
#include "gui/theme.h"

// External headers
#include <functional>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <TGUI/TGUI.hpp>
#include <TGUI/Backend/SDL-Renderer.hpp>

// Forward declarations
namespace ev { class Dispatcher; }
namespace gui { class binder; }
class Inspector;

namespace gui::lyt {

    class Viewport {
        friend class binder;
    public:
        // TGUI widgets
        tgui::Panel::Ptr base;
        tgui::Label::Ptr scale_label_top;
        tgui::Label::Ptr scale_label_bot;

        // Construction
        Viewport();

        /// <summary>
        /// Creates the viewport.
        /// </summary>
        /// <param name="th">The theme to use.</param>
        void create(const theme& th);

        /// <summary>
        /// Adds all subscribers to the event dispatcher.
        /// </summary>
        /// <param name="dispatcher">The dispatcher.</param>
        void subscribe_events(ev::Dispatcher& dispatcher);

        /// <summary>
        /// Passes an SDL event to the viewport.
        /// </summary>
        /// <param name="e">The SDL event.</param>
        /// <returns>true if the event was completely consumed by the
        /// viewport, else false.</returns>
        bool handle_event(const SDL_Event& e);

        /// <summary>
        /// Updates the viewport internal state to reflect the current
        /// simulation state.
        /// </summary>
        /// <param name="ins">The inspector to use for querying data
        /// from the simulation.</param>
        void update(const Inspector& ins);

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
        /// Checks if the viewport is currently locked on an object.
        /// </summary>
        /// <returns>true if the viewport is locked, else false.</returns>
        bool locked() const;

        /// <summary>
        /// Locks the the viewport to follow a simulation object.
        /// </summary>
        /// <param name="id">The ID of the object.</param>
        void lock_on(id_t id);

        /// <summary>
        /// Unlocks the viewport from a simulation object, if it is locked.
        /// </summary>
        void lock_off();

        /// <summary>
        /// Retrieves the bounds of the viewport on the map.
        /// </summary>
        /// <returns>The bounds of the viewport.</returns>
        rect bounds() const;

        /// <summary>
        /// Sets the bounds of the viewport on the map.
        /// </summary>
        /// <param name="bounds">The bounds of the viewport.</param>
        void set_bounds(rect bounds);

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
        /// Retrieves the zoom scaling of the viewport in AU per pixel.
        /// </summary>
        /// <returns>The zoom scaling in AU per pixel.</returns>
        double zoom_scaling() const;

        /// <summary>
        /// Attempts to set the zoom scaling factor. Since the scaling
        /// levels are discrete, the level will be set to the closest level
        /// to the requested scaling value.
        /// </summary>
        /// <param name="sc">The requested scaling factor.</param>
        void set_zoom_scaling(double sc);

        /// <summary>
        /// Sets the zoom level. The viewport bounds will be adjusted
        /// while preserving the center point on the map.
        /// </summary>
        /// <param name="zoom">The new zoom level.</param>
        void set_zoom(int32 z);

        /// <summary>
        /// Zooms the viewport by a certain percentage. The viewport bounds
        /// will be adjusted while preserving the center point on the map.
        /// </summary>
        /// <param name="z">The number of levels to zoom.</param>
        void zoom_in(int32 z);

        /// <summary>
        /// Zooms the viewport by a certain percentage. The viewport bounds
        /// will be adjusted while preserving the provided point on the map,
        /// i.e. the return value of to_map(pt) is preserved before and
        /// after the zoom.
        /// </summary>
        /// <param name="z">The number of levels to zoom.</param>
        /// <param name="pt">The point on screen to preserve.</param>
        void zoom_into(int32 z, vec2 pt);

    private:
        const theme* _theme;
        id_t _locked;
        rect _bounds;

        // Zoom functionality
        std::vector<double> _zoom_levels;
        int32 _zoom;

        // Drag functionality
        uint8 _dragging;
        vec2 _drag_down;
        vec2 _drag_curr;

        // TEMP
        static constexpr uint8 DRAG_NONE = -1;
        static constexpr uint8 DRAG_LEFT = SDL_BUTTON_LEFT;
        static constexpr uint8 DRAG_MID = SDL_BUTTON_MIDDLE;
        static constexpr uint8 DRAG_CAMERA_PAN_TYPE = DRAG_MID;
        static constexpr uint8 DRAG_BOX_SELECT_TYPE = DRAG_LEFT;
        // TEMP

        /// <summary>
        /// dpkg contains all data required by the viewport to render a map
        /// object and its associated label.
        /// </summary>
        struct dpkg {
            id_t id = ID_NULL;
            float size = 0;
            std::string label; // REVISIT: possibly use std::string_view here instead
            vec2 pos;
        };

        // Display buffers
        std::vector<dpkg> _to_display;
        std::vector<ellipse> _to_display_orbits;
        std::unordered_map<id_t, tgui::Label::Ptr> _labels;
        std::unordered_set<id_t> _active_labels;

        /// <summary>
        /// Reconstructs the bounding box with the current screen dimensions
        /// and zoom level. This function is used as a callback whenever the
        /// viewport size changes.
        /// </summary>
        void rebuild_bounds();
    };

}

#endif
