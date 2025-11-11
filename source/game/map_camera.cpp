#include "map_camera.h"

// TEMP i think this is not DPI aware
constexpr float MIN_ZOOM = 0.000005;
constexpr float MAX_ZOOM = 10 * units::LY_TO_AU;
// TEMP

MapCamera::MapCamera(): _zoom(1.0), _w_screen(0), _h_screen(0) { }

vec2 MapCamera::to_map(const vec2& pt) const {
    vec2 offset = pt * _zoom;
    offset.y *= -1;
    return _bbox.get_corner(AABB::quadrant::TL) + offset;
}

vec2 MapCamera::to_screen(const vec2& pt) const {
    vec2 offset = pt - _bbox.get_corner(AABB::quadrant::TL);
    offset /= _zoom;
    offset.y *= -1;
    return offset;
}

const AABB& MapCamera::bounds() const { return _bbox; }

void MapCamera::set_bounds(const AABB& bbox) {
    // Find which axis to use for zoom level change to preserve aspect ratio
    double bbox_aspect_ratio = bbox.width() / bbox.height();
    double screen_aspect_ratio = (double)_w_screen / _h_screen;
    _zoom = bbox_aspect_ratio > screen_aspect_ratio
            ? bbox.width() / _w_screen : bbox.height() / _h_screen;

    // Move bounding box center and rebuild
    set_center(bbox.center());
    rebuild_bounds();
}

void MapCamera::set_center(const vec2& pt) { _bbox.shift(pt - _bbox.center()); }
void MapCamera::shift(double x, double y) { _bbox.shift(x, y); }
void MapCamera::shift(const vec2& offset) { _bbox.shift(offset); }
float MapCamera::zoom() const { return _zoom; }

void MapCamera::set_zoom(float zoom) {
    _zoom = std::clamp(zoom, MIN_ZOOM, MAX_ZOOM);
    rebuild_bounds();
}

void MapCamera::zoom_in(float z) { set_zoom(_zoom + _zoom * z); }

void MapCamera::zoom_into(float z, const vec2& pt) {
    vec2 offset = to_map(pt);
    zoom_in(z);
    offset -= to_map(pt);
    _bbox.shift(offset);
}

void MapCamera::set_screen_properties(uint16 w, uint16 h) {
    _w_screen = w;
    _h_screen = h;
    rebuild_bounds();
}

void MapCamera::rebuild_bounds() {
    vec2 offset = { _w_screen / 2.0, _h_screen / 2.0 };
    offset *= _zoom;
    _bbox = AABB(_bbox.center() + offset, _bbox.center() - offset);
}
