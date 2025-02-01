#ifndef GALAXY_OBJECT_H
#define GALAXY_OBJECT_H

#include "../utils/time.h"
#include "../utils/vec2.h"

class Trajectory;

struct GalaxyObjectName {
	std::string proper;
	std::string designation;
};

/**
 * @brief This class handles position management of objects in the galaxy, including
 * stars, planets, and ships/space stations. 
 */
class GalaxyObject {
	friend class Galaxy;
public: // ========================================================================================
	GalaxyObject();
	~GalaxyObject();

	inline const std::string& name() const { return name_.proper; }

	inline void set_trajectory(Trajectory* new_trajectory) { trajectory_ = new_trajectory; }

	inline const Vec2& position() const { return position_; }
	inline void set_position(const Vec2& new_position) { position_ = new_position; }
	inline void set_relative_pos(const Vec2& new_position) { relative_pos_ = new_position; }

	GalaxyObject* anchor();
	const GalaxyObject* anchor() const;
	inline size_t num_satellites() const { return satellites_.size(); }

	void set_anchor(GalaxyObject* new_anchor);
	void add_satellite(GalaxyObject& new_satellite);
	void remove_satellite(GalaxyObject& satellite);
	
	virtual void advance();
	Vec2 future_position(const Time& interval) const;
private: // =======================================================================================
	size_t id_;
	GalaxyObjectName name_;
	GalaxyObject* anchor_;
	std::vector<GalaxyObject*> satellites_;
	
	Vec2 position_;
	Vec2 relative_pos_;
	Trajectory* trajectory_;
}; // =============================================================================================

#endif
