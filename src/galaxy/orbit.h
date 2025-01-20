#ifndef ORBIT_H
#define ORBIT_H

#include "../utils/vec2.h"

class GalaxyObject;
class Time;

/**
 * @brief This class handles orbital math and translating orbital position to galaxy position
 */
class Orbit {
public: // ========================================================================================
	Orbit(const GalaxyObject& orbiter);

	Vec2 barycenter() const;

	void set_offset(long double x_off, long double y_off);
	void set_offset(const Vec2& offset);
	void set_distance(long double distance);
	void set_orbital_speed(double orbital_speed);

	void advance(const Time& interval);

	Vec2 calc_gal_pos() const;
	Vec2 future_gal_pos(const Time& interval) const;
	Vec2 calc_rel_pos() const;
private: // =======================================================================================
	const GalaxyObject& orbiter_; // Object that is undertaking this orbit
	Vec2 offset_; // Taxicab path from anchor to barycenter
	long double distance_; // Distance of orbit from barycenter
	double orbital_speed_; // Radians traversed per mintute of revolution
	double angular_position_; // Angular position of the orbiter relative to positive x-axis

	Vec2 calc_gal_pos(const Vec2& barycenter, double angular_pos) const;
	double future_angular_pos(const Time& interval) const;
}; // =============================================================================================

#endif
