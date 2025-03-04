#include "galaxy_generator.h"
#include "system_generator.h"
#include "../mapobjects/system.h"
#include "../galaxy/galaxy.h"
#include "../utils/vec2.h"
#include "../utils/random.h"

GalaxyGenerator::GalaxyGenerator():
    m_radius(63240 * 5000), m_spin(CLOCKWISE) {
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
    for (const Ellipse& wave : m_density_waves) {
        // Generate points for each wave
        for (int i = 0; i < wave.semi_minor / 3; i++) {
            // Choose random point along wave
            long double angle = randf() * 2 * std::numbers::pi;
            long double x = wave.semi_major * cosl(angle);
            long double y = wave.semi_minor * sinl(angle);
            candidates.emplace_back(Vec2(x * cosl(wave.angle) - y * sinl(wave.angle),
                                    x * sinl(wave.angle) + y * cosl(wave.angle)));
        }
    }

    // Prune isolated candidates
    long double neighbor_distance = 7.5;
    for (size_t i = 0; i < candidates.size();) {
        // Check for neighbors
        bool has_neighbor = false;
        for (const Vec2& candidate : candidates) {
            if (candidates[i].distance_to(candidate) < neighbor_distance && candidates[i] != candidate) {
                has_neighbor = true;
                break;
            }
        }
        // Prune if there are no neighbors
        if (!has_neighbor) {
            candidates[i] = candidates.back();
            candidates.pop_back();
        // Otherwise move to next index
        } else i++;
    }

    // Apply random offset
    long double max_offset = 25.0;
    for (Vec2& pt : candidates) {
        pt.x += (randf() - 0.5L) * max_offset;
        pt.y += (randf() - 0.5L) * max_offset;
    }

    // Find farthest remaining candidate
    long double max_distance = 0.0;
    for (const Vec2& candidate : candidates) {
        // Update distance to farthest candidate if necessary
        max_distance = std::max(max_distance, candidate.distance_to(Vec2(0, 0)));
    }

    // Adjust galaxy to desired radius
    long double adjustment_factor = m_radius / max_distance;
    for (Vec2& pt : candidates) {
        pt *= adjustment_factor;
    }

    // Prune candidates closer than 63240 AU
    for (size_t i = 0; i < candidates.size(); i++) {
        for (size_t j = i + 1; j < candidates.size(); j++) {
            if (candidates[i].distance_to(candidates[j]) < 63240.0) {
                candidates[j--] = candidates.back();
                candidates.pop_back();
            }
        }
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
