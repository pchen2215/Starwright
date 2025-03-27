#include "body_data.h"

double BodyData::radius() const {
    return m_radius;
}

void BodyData::set_radius(double radius) {
    m_radius = radius;
    m_surface_area = 4 * std::numbers::pi * std::pow(m_radius, 2);
    m_volume = 4 * std::numbers::pi * std::pow(m_radius, 3) / 3;
}

double BodyData::surface_area() const {
    return m_surface_area;
}

double BodyData::volume() const {
    return m_volume;
}
