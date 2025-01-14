#ifndef LOCATION_H
#define LOCATION_H

#include "defines.h"
#include <string>
#include <unordered_set>

class Location {
public: // ========================================================================================
	const std::string& name() const;
	void set_name(const std::string& new_name);

	Location* parent_location();
	const Location* parent_location() const;
	void set_parent_location(Location* new_parent_location);

	bool has_sublocation(Location& sublocation) const;
	void add_sublocation(Location& new_sublocation);
	void remove_sublocation(Location& sublocation);
	void clear_sublocations();
private: // =======================================================================================
	std::string name_;
	Location* parent_location_ = nullptr;
	std::unordered_set<Location*> sublocations_;
}; // =============================================================================================

#endif