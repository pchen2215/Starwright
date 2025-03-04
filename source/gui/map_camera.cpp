#include "map_camera.h"

MapCamera::MapCamera(SDL_Window* window, const Vec2& position, long double scaling):
    m_window(window), m_position(position), m_scaling(scaling) {
    update();
}

void MapCamera::update() {
    SDL_GetWindowSize(m_window, &m_window_x, &m_window_y);
    m_aspect_ratio = (float)m_window_x / m_window_y;
    update_bbox();
}

const Vec2& MapCamera::position() const {
    return m_position;
}
void MapCamera::set_position(const Vec2& position) {
    m_position = position;
    update_bbox();
}
void MapCamera::move_x(long double x) {
    m_position.x += x;
    update_bbox();
}
void MapCamera::move_y(long double y) {
    m_position.y += y;
    update_bbox();
}

void MapCamera::set_scaling(long double scaling) {
    m_scaling = std::clamp(scaling, (long double)DBL_EPSILON, (long double)DBL_MAX);
    update_bbox();
}
void MapCamera::zoom(float zoom) {
    set_scaling(m_scaling * zoom);
}
void MapCamera::zoom(float zoom, const Vec2& camera_position) {

}

Vec2 MapCamera::get_galaxy_position(const Vec2& coordinates) const {
    Vec2 offset = (coordinates - Vec2(m_window_x / 2.0, m_window_y / 2.0)) * m_scaling;
    return m_position + offset;
}
Vec2 MapCamera::get_screen_position(const Vec2& coordinates) const {
    Vec2 offset = (coordinates - m_position) / m_scaling;
    return Vec2(m_window_x / 2.0, m_window_y / 2.0) + offset;
}

bool MapCamera::in_view(const Vec2& coordinates) const {
    return m_bbox.contains(coordinates);
}

void MapCamera::update_bbox() {
    Vec2 offset(m_window_x / 2.0, -m_window_y / 2.0);
    offset *= m_scaling;
    m_bbox.set_top_left(m_position - offset);
    m_bbox.set_bottom_right(m_position + offset);
}
