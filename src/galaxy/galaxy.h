#ifndef GALAXY_H
#define GALAXY_H

#include "galaxy_object.h"
#include "../utils/time.h"

#include <vector>

/**
 * @brief Container for managing all GalaxyObjects in the simulation
 */
class Galaxy {
public:
	GalaxyObject& origin();
	const GalaxyObject& origin() const;
	bool has_object(const GalaxyObject& gal_obj) const;
	size_t num_objects() const;

	void advance(const Time& interval = Time(1));

	void add_object(GalaxyObject& new_gal_obj);
	void remove_object(const GalaxyObject& gal_obj);

	void clear();
private:
	static GalaxyObject origin_;
	static std::vector<GalaxyObject*> galaxy_objects_;
	void threaded_advance(size_t begin, size_t end, const Time& interval);
};

#endif
