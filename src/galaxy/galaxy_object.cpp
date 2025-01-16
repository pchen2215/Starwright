#include "galaxy_object.h"

const GalaxyPosition& GalaxyObject::position() const { return gal_pos_; }
double GalaxyObject::x_pos() const { return gal_pos_.first; }
double GalaxyObject::y_pos() const { return gal_pos_.second; }

void GalaxyObject::revolve(const Time& interval) {
	orb_pos_ = orbit_.future_orb_pos(orb_pos_, interval);
	gal_pos_ = orbit_.orb_to_gal_pos(orb_pos_);
	for (GalaxyObject* satellite : satellites_) {
		satellite->revolve(interval);
	}
}
GalaxyPosition GalaxyObject::future_position(const Time& interval) const {
	return orbit_.future_gal_pos(orb_pos_, interval);
}