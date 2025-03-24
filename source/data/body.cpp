#include "body.h"

uint64_t Body::radius() const {
    return m_radius;
}

void Body::set_radius(uint64_t radius) {
    m_radius = radius;
    m_surface_area = 4 * std::numbers::pi * std::pow(m_radius, 2);
    m_volume = 4 * std::numbers::pi * std::pow(m_radius, 3) / 3;
}

uint64_t Body::surface_area() const {
    return m_surface_area;
}

uint64_t Body::volume() const {
    return m_volume;
}
