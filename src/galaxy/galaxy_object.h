#ifndef GALAXY_OBJECT_H
#define GALAXY_OBJECT_H

#include "orbit.h"
#include "../utils/location.h"
#include "../utils/time.h"
#include "../utils/vec2.h"

/**
 * @brief This class handles position management of objects in the galaxy, including
 * stars, planets, and ships/space stations. 
 */
class GalaxyObject: public Location {
	friend class Galaxy;
public: // ========================================================================================
	GalaxyObject();
	~GalaxyObject();

	inline const std::string& name() const { return name_; }

	GalaxyObject* anchor();
	const GalaxyObject* anchor() const;
	size_t num_satellites() const;
	const Vec2& position() const;
	long double x_pos() const;
	long double y_pos() const;
	Orbit& orbit();
	const Orbit& orbit() const;

	void set_anchor(GalaxyObject* new_anchor);
	void add_satellite(GalaxyObject& new_satellite);
	void remove_satellite(GalaxyObject& satellite);
	void set_x_pos(long double new_x);
	void set_y_pos(long double new_y);
	
	void advance();
	Vec2 future_position(const Time& interval) const;
private: // =======================================================================================
	size_t id_;
	std::string name_;
	GalaxyObject* anchor_;
	std::vector<GalaxyObject*> satellites_;
	Vec2 position_;
	Vec2 relative_pos_;
	Orbit orbit_;
}; // =============================================================================================

#endif
