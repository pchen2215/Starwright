#include "viewport.h"
#include "gui.h"

// TEMP i think this is not DPI aware
constexpr float MIN_ZOOM = 0.000005;
constexpr float MAX_ZOOM = 10 * units::LY_TO_AU;
// TEMP

gui::Viewport::Viewport(): _zoom(1.0), _w_begin(0), _w(0), _h_begin(0), _h(0) { }

vec2 gui::Viewport::to_map(vec2 pt) const {
    // pt -= { _w_begin, _h_begin };
    vec2 offset = pt * _zoom;
    offset.y *= -1;
    return _bbox.get_corner(AABB::quadrant::TL) + offset;
}

vec2 gui::Viewport::to_screen(vec2 pt) const {
    pt -= _bbox.get_corner(AABB::quadrant::TL);
    pt /= _zoom;
    pt.y *= -1;
    // pt += { _w_begin, _h_begin };
    return pt;
}

const AABB& gui::Viewport::bounds() const { return _bbox; }

void gui::Viewport::set_bounds(const AABB& bbox) {
    // Find which axis to use for zoom level change to preserve aspect ratio
    double bbox_aspect_ratio = bbox.width() / bbox.height();
    double screen_aspect_ratio = (double)_w / _h;
    _zoom = bbox_aspect_ratio > screen_aspect_ratio
            ? bbox.width() / _w : bbox.height() / _h;

    // Move bounding box center and rebuild
    set_center(bbox.center());
    rebuild_bounds();
}

void gui::Viewport::set_center(const vec2& pt) { _bbox.shift(pt - _bbox.center()); }
void gui::Viewport::shift(double x, double y) { _bbox.shift(x, y); }
void gui::Viewport::shift(const vec2& offset) { _bbox.shift(offset); }
float gui::Viewport::zoom() const { return _zoom; }

void gui::Viewport::set_zoom(float zoom) {
    _zoom = std::clamp(zoom, MIN_ZOOM, MAX_ZOOM);
    rebuild_bounds();
}

void gui::Viewport::zoom_in(float z) { set_zoom(_zoom + _zoom * z); }

void gui::Viewport::zoom_into(float z, const vec2& pt) {
    vec2 offset = to_map(pt);
    zoom_in(z);
    offset -= to_map(pt);
    _bbox.shift(offset);
}

void gui::Viewport::set_screen_properties(uint16 w_begin, uint16 w,
                                          uint16 h_begin, uint16 h) {
    _w_begin = w_begin;
    _h_begin = h_begin;
    _w = w;
    _h = h;
    rebuild_bounds();
}

void gui::Viewport::rebuild_bounds() {
    vec2 offset = { _w / 2.0, _h / 2.0 };
    offset *= _zoom;
    _bbox = AABB(_bbox.center() + offset, _bbox.center() - offset);
}
