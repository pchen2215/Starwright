#include "camera.h"

// Defines
#define WINDOW_W _window.width_logical()
#define WINDOW_H _window.height_logical()

// Constants
static constexpr float MIN_ZOOM = 0.000005;
static constexpr float MAX_ZOOM = 10 * units::LY_TO_AU;

Camera::Camera(const GameWindow& window): _window(window), _zoom(0) { }

vec2 Camera::screen_to_galaxy(const vec2& pt) const {
    vec2 offset = pt * _zoom;
    offset.y *= -1;
    return _bbox.get_corner(AABB::quadrant::TL) + offset;
}

vec2 Camera::galaxy_to_screen(const vec2& pt) const {
    vec2 offset = pt - _bbox.get_corner(AABB::quadrant::TL);
    offset /= _zoom;
    offset.y *= -1;
    return offset;
}

const AABB& Camera::bounding_box() const { return _bbox; }

void Camera::set_bounding_box(const AABB& bbox) {
    // Find which axis to use for zoom level change to preserve aspect ratio
    double bbox_aspect_ratio = bbox.width() / bbox.height();
    double screen_aspect_ratio = (double)WINDOW_W / WINDOW_H;
    _zoom = bbox_aspect_ratio > screen_aspect_ratio
            ? bbox.width() / WINDOW_W : bbox.height() / WINDOW_H;

    // Move bounding box center and rebuild
    set_center(bbox.center());
    rebuild_bbox();
}

vec2 Camera::center() const { return _bbox.center(); }
void Camera::set_center(const vec2& pt) { _bbox.shift(pt - _bbox.center()); }
void Camera::shift(double x, double y) { _bbox.shift(x, y); }
void Camera::shift(const vec2& offset) { _bbox.shift(offset); }
float Camera::zoom() const { return _zoom; }

void Camera::set_zoom(float zoom) {
    _zoom = std::clamp(zoom, MIN_ZOOM, MAX_ZOOM);
    rebuild_bbox();
}

void Camera::zoom(float z) { set_zoom(_zoom + _zoom * z); }

void Camera::zoom_preserve_point(float z, const vec2& pt) {
    vec2 offset = screen_to_galaxy(pt);
    zoom(z);
    offset -= screen_to_galaxy(pt);
    _bbox.shift(offset);
}

void Camera::rebuild_bbox() {
    vec2 offset = { (double)WINDOW_W / 2, (double)WINDOW_H / 2 };
    offset *= _zoom;
    _bbox = AABB(_bbox.center() + offset, _bbox.center() - offset);
}
