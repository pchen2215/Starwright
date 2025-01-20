#include "orbit.h"
#include "galaxy_object.h"
#include "../utils/time.h"

Orbit::Orbit(const GalaxyObject& orbiter):
	orbiter_(orbiter), offset_(), distance_(0.0), orbital_speed_(0.0), angular_position_(0.0) { }

Vec2 Orbit::barycenter() const { return orbiter_.anchor()->position() + offset_; }

void Orbit::set_offset(long double x_off, long double y_off) { offset_.x = x_off, offset_.y = y_off; }
void Orbit::set_offset(const Vec2& offset) { offset_ = offset; }
void Orbit::set_distance(long double distance) { distance_ = distance; }
void Orbit::set_orbital_speed(double orbital_speed) { orbital_speed_ = orbital_speed; }

void Orbit::advance(const Time& interval) { angular_position_ = future_angular_pos(interval); }

Vec2 Orbit::calc_gal_pos() const { return calc_gal_pos(barycenter(), angular_position_); }
Vec2 Orbit::future_gal_pos(const Time& interval) const {
	if (orbiter_.anchor() == nullptr) return orbiter_.position();
	return calc_gal_pos(orbiter_.future_position(interval) + offset_, future_angular_pos(interval));
}
Vec2 Orbit::calc_rel_pos() const {
	return offset_ + Vec2(distance_ * cosl(angular_position_), distance_ * sinl(angular_position_));
}

Vec2 Orbit::calc_gal_pos(const Vec2& barycenter, double angular_pos) const {
	return barycenter + Vec2(distance_ * cosl(angular_pos), distance_ * sinl(angular_pos));
}
double Orbit::future_angular_pos(const Time& interval) const {
	return fmod(angular_position_ + (interval.minutes() * orbital_speed_), 2 * std::numbers::pi);
}
