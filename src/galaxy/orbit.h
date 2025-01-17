#ifndef ORBIT_H
#define ORBIT_H

class GalaxyObject;
class Time;

/**
 * @brief This class handles orbital math and translating orbital position to galaxy position
 */
class Orbit {
public: // ========================================================================================
	Orbit(const GalaxyObject& orbiter);

	std::pair<double, double> barycenter() const;

	void set_offset(double x_offset, double y_offset);
	void set_offset(const std::pair<double, double>& offset);
	void set_distance(double distance);
	void set_orbital_speed(double orbital_speed);

	void revolve(const Time& interval);

	std::pair<double, double> calc_gal_pos() const;
	std::pair<double, double> future_gal_pos(const Time& interval) const;
private: // =======================================================================================
	const GalaxyObject& orbiter_; // Object that is undertaking this orbit
	std::pair<double, double> offset_; // Taxicab path from anchor to barycenter
	double distance_; // Distance of orbit from barycenter
	double orbital_speed_; // Radians traversed per mintute of revolution
	double angular_position_; // Angular position of the orbiter relative to positive x-axis

	std::pair<double, double> barycenter(std::pair<double, double> anchor_pos) const;
	std::pair<double, double> calc_gal_pos(std::pair<double, double> barycenter, double angular_pos) const;
	double future_angular_pos(const Time& interval) const;
}; // =============================================================================================

#endif
