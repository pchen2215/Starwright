#include "orbit.h"
#include "galaxy_object.h"
#include "../utils/time.h"

std::pair<double, double> Orbit::orb_to_gal_pos(double orb_pos) const {
	return orb_to_gal_pos(orb_pos, anchor_->position());

}
std::pair<double, double> Orbit::orb_to_gal_pos(double orb_pos, std::pair<double, double> anchor_pos) const {
	anchor_pos.first += offset_.first;
	anchor_pos.first += distance_ * std::cos(orb_pos);
	anchor_pos.second += offset_.second;
	anchor_pos.second += distance_ * std::sin(orb_pos);
	return anchor_pos;
}
std::pair<double, double> Orbit::future_gal_pos(double orb_pos, const Time& interval) const {
	return orb_to_gal_pos(future_orb_pos(orb_pos, interval), anchor_->future_position(interval));
}
double Orbit::future_orb_pos(double orb_pos, const Time& interval) const {
	orb_pos += interval.minutes() * orbital_speed_;
	return std::fmod(orb_pos, 360.0);
}
