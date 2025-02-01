#ifndef ORBIT_H
#define ORBIT_H

#include "trajectory.h"

#include "../../utils/vec2.h"

class GalaxyObject;
class Time;

/**
 * @brief This class handles orbital math and translating orbital position to galaxy position
 */
class Orbit: public Trajectory {
public: // ========================================================================================
	inline Orbit(GalaxyObject& object): Trajectory(object),
		m_offset(), m_radius(0.0), m_angular(0.0) { }

	Vec2 barycenter() const;

	void set_offset(long double x_off, long double y_off);
	void set_offset(const Vec2& offset);
	void set_radius(long double radius);
	void set_speed(double speed);

	void advance();
	Vec2 future_pos(const Time& interval) const;
private: // =======================================================================================
	Vec2 m_offset; // Taxicab path from anchor to barycenter
	long double m_radius; // Distance of orbit from barycenter
	double m_angular; // Angular position of the orbiter relative to positive x-axis

	Vec2 calc_gal_pos(const Vec2& barycenter, double angular_pos) const;
	double future_angular_pos(const Time& interval) const;
}; // =============================================================================================

#endif
