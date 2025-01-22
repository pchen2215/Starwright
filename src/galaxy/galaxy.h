#ifndef GALAXY_H
#define GALAXY_H

#include "galaxy_object.h"
#include "../utils/time.h"

/**
 * @brief Static container for managing all GalaxyObjects in the simulation
 */
class Galaxy {
public:
	GalaxyObject& origin();
	const GalaxyObject& origin() const;
	bool has_object(const GalaxyObject& gal_obj) const;
	size_t num_objects() const;

	void advance(const Time& interval = Time(MINUTES_PER_ORBIT_ADVANCE));

	void add_object(GalaxyObject& new_gal_obj);
	void remove_object(const GalaxyObject& gal_obj);

	void clear();

	void add_top_obj(GalaxyObject* new_obj) { top_level_objects_.push_back(new_obj); }
private:
	static GalaxyObject origin_;
	static std::vector<GalaxyObject*> galaxy_objects_;
	static std::vector<GalaxyObject*> top_level_objects_;
	void threaded_advance(size_t begin, size_t end, const Time& interval);
};

#endif
