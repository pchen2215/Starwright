#ifndef ORBIT_H
#define ORBIT_H

#include "../time.h"

#include <utility>

class GalaxyObject;

/**
 * @brief This class handles orbital math and translating orbital position to galaxy position
 */
class Orbit {
public:
	std::pair<double, double> orb_to_gal_pos(double orb_pos) const;
	std::pair<double, double> Orbit::orb_to_gal_pos(double orb_pos, std::pair<double, double> anchor_pos) const;
	std::pair<double, double> future_gal_pos(double orb_pos, const Time& interval) const;
	double future_orb_pos(double orb_pos, const Time& interval) const;
private:
	GalaxyObject* anchor_;
	std::pair<double, double> offset_; // Taxicab path from anchor to barycenter
	double distance_; // Distance of orbit from barycenter
	double orbital_speed_; // Degrees traversed per mintute of revolution
};

#endif