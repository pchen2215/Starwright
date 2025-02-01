#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include "../../utils/time.h"
#include "../../utils/vec2.h"

class GalaxyObject;

class Trajectory {
public: // ========================================================================================
	inline Trajectory(GalaxyObject& object):
		m_object(object), m_speed(0.0) { }

	inline double speed() const { return m_speed; }
	inline void set_speed(double speed) { m_speed = speed; }

	inline virtual void advance() { }
	inline virtual Vec2 future_pos(const Time& interval) { return Vec2(0.0, 0.0); }
protected: // =====================================================================================
	GalaxyObject& m_object;
	double m_speed;
}; // =============================================================================================

#endif
