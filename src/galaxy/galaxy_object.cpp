#include "galaxy_object.h"
#include "galaxy.h"

GalaxyObject::GalaxyObject():
	id_(0), anchor_(nullptr), position_(), relative_pos_(), orbit_(*this) {
	Galaxy().add_object(*this);
}
GalaxyObject::~GalaxyObject() { if (Galaxy().has_object(*this)) Galaxy().remove_object(*this); }

GalaxyObject* GalaxyObject::anchor() { return anchor_; }
const GalaxyObject* GalaxyObject::anchor() const { return anchor_; }
size_t GalaxyObject::num_satellites() const { return satellites_.size(); }
const Vec2& GalaxyObject::position() const { return position_; }
long double GalaxyObject::x_pos() const { return position_.x; }
long double GalaxyObject::y_pos() const { return position_.y; }
Orbit& GalaxyObject::orbit() { return orbit_; }
const Orbit& GalaxyObject::orbit() const { return orbit_; }

void GalaxyObject::set_anchor(GalaxyObject* new_anchor) {
	if (anchor_ != nullptr) anchor_->remove_satellite(*this);
	anchor_ = new_anchor;
	if (anchor_ != nullptr) anchor_->add_satellite(*this);
}
void GalaxyObject::add_satellite(GalaxyObject& new_satellite) {
	satellites_.push_back(&new_satellite);
	if (new_satellite.anchor_ != this) new_satellite.anchor_ = this;
}
void GalaxyObject::remove_satellite(GalaxyObject& satellite) {
	for (size_t i = 0; i < num_satellites(); i++) {
		if (satellites_[i] == &satellite) {
			satellites_[i] = satellites_.back();
			satellites_.pop_back();
		}
	}
	if (satellite.anchor_ == this) satellite.anchor_ = nullptr;

}
void GalaxyObject::set_x_pos(long double new_x) { position_.x = new_x; }
void GalaxyObject::set_y_pos(long double new_y) { position_.y = new_y; }

void GalaxyObject::advance(const Time& interval) {
	orbit_.advance(interval);
	relative_pos_ = orbit_.calc_rel_pos();
	position_ = anchor_->position() + relative_pos_;
	for (GalaxyObject* satellite: satellites_) {
		satellite->advance(interval);
	}
}
Vec2 GalaxyObject::future_position(const Time& interval) const {
	if (anchor_ == nullptr || interval.minutes() == 0) {
		return position_;
	} else return orbit_.future_gal_pos(interval);
}
