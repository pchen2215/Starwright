#include "galaxy_object.h"
#include "galaxy.h"

// ================================================================================================
// CLASS GALAXYOJBECT DEFINITION

GalaxyObject::GalaxyObject():
	id_(0), anchor_(nullptr), position_(), relative_pos_(), trajectory_(nullptr) {
	Galaxy().add_object(*this);
}
GalaxyObject::~GalaxyObject() { if (Galaxy().has_object(*this)) Galaxy().remove_object(*this); }

GalaxyObject* GalaxyObject::anchor() { return anchor_; }
const GalaxyObject* GalaxyObject::anchor() const { return anchor_; }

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

void GalaxyObject::advance() {
	// advance along current trajectory
	if (trajectory_ != nullptr) {
		trajectory_->advance();
	} else position_ = anchor_->position_ + relative_pos_;
	// advance all dependent objects
	for (GalaxyObject* satellite : satellites_) {
		satellite->advance();
	}
}
Vec2 GalaxyObject::future_position(const Time& interval) const {
	//if (anchor_ == nullptr || interval.minutes() == 0) {
		return position_;
	//} else return trajectory_->future_gal_pos(interval);
}

// ================================================================================================
