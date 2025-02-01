#ifndef SYSTEM_H
#define SYSTEM_H

#include "../utils/vec2.h"
#include "galaxy_object.h"
#include "motion/orbit.h"

class System: public GalaxyObject {
public:
	void advance();
private:
	std::vector<GalaxyObject*> members_;
	Vec2 barycenter_;
};

#endif
