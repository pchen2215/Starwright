#include "map_camera.h"
#include "utils/units.h"

constexpr double MIN_ZOOM = 0.000001; // TODO: find appropriate min
constexpr double MAX_ZOOM = 10 * units::LY_TO_AU;

MapCamera::MapCamera(): _screen_h(0), _screen_v(0), _zoom_level(0.0) { }

vec2 MapCamera::screen_to_galaxy(const vec2& pt) const {
    vec2 offset = pt * _zoom_level;
    offset.y *= -1;
    return _bbox.get_corner(_bbox.TL) + offset;
}

vec2 MapCamera::galaxy_to_screen(const vec2& pt) const {
    vec2 offset = pt - _bbox.get_corner(_bbox.TL);
    offset /= _zoom_level;
    offset.y *= -1;
    return offset;
}

const BoundingBox& MapCamera::bounding_box() const { return _bbox; }

void MapCamera::set_bounding_box(const BoundingBox& bbox) {
    // Find which axis to use for zoom level change to preserve aspect ratio
    double bbox_aspect_ratio = bbox.width() / bbox.height();
    double screen_aspect_ratio = _screen_h / _screen_v;
    _zoom_level = bbox_aspect_ratio > screen_aspect_ratio
                  ? bbox.width() / _screen_h : bbox.height() / _screen_v;

    // Move bounding box center and rebuild
    set_center(bbox.center());
    rebuild_bbox();
}

vec2 MapCamera::center() const { return _bbox.center(); }
void MapCamera::set_center(const vec2& pt) { _bbox.shift(pt - _bbox.center()); }
void MapCamera::shift(double x, double y) { _bbox.shift(x, y); }
void MapCamera::shift(const vec2& offset) { _bbox.shift(offset); }
double MapCamera::zoom_level() const { return _zoom_level; }

void MapCamera::set_zoom_level(double zoom_level) {
    _zoom_level = std::clamp(zoom_level, MIN_ZOOM, MAX_ZOOM);
    rebuild_bbox();
}

void MapCamera::zoom(float z) { set_zoom_level(_zoom_level + _zoom_level * z); }

void MapCamera::zoom_preserve_point(float z, const vec2& pt) {
    vec2 offset = screen_to_galaxy(pt);
    zoom(z);
    offset -= screen_to_galaxy(pt);
    _bbox.shift(offset);
}

void MapCamera::set_screen_dimensions(int width, int height) {
    _screen_h = width;
    _screen_v = height;
    rebuild_bbox();
}

void MapCamera::rebuild_bbox() {
    vec2 offset = { _screen_h / 2.0, _screen_v / 2.0 };
    offset *= _zoom_level;
    _bbox = BoundingBox({ _bbox.center() + offset, _bbox.center() - offset });
}
