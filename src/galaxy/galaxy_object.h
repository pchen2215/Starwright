#ifndef GALAXY_OBJECT_H
#define GALAXY_OBJECT_H

#include "orbit.h"
#include "../utils/location.h"
#include "../utils/time.h"

/**
 * @brief This class handles position management of objects in the galaxy, including
 * stars, planets, and ships/space stations. 
 */
class GalaxyObject: public Location {
public: // ========================================================================================
	GalaxyObject();

	GalaxyObject* anchor();
	const GalaxyObject* anchor() const;
	const std::pair<double, double>& position() const;
	double x_pos() const;
	double y_pos() const;
	Orbit& orbit();
	const Orbit& orbit() const;

	void set_anchor(GalaxyObject* new_anchor);
	void add_satellite(GalaxyObject& new_satellite);
	void remove_satellite(GalaxyObject& satellite);
	void set_x_pos(double new_x);
	void set_y_pos(double new_y);

	void revolve(const Time& interval = Time(1));
	std::pair<double, double> future_position(const Time& interval) const;
private: // =======================================================================================
	GalaxyObject* anchor_;
	std::unordered_set<GalaxyObject*> satellites_;
	std::pair<double, double> position_;
	Orbit orbit_;
}; // =============================================================================================

#endif
