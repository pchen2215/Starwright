#include "galaxy_generator.h"
#include "system_generator.h"
#include "../mapobjects/system.h"
#include "../galaxy/galaxy.h"
#include "../utils/vec2.h"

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

long double randf() {
    return ((long double)rand() / (long double)RAND_MAX);
}

GalaxyGenerator::GalaxyGenerator() {
    m_num_stars = 7500;
    m_num_arms = 4;
    m_spin = CLOCKWISE;
    m_spinal_star_ratio = 0.8f;
    m_radius = 50000.0L;
    m_random_offset = 0.075L;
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

    // Determine number of systems to generate along galaxy arms
    int spinal_stars = m_num_stars * m_spinal_star_ratio;

    // Generate random systems
    for (int i = 0; i < m_num_stars; i++) {
        // Generate random polar position
        long double distance = pow(randf(), m_core_density);
        long double angle = randf() * 2 * std::numbers::pi;

        // Manipulate into arm position
        if (i < spinal_stars) {
            long double arm_random_offset = m_arm_random_offset;

            // Concentrate stars along arm spines
            if (i < spinal_stars / 2) {
                arm_random_offset /= 2.0L;
            }

            long double arm_offset = randf() * m_arm_random_offset;
            arm_offset -= arm_random_offset / 2.0L;
            arm_offset *= 1.0L / distance;

            long double squared_arm_offset = pow(arm_offset, 2.0L);
            if (arm_offset < 0) {
                squared_arm_offset = -squared_arm_offset;
            }
            arm_offset = squared_arm_offset;

            long double rotation = distance * m_rotation;
            angle = (int)(angle / m_arm_separation_distance) * m_arm_separation_distance + arm_offset + rotation;
        }

        // Convert to cartesian
        Vec2 pos(distance * cosl(angle), distance * sinl(angle));
        assert(distance <= 1.0L);
        // Apply random offset
        long double final_offset_x = randf() - 0.5L;
        long double final_offset_y = randf() - 0.5L;
        if (i < spinal_stars / 3) {
            final_offset_x /= (1.0L + 5.0L * distance);
            final_offset_y /= (1.0L + 5.0L * distance);
        }
        pos.x += final_offset_x * m_random_offset;
        pos.y += final_offset_y * m_random_offset;
        // Expand to full scale
        pos.x *= m_radius;
        pos.y *= m_radius;

        // Scramble stars in galactic core region
        if (vec2::distance(Vec2(0.0L, 0.0L), pos) <= m_radius / 10.0L) {
            angle = randf() * 2 * std::numbers::pi;
            pos.x = distance * cosl(angle) * m_radius;
            pos.y = distance * sinl(angle) * m_radius;
        // Scramble some stars nearby galactic core
        } else if (vec2::distance(Vec2(0.0L, 0.0L), pos) <= m_radius / 9.0L) {
            if (randf() < 0.5L) {
                angle = randf() * 2 * std::numbers::pi;
                pos.x = distance * cosl(angle) * m_radius;
                pos.y = distance * sinl(angle) * m_radius;
            }
        } else if (vec2::distance(Vec2(0.0L, 0.0L), pos) <= m_radius / 8.0L) {
            if (randf() < 0.25L) {
                angle = randf() * 2 * std::numbers::pi;
                pos.x = distance * cosl(angle) * m_radius;
                pos.y = distance * sinl(angle) * m_radius;
            }
        }
        // Account for spin direction
        if (m_spin == CLOCKWISE) {
            pos.x = -pos.x;
        }

        // Choose system type
        SystemGenerator system_generator;
        // Generate system
        System* new_system = system_generator.generate();
        new_system->set_position(pos);

        // Discard system if its gravity well overlaps with an existing system
        bool discard = false;
        for (System* existing : galaxy->m_systems) {
            long double acceptable_dist = existing->gravity_well() + new_system->gravity_well();
            long double actual_dist = vec2::distance(existing->position(), new_system->position());
            if (actual_dist > acceptable_dist) {
                continue;
            } else {
                discard = true;
                break;
            }
        }

        // Finalize new system status
        if (discard) {
            delete new_system;
            i--;
        } else galaxy->add_system(*new_system);
    }
    return galaxy;
}