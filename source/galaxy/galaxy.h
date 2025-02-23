#ifndef GALAXY_H
#define GALAXY_H

#include "system/system.h"
#include "generation/galaxy_generation_info.h"

#include "../utils/time.h"

class GalaxyObj;

/**
 * @brief Static container for managing all GalaxyObjects in the simulation
 */
class Galaxy {
public:
    void generate(const GalaxyGenerationInfo& gen);

    const std::vector<Vec2> systems() const;
private:
    std::vector<Vec2> m_systems;
};

#endif
