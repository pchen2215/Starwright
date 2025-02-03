#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include "../../utils/time.h"
#include "../../utils/vec2.h"

class GalaxyObj;

class Trajectory {
public: // ========================================================================================
	inline Trajectory(const GalaxyObj& object):
		c_object(object), m_speed(0.0) { }

	inline void set_speed(double speed)
		{ m_speed = speed; }
	inline virtual Vec2 advance()
		{ return Vec2(); }
	inline virtual Vec2 future_pos(const Time& interval)
		{ return Vec2(); }
protected: // =====================================================================================
	const GalaxyObj& c_object; // object undertaking the motion
	double m_speed; // distance traveled per advancement interval
}; // =============================================================================================

#endif
