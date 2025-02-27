#include "galaxy_generator.h"
#include "system_generator.h"
#include "../mapobjects/system.h"
#include "../galaxy/galaxy.h"
#include "../utils/vec2.h"
#include "../utils/random.h"

/*
PRESET FOR MILKY WAY GALAXY:
    m_num_stars = 8000;
    m_num_arms = 4;
    m_spin = CLOCKWISE;
    m_spinal_star_ratio = 0.8f;
    m_radius = 50000.0L;
    m_random_offset = 0.075L;
    m_core_density = 1.25L;
    m_arm_separation_distance = 2 * std::numbers::pi / m_num_arms;
    m_arm_random_offset = 0.5L;
    m_rotation = 7.5;
*/

GalaxyGenerator::GalaxyGenerator() {
    m_num_stars = 8500;
    m_num_arms = 1;
    m_spin = CLOCKWISE;
    m_spinal_star_ratio = 1.0f;
    m_radius = 50000.0L;
    m_random_offset = 0.000L;
    m_core_density = 1.5L;
    m_arm_separation_distance = 2 * std::numbers::pi / m_num_arms;
    m_arm_random_offset = 0.5L;
    m_rotation = 7.5;
}

Galaxy* GalaxyGenerator::generate() const {
    // Create Galaxy object
    Galaxy* galaxy = new Galaxy;

    // Build predefined systems
    for (const SystemGenerator& system_generator : m_predefined) {
        galaxy->add_system(*system_generator.generate());
    }

    // Build procedural systems
    for (int i = 0; i < m_num_stars; i++) {

        Vec2 pos;
        // Choose system type
        SystemGenerator system_generator;
        // Generate system
        System* new_system = system_generator.generate();
        new_system->set_position(pos);

        // Discard system if its gravity well overlaps with an existing system
        bool discard = false;
        for (System* existing : galaxy->m_systems) {
            long double acceptable = existing->gravity_well() + new_system->gravity_well();
            long double actual = vec2::distance(existing->position(), new_system->position());
            if (actual > acceptable) {
                continue;
            } else {
                discard = true;
                break;
            }
        }

        // Finalize new system status
        if (discard) {
            //delete new_system;
            //i--;
        } else galaxy->add_system(*new_system);
    }
    return galaxy;
}
