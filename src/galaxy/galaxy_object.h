#ifndef GALAXY_OBJECT_H
#define GALAXY_OBJECT_H

#include "orbit.h"
#include "../utils/location.h"
#include "../utils/time.h"

typedef std::pair<double, double> GalaxyPosition;
typedef double OrbitalPosition;

/**
 * @brief This class handles position management of objects in the galaxy, including
 * stars, planets, and ships/space stations. 
 */
class GalaxyObject: public Location {
public:
	const GalaxyPosition& position() const;
	double x_pos() const;
	double y_pos() const;

	void revolve(const Time& interval);
	GalaxyPosition future_position(const Time& interval) const;
private:
	std::vector<GalaxyObject*> satellites_;
	GalaxyPosition gal_pos_;
	OrbitalPosition orb_pos_;
	Orbit orbit_;
};

#endif