#ifndef __GUI_MAP_H
#define __GUI_MAP_H

#include "common/math/rect.h"

namespace gui {

// ================================================================================================
// gui::map CLASS DEFINITION

    class map {
    public: // ==========================================================================

        map():
            _zval(1.0) { }

        // ==============================================================================
        // CAMERA OPERATIONS

        // Sets the camera position
        void set_camera(const mat::vec2d pos) { _camera = pos; }

        void shift_camera(const mat::vec2d offset) { _camera += offset; }
        void shift_camera(const f64 dx, const f64 dy) { shift_camera({ dx, dy }); }

        // ==============================================================================
        // ZOOM OPERATIONS

        // Returns the AU per pixel used by the map
        f32 zoom_val() const { return _zval; }

        // Sets the AU per pixel used by the map
        void set_zoom_val(const f32 val) {_zval = val; }

        // ==============================================================================
        // WORLD-SCREEN COORDINATE TRANSLATION
        
        // Produces the camera bounds for the specified pixel dimensions
        mat::rectd bounds(const mat::vec2f dim) const {
            assert(dim.x >= 0 && dim.y >= 0);
            mat::vec2d offset = mat::vec2_cast<f64>(dim) / 2;
            offset *= _zval;
            return mat::rectd(_camera + offset, _camera - offset);
        }

        // Converts coordinates from screen to world space given the pixel dimensions
        mat::vec2d screen_to_world(const mat::vec2f pt, const mat::vec2f dim) const {
            const mat::vec2d tl = bounds(dim).tl();
            const mat::vec2d offset = { pt.x, -pt.y };
            offset *= _zval;
            return tl + offset;
        }

        // Converts coordinates from world to screen space given the pixel dimensions
        mat::vec2f world_to_screen(const mat::vec2d pt, const mat::vec2f dim) const {
            const mat::vec2d tl = bounds(dim).tl();
            mat::vec2d offset = pt - tl;
            offset.y = -offset.y;
            return offset / _zval;
        }

    private: // =========================================================================

        mat::vec2d _camera;
        f32 _zval; // AU per pixel

    };

// ================================================================================================
// UTILITY FUNCTIONS

    void zoom_at(map& m, const mat::vec2f pt, const mat::vec2f dim, const f32 zval) {
        const mat::vec2d anchor = m.screen_to_world(pt, dim);
        m.set_zoom_val(zval);
        m.shift_camera(anchor - m.screen_to_world(pt, dim));
    }

}

#endif
