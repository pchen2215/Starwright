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

GalaxyGenerator::GalaxyGenerator():
    m_num_stars(10000), m_radius(5000.0L), m_spin(CLOCKWISE) {
    generate_density_waves();
}

Galaxy* GalaxyGenerator::generate() const {
    // Create Galaxy object
    Galaxy* galaxy = new Galaxy;

    // Build predefined systems
    for (const SystemGenerator& system_generator : m_predefined) {
        galaxy->add_system(*system_generator.generate());
    }

    // Generate candidate coordinates using density wave method
    std::vector<Vec2> candidates;
    long double max_distance = 0.0;
    for (const Ellipse& wave : m_density_waves) {
        // Generate points for each wave
        for (int i = 0; i < wave.semi_minor; i++) {
            // Choose random point along wave
            long double angle = randf() * 2 * std::numbers::pi;
            long double x = wave.semi_major * cosl(angle);
            long double y = wave.semi_minor * sinl(angle);
            candidates.emplace_back(Vec2(x * cosl(wave.angle) - y * sinl(wave.angle),
                                    x * sinl(wave.angle) + y * cosl(wave.angle)));
            // Update distance to farthest candidate if necessary
            max_distance = std::max(max_distance, candidates.back().distance_to(Vec2(0, 0)));
        }
    }

    // Adjust candidates to desired radius and apply random offset
    long double adjustment_factor = m_radius / max_distance;
    long double max_offset = 100.0; // The maximum distance from original position in light-years
    for (Vec2& pt : candidates) {
        pt *= adjustment_factor;
        long double offset_distance = randf() * max_offset;
        long double offset_angle = randf() * 2 * std::numbers::pi;
        pt += Vec2(offset_distance * cosl(offset_angle), offset_distance * sinl(offset_angle));
    }

    // Generate systems at final candidate locations
    for (const Vec2& candidate : candidates) {
        System* new_system = SystemGenerator().generate();
        new_system->set_position(candidate);
        galaxy->add_system(*new_system);
    }

    return galaxy;
}

void GalaxyGenerator::generate_density_waves() {
    m_density_waves.clear();

    // Settings
    const int num_waves = 200;
    const long double per_wave_rotation = 0.1L;
    const long double per_wave_expansion = 1.025L;
    const long double minor_arm_waves = num_waves * 0.985L;

    // Create waves
    m_density_waves.emplace_back(Ellipse(Vec2(), 5, 4, std::numbers::pi / 2));
    for (int i = 1; i < num_waves; i++) {
        // Create major spirals
        Ellipse new_wave = m_density_waves.back();
        new_wave.angle = i * per_wave_rotation;
        new_wave.semi_major *= per_wave_expansion;
        new_wave.semi_minor *= per_wave_expansion;
        // Generate minor spirals
        m_density_waves.push_back(new_wave);
        if (i < minor_arm_waves) {
            new_wave.angle += std::numbers::pi / 2;
            m_density_waves.push_back(new_wave);
        }
    }

    // Account for galaxy spin
    if (m_spin == CLOCKWISE) for (Ellipse& wave : m_density_waves) {
        wave.angle = -wave.angle;
    }
}
