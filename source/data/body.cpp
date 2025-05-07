#include "body.h"

Body::Body(const std::string& name, double radius):
    m_name(name) {
    set_radius(radius);
}

Name& Body::name() {
    return m_name;
}

const Name& Body::name() const {
    return m_name;
}

double Body::radius() const {
    return m_radius;
}

void Body::set_radius(double radius) {
    m_radius = radius;
    m_surface_area = 4 * std::numbers::pi * std::pow(m_radius, 2);
    m_volume = 4 * std::numbers::pi * std::pow(m_radius, 3) / 3;
}

double Body::surface_area() const {
    return m_surface_area;
}

double Body::volume() const {
    return m_volume;
}
