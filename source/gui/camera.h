#ifndef __GUI_CAMERA_H
#define __GUI_CAMERA_H

#include "common/math/rect.h"

namespace gui {

// ================================================================================================
// gui::camera CLASS DEFINITION

    class camera {
    public: // ==========================================================================

        camera():
            _zval(1.0) { }

        // ==============================================================================

        void set_pos(const mat::vec2d pos) { _pos = pos; }

        void shift(const mat::vec2d offset) { _pos += offset; }
        void shift(const f64 dx, const f64 dy) { shift({ dx, dy }); }

        // Returns the AU per pixel used by the map
        f32 zoom_val() const { return _zval; }

        // Sets the AU per pixel used by the map
        void set_zoom_val(const f32 val) {
            _zval = std::clamp(val, 1e-8f, 200000.f);
        }

        // ==============================================================================
        // WORLD-SCREEN COORDINATE TRANSLATION
        
        // Produces the camera bounds for the specified pixel dimensions
        mat::rectd bounds(const mat::vec2f dim) const {
            assert(dim.x >= 0 && dim.y >= 0);
            mat::vec2d offset = mat::vec2_cast<f64>(dim) / 2;
            offset *= _zval;
            return mat::rectd(_pos + offset, _pos - offset);
        }

        // Converts a distance from screen to world units
        f64 screen_to_world(const f32 dist) const {
            return dist * _zval;
        }

        // Converts coordinates from screen to world space given the pixel dimensions
        mat::vec2d screen_to_world(const mat::vec2f pt, const mat::vec2f dim) const {
            const mat::vec2d tl = bounds(dim).tl();
            mat::vec2d offset = { pt.x, -pt.y };
            offset *= _zval;
            return tl + offset;
        }

        // Converts a distance from world to screen units
        f32 world_to_screen(const f64 dist) const {
            return dist / _zval;
        }

        // Converts coordinates from world to screen space given the pixel dimensions
        mat::vec2f world_to_screen(const mat::vec2d pt, const mat::vec2f dim) const {
            const mat::vec2d tl = bounds(dim).tl();
            mat::vec2d offset = pt - tl;
            offset.y = -offset.y;
            return mat::vec2_cast<f32>(offset) / _zval;
        }

    private: // =========================================================================

        mat::vec2d _pos;
        f32 _zval; // AU per pixel

    };

// ================================================================================================
// UTILITY FUNCTIONS

    inline void zoom_at(camera& c, const mat::vec2f pt, const mat::vec2f dim, const f32 zval) {
        const mat::vec2d anchor = c.screen_to_world(pt, dim);
        c.set_zoom_val(zval);
        c.shift(anchor - c.screen_to_world(pt, dim));
    }

}

#endif
