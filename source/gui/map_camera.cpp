#include "map_camera.h"

#define SCALING_MIN (long double)1.0e-6
#define SCALING_MAX (long double)DBL_MAX

MapCamera::MapCamera(SDL_Window* window, const Vec2& position, long double scaling):
    m_window(window), m_position(position), m_lockon(nullptr), m_scaling(scaling) {
    update();
}

void MapCamera::update() {
    SDL_GetWindowSize(m_window, &m_window_x, &m_window_y);
    m_aspect_ratio = (float)m_window_x / m_window_y;
    if (m_lockon != nullptr) {
        m_position = m_lockon->position();
    }
    update_bbox();
}

const Vec2& MapCamera::position() const {
    return m_position;
}

void MapCamera::set_position(const Vec2& position) {
    m_position = position;
    update_bbox();
}

void MapCamera::shift(const Vec2& offset) {
    m_position += offset;
}

void MapCamera::cursor_shift(const Vec2& cursor_position_old, const Vec2& cursor_position_new) {
    Vec2 offset = cursor_position_old - cursor_position_new;
    set_position(m_position + offset);
}

const MapObject* MapCamera::lockon() const {
    return m_lockon;
}

void MapCamera::set_lockon(const MapObject* lockon) {
    m_lockon = lockon;
}

long double MapCamera::scaling() const {
    return m_scaling;
}

void MapCamera::set_scaling(long double scaling) {
    m_scaling = std::clamp(scaling, SCALING_MIN, SCALING_MAX);
    update_bbox();
}

void MapCamera::zoom(float zoom) {
    set_scaling(m_scaling * zoom);
}

void MapCamera::cursor_zoom(float zoom, const Vec2& cursor_position) {
    Vec2 offset = get_galaxy_position(cursor_position);
    set_scaling(m_scaling * zoom);
    offset -= get_galaxy_position(cursor_position);
    set_position(m_position + offset);
}

Vec2 MapCamera::get_galaxy_position(const Vec2& coordinates) const {
    Vec2 offset = (coordinates - Vec2(m_window_x / 2.0, m_window_y / 2.0)) * m_scaling;
    return m_position + offset;
}

Vec2 MapCamera::get_screen_position(const Vec2& coordinates) const {
    Vec2 offset = (coordinates - m_position) / m_scaling;
    return Vec2(m_window_x / 2.0, m_window_y / 2.0) + offset;
}

double MapCamera::get_screen_distance(double distance) const {
    return distance / m_scaling;
}

double MapCamera::get_galaxy_distance(double distance) const {
    return distance * m_scaling;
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
