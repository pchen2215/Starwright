#include "orbit.h"

#include "../../utils/time.h"
#include "../galaxy_object.h"

Vec2 Orbit::barycenter() const { return m_object.anchor()->position() + m_offset; }

void Orbit::set_offset(long double x_off, long double y_off) { m_offset.x = x_off, m_offset.y = y_off; }
void Orbit::set_offset(const Vec2& offset) { m_offset = offset; }
void Orbit::set_radius(long double distance) { m_radius = distance; }
void Orbit::set_speed(double orbital_speed) { m_speed = orbital_speed; }

void Orbit::advance() {
	m_angular += m_speed;
	Vec2 pos_relative = m_offset + Vec2(m_radius * cosl(m_angular), m_radius * sinl(m_angular));
	Vec2 pos_galactic = pos_relative + m_offset;
	m_object.set_relative_pos(pos_relative);
	m_object.set_position(pos_galactic);
}
Vec2 Orbit::future_pos(const Time& interval) const {
	if (m_object.anchor() == nullptr) return m_object.position();
	return calc_gal_pos(m_object.future_position(interval) + m_offset, future_angular_pos(interval));
}

Vec2 Orbit::calc_gal_pos(const Vec2& barycenter, double angular_pos) const {
	return barycenter + Vec2(m_radius * cosl(angular_pos), m_radius * sinl(angular_pos));
}
double Orbit::future_angular_pos(const Time& interval) const {
	return fmod(m_angular + (interval.minutes() * m_speed), 2 * std::numbers::pi);
}
