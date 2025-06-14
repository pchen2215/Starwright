#include "galaxy.h"
#include "utils/random.h"
#include "utils/units.h"

std::vector<vec2> generate::make_galaxy(double radius, const std::vector<ellipse>& density_waves,
                                        const std::vector<vec2>& predefined) {
    // Settings
    constexpr double NEIGHBOR_DISTANCE = 7.5;
    constexpr double MIN_SEPARATION = 1 * units::LY_TO_AU;
    constexpr double MAX_OFFSET = 25.0;
    constexpr double EXTRA_STARS_FACTOR = 0.75;

    // Generate candidate coordinates using density wave method
    std::vector<vec2> candidates;
    for (const ellipse& wave: density_waves) {
        // Generate points for each wave
        for (int i = 0; i < wave.semi_minor / 3; i++) {
            // Choose random point along wave
            double angle = randf() * 2 * std::numbers::pi;
            double x = wave.semi_major * cos(angle);
            double y = wave.semi_minor * sin(angle);
            candidates.emplace_back(x * cos(wave.angle) - y * sin(wave.angle),
                                    x * sin(wave.angle) + y * cos(wave.angle));
        }
    }
    
    // Add extra stars
    size_t size = candidates.size();
    for (size_t i = 0; i < size; i++) {
        if (randf() > EXTRA_STARS_FACTOR) { continue; }
        double x_offset = (2 * NEIGHBOR_DISTANCE) - (4 * NEIGHBOR_DISTANCE * randf());
        double y_offset = (2 * NEIGHBOR_DISTANCE) - (4 * NEIGHBOR_DISTANCE * randf());
        candidates.emplace_back(candidates[i].x + x_offset, candidates[i].y + y_offset);
    }

    // Prune isolated candidates
    for (size_t i = 0; i < candidates.size();) {
        // Check candidate positions for neighbors
        bool has_neighbor = false;
        for (const vec2& candidate: candidates) {
            if (vec2::distance(candidates[i], candidate) < NEIGHBOR_DISTANCE
                && candidates[i] != candidate) {
                has_neighbor = true;
                break;
            }
        }

        // Check predefined positions for neighbors
        if (!has_neighbor) for (const vec2& predef: predefined) {
            if (vec2::distance(candidates[i], predef) < NEIGHBOR_DISTANCE
                && candidates[i] != predef) {
                has_neighbor = true;
                break;
            }
        }

        // Prune if there are no neighbors
        if (!has_neighbor) {
            candidates[i] = candidates.back();
            candidates.pop_back();
        } else i++;
    }
    
    // Apply random offset
    for (vec2& pt: candidates) {
        pt.x += (randf() - 0.5) * MAX_OFFSET;
        pt.y += (randf() - 0.5) * MAX_OFFSET;
    }

    // Find farthest remaining candidate
    double max_distance = 0.0;
    for (const vec2& candidate: candidates) {
        // Update distance to farthest candidate if necessary
        max_distance = std::max(max_distance, candidate.magnitude());
    }

    // Adjust galaxy to desired radius
    double adjustment_factor = radius / max_distance;
    for (vec2& pt: candidates) { pt *= adjustment_factor; }

    // Prune candidates closer than 1 LY to predefined systems
    for (const vec2& predef: predefined) for (size_t i = 0; i < candidates.size(); i++) {
        // Swap-and-pop if distance is less than minimum separation distance
        if (vec2::distance(predef, candidates[i]) < MIN_SEPARATION) {
            candidates[i--] = candidates.back();
            candidates.pop_back();
        }
    }

    // Prune candidates closer than 1 light year to another candidate
    for (size_t i = 0; i < candidates.size(); i++) {
        for (size_t j = i + 1; j < candidates.size(); j++) {
            // Swap-and-pop if distance is less than minimum separation distance
            if (vec2::distance(candidates[i], candidates[j]) < MIN_SEPARATION) {
                candidates[j--] = candidates.back();
                candidates.pop_back();
            }
        }
    }

    // Add predefined positions
    candidates.insert(candidates.end(), predefined.begin(), predefined.end());
    return candidates;
}

std::vector<ellipse> generate::make_density_waves(generate::GalaxySpin spin) {
    // Settings
    constexpr int NUM_WAVES = 200;
    constexpr double PER_WAVE_ROTATION = 0.1;
    constexpr double PER_WAVE_EXPANSION = 1.025;
    constexpr double MINOR_ARM_WAVES = NUM_WAVES * 0.9875;

    // Create waves
    std::vector<ellipse> waves;
    waves.emplace_back(ellipse(vec2(), 5, 4, std::numbers::pi / 2));
    for (int i = 1; i < NUM_WAVES; i++) {
        // Create major spirals
        ellipse new_wave = waves.back();
        new_wave.angle = i * PER_WAVE_ROTATION;
        new_wave *= PER_WAVE_EXPANSION;

        // Generate minor spirals
        waves.push_back(new_wave);
        if (i < MINOR_ARM_WAVES) {
            new_wave.angle += std::numbers::pi / 2;
            waves.push_back(new_wave);
        }
    }

    // Account for galaxy spin
    if (spin == COUNTERCLOCKWISE) for (ellipse& wave: waves) { wave.angle *= -1; }
    return waves;
}
