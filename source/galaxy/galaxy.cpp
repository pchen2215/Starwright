#include "galaxy.h"

#include "system/system_obj.h"
#include "generation/galaxy_generation_info.h"

#include <random>

long double randf() {
    return ((long double)rand() / (long double)RAND_MAX);
}

void Galaxy::generate(const GalaxyGenerationInfo& gen) {
    srand(1);

    int spinal_stars = gen.num_stars * gen.spinal_star_ratio;
    for (int i = 0; i < gen.num_stars; i++) {
        // Generate distance from core
        long double distance = pow(randf(), gen.core_density);

        // Generate angle from x-axis
        long double angle = randf() * 2 * std::numbers::pi;

        // Manipulate into arm position
        if (i < spinal_stars) {
            long double arm_random_offset = gen.arm_random_offset;

            // Concentrate stars along arm spines
            if (i < spinal_stars / 2) {
                arm_random_offset /= 2.0L;
            }

            long double arm_offset = randf() * gen.arm_random_offset;
            arm_offset -= arm_random_offset / 2.0L;
            arm_offset *= 1.0L / distance;

            long double squared_arm_offset = pow(arm_offset, 2.0L);
            if (arm_offset < 0) {
                squared_arm_offset = -squared_arm_offset;
            }
            arm_offset = squared_arm_offset;

            long double rotation = distance * gen.rotation;
            angle = (int)(angle / gen.arm_separation_distance) * gen.arm_separation_distance + arm_offset + rotation;
        }

        // Convert to cartesian and add random offset
        long double x_pos = cosl(angle) * distance;
        long double y_pos = sinl(angle) * distance;
        x_pos += randf() * gen.random_offset;
        y_pos += randf() * gen.random_offset;

        // Check galaxy spin
        if (gen.spin == CLOCKWISE) {
            x_pos = -x_pos;
        }

        // Add empty system at position
        m_systems.push_back(Vec2(x_pos * gen.radius, y_pos * gen.radius));
    }
}

const std::vector<Vec2> Galaxy::systems() const {
    return m_systems;
}