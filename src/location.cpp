#include "location.h"

// ================================================================================================
// CLASS LOCATION IMPLEMENTATION

const std::string& Location::name() const { return name_; }
void Location::set_name(const std::string& new_name) { name_ = new_name; }

Location* Location::parent_location() { return parent_location_; }
const Location* Location::parent_location() const { return parent_location_; }
void Location::set_parent_location(Location* new_parent_location) {
	if (parent_location_ != nullptr) parent_location_->remove_sublocation(*this);
	parent_location_ = new_parent_location;
	if (parent_location_ != nullptr) parent_location_->add_sublocation(*this);
}

bool Location::has_sublocation(Location& sublocation) const {
	return sublocations_.find(&sublocation) != sublocations_.end(); 
}
void Location::add_sublocation(Location& new_sublocation) { 
	sublocations_.insert(&new_sublocation);
	new_sublocation.parent_location_ = this;
}
void Location::remove_sublocation(Location& sublocation) {
	sublocations_.erase(&sublocation);
	sublocation.parent_location_ = nullptr;
}
void Location::clear_sublocations() {
	std::unordered_set<Location*>::iterator it = sublocations_.begin();
	while (it != sublocations_.end()) (*it++)->parent_location_ = nullptr;
	sublocations_.clear();
}

// ================================================================================================