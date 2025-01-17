#include "galaxy_object.h"

GalaxyObject::GalaxyObject():
	anchor_(nullptr), position_(std::pair<double, double>(0.0, 0.0)), orbit_(Orbit(*this)) { }

GalaxyObject* GalaxyObject::anchor() { return anchor_; }
const GalaxyObject* GalaxyObject::anchor() const { return anchor_; }
const std::pair<double, double>& GalaxyObject::position() const { return position_; }
double GalaxyObject::x_pos() const { return position_.first; }
double GalaxyObject::y_pos() const { return position_.second; }
Orbit& GalaxyObject::orbit() { return orbit_; }
const Orbit& GalaxyObject::orbit() const { return orbit_; }

void GalaxyObject::set_anchor(GalaxyObject* new_anchor) {
	if (anchor_ != nullptr) anchor_->satellites_.erase(this);
	anchor_ = new_anchor;
	if (anchor_ != nullptr) anchor_->satellites_.insert(this);
}
void GalaxyObject::add_satellite(GalaxyObject& new_satellite) {
	satellites_.insert(&new_satellite);
	if (new_satellite.anchor_ != this) new_satellite.anchor_ = this;
}
void GalaxyObject::remove_satellite(GalaxyObject& satellite) {
	satellites_.erase(&satellite);
	if (satellite.anchor_ == this) satellite.anchor_ = nullptr;

}
void GalaxyObject::set_x_pos(double new_x) { position_.first = new_x; }
void GalaxyObject::set_y_pos(double new_y) { position_.second = new_y; }

void GalaxyObject::revolve(const Time& interval) {
	if (anchor_ != nullptr) {
		orbit_.revolve(interval);
		position_ = orbit_.calc_gal_pos();
	}
	for (GalaxyObject* satellite : satellites_) {
		satellite->revolve(interval);
	}
}
std::pair<double, double> GalaxyObject::future_position(const Time& interval) const {
	if (anchor_ == nullptr || interval.minutes() == 0) {
		return position_;
	} else return orbit_.future_gal_pos(interval);
}
