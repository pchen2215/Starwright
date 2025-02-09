#include "location.h"

// ================================================================================================
// CLASS LOCATION DEFINITION

Location::Location(const std::string& name = "NULL LOCATION"):
    m_name(name), parent_location_(nullptr) { }

const std::string& Location::name() const {
    return m_name;
}
void Location::set_name(const std::string& new_name) {
    m_name = new_name;
}

Location* Location::parent_location() {
    return parent_location_;
}
const Location* Location::parent_location() const {
    return parent_location_;
}
void Location::set_parent_location(Location* new_parent_location) {
    if (parent_location_ != nullptr) parent_location_->sublocations_.erase(this);
    parent_location_ = new_parent_location;
    if (parent_location_ != nullptr) parent_location_->sublocations_.insert(this);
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
    for (Location* loc : sublocations_) {
        loc->parent_location_ = nullptr;
    }
    sublocations_.clear();
}

// ================================================================================================
