#include "galaxy.h"
#include "common/random/random.h"

std::vector<vec2> generation::create_galaxy(double radius, const std::vector<ellipse>& density_waves,
                                            const std::vector<vec2>& predefined) {
    // Settings
    constexpr double NEIGHBOR_DISTANCE = units::ly_to_au(7.5);
    constexpr double MIN_SEPARATION = units::ly_to_au(2);
    constexpr double MAX_OFFSET = 0.0375;
    constexpr double EXTRA_STARS_FACTOR = 0.25;
    constexpr int RANDOM_EXTRA_STARS = 1000;

    // Generate candidate coordinates using density wave method
    std::vector<vec2> candidates;
    for (const ellipse& wave: density_waves) {
        // Generate points for each wave
        for (int i = 0; i < wave.semi_minor / 2; i++) {
            // Choose random point along wave
            double angle = rng::randf() * 2 * std::numbers::pi;
            double x = wave.semi_major * cos(angle);
            double y = wave.semi_minor * sin(angle);
            candidates.emplace_back(x * cos(wave.theta) - y * sin(wave.theta),
                                    x * sin(wave.theta) + y * cos(wave.theta));
        }
    }

    // Find farthest remaining candidate
    double max_distance = 0.0;
    for (const vec2& candidate: candidates) {
        max_distance = std::max(max_distance, candidate.magnitude());
    }

    // Adjust galaxy to desired radius
    double adjustment_factor = radius / max_distance;
    for (vec2& pt: candidates) { pt *= adjustment_factor; }

    // Apply random offset
    for (vec2& pt: candidates) {
        pt.x += (rng::randf() - 0.5) * MAX_OFFSET * radius;
        pt.y += (rng::randf() - 0.5) * MAX_OFFSET * radius;
    }
    
    // Add extra stars
    size_t size = candidates.size();
    for (size_t i = 0; i < size; i++) {
        // Add close neighbor
        if (rng::chance(EXTRA_STARS_FACTOR)) { continue; }
        double x_offset = (2 * NEIGHBOR_DISTANCE) - (4 * NEIGHBOR_DISTANCE * rng::randf());
        double y_offset = (2 * NEIGHBOR_DISTANCE) - (4 * NEIGHBOR_DISTANCE * rng::randf());
        candidates.emplace_back(candidates[i].x + x_offset, candidates[i].y + y_offset);

        // Add distant neighbor
        if (rng::chance(EXTRA_STARS_FACTOR * 2)) { continue; }
        x_offset = (4 * NEIGHBOR_DISTANCE) - (8 * NEIGHBOR_DISTANCE * rng::randf());
        y_offset = (4 * NEIGHBOR_DISTANCE) - (8 * NEIGHBOR_DISTANCE * rng::randf());
        candidates.emplace_back(candidates[i].x + x_offset, candidates[i].y + y_offset);
        candidates.back().x += (rng::randf() - 0.5) * MAX_OFFSET * radius;
        candidates.back().y += (rng::randf() - 0.5) * MAX_OFFSET * radius;
    }

    // Add random stars
    for (size_t i = 0; i < RANDOM_EXTRA_STARS; i++) {
        candidates.emplace_back(2 * rng::randf() - 1, 2 * rng::randf() - 1);
        candidates.back() *= 1.075 * radius;
        if (candidates.back().magnitude() > 1.075 * radius) { candidates.pop_back(); }
    }

    // Prune candidates closer than the minimum separation distance to predefined systems
    for (const vec2& predef: predefined) for (size_t i = 0; i < candidates.size(); i++) {
        if (vec2::distance(predef, candidates[i]) < MIN_SEPARATION) {
            candidates[i--] = candidates.back();
            candidates.pop_back();
        }
    }

    // Prune candidates closer than the minimum separation distance to other candidates
    for (size_t i = 0; i < candidates.size(); i++) {
        for (size_t j = i + 1; j < candidates.size(); j++) {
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

std::vector<ellipse> generation::make_density_waves(generation::GalaxySpin spin) {
    // Settings
    constexpr int NUM_WAVES = 200;
    constexpr double PER_WAVE_ROTATION = 0.1;
    constexpr double PER_WAVE_EXPANSION = 1.025;
    constexpr double MINOR_ARM_WAVES = NUM_WAVES * 0.9875;

    // Create waves
    std::vector<ellipse> waves;
    waves.emplace_back(vec2(0, 0), 5, 4, std::numbers::pi / 2);
    for (int i = 1; i < NUM_WAVES; i++) {
        // Create major spirals
        ellipse new_wave = waves.back();
        new_wave.theta = i * PER_WAVE_ROTATION;
        new_wave.semi_major *= PER_WAVE_EXPANSION;
        new_wave.semi_minor *= PER_WAVE_EXPANSION;

        // Generate minor spirals
        waves.push_back(new_wave);
        if (i < MINOR_ARM_WAVES) {
            new_wave.theta += std::numbers::pi / 2;
            waves.push_back(new_wave);
        }
    }

    // Account for galaxy spin
    if (spin == COUNTERCLOCKWISE) for (ellipse& wave: waves) { wave.theta *= -1; }
    return waves;
}
