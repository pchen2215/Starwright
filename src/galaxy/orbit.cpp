#include "orbit.h"
#include "galaxy_object.h"
#include "../utils/time.h"
#include <numbers>

Orbit::Orbit(const GalaxyObject& orbiter):
	orbiter_(orbiter), offset_(std::pair<double, double>(0.0, 0.0)), distance_(0.0), orbital_speed_(0.0), angular_position_(0.0) { }

std::pair<double, double> Orbit::barycenter() const {
	return barycenter(orbiter_.anchor()->position());
}

void Orbit::set_offset(double x_offset, double y_offset) { 
	offset_.first = x_offset, offset_.second = y_offset; 
}
void Orbit::set_offset(const std::pair<double, double>& offset) { 
	set_offset(offset.first, offset.second); 
}
void Orbit::set_distance(double distance) { distance_ = distance; }
void Orbit::set_orbital_speed(double orbital_speed) { orbital_speed_ = orbital_speed; }

void Orbit::revolve(const Time& interval) { angular_position_ = future_angular_pos(interval); }

std::pair<double, double> Orbit::calc_gal_pos() const {
	return calc_gal_pos(barycenter(), angular_position_);
}
std::pair<double, double> Orbit::future_gal_pos(const Time& interval) const {
	if (orbiter_.anchor() == nullptr) return orbiter_.position();
	std::pair<double, double> pos = barycenter(orbiter_.anchor()->future_position(interval));
	return calc_gal_pos(barycenter(orbiter_.anchor()->future_position(interval)), future_angular_pos(interval));
}

std::pair<double, double> Orbit::barycenter(std::pair<double, double> anchor_pos) const {
	anchor_pos.first += offset_.first;
	anchor_pos.second += offset_.second;
	return anchor_pos;
}
std::pair<double, double> Orbit::calc_gal_pos(std::pair<double, double> barycenter, double angular_pos) const {
	barycenter.first += distance_ * cos(angular_pos);
	barycenter.second += distance_ * sin(angular_pos);
	return barycenter;
}
double Orbit::future_angular_pos(const Time& interval) const {
	return fmod(angular_position_ + (interval.minutes() * orbital_speed_), 2 * acos(-1));
}
