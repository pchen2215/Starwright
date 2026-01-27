#include "galaxy.h"
#include "common/data_structures/grid.h"
#include "common/math/ellipse.h"
#include "common/random/random.h"
#include <arclib/rect.h>

/// <summary>
/// Geohash is a specialized utility class used by galaxy generation to efficiently
/// check proximity of vec2 points to one another. It provides functionality to check
/// the proximity of a given points against all points in the geohash in logarithmic
/// time.
/// </summary>
class Geohash {
    static constexpr size_t NULL_IDX = -1;
public:
    Geohash() = delete;

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="area">The area to be managed by the geohash.</param>
    /// <param name="proximity">The radius of proximity for contained points.</param>
    Geohash(arcl::rectd area, double proximity):
        _area(area), _proximity(proximity), _buckets(1, 1) {
        regenerate(_proximity);
    }

    /// <summary>
    /// Adds a point to the geohash.
    /// </summary>
    /// <param name="pt">The point.</param>
    void add(arcl::vec2d pt) {
        assert(arcl::contains(_area, pt));
        auto [r, c] = hash(pt);
        _buckets[r, c].items.emplace_back(pt);
    }

    /// <summary>
    /// Removes a point from the geohash.
    /// </summary>
    /// <param name="pt">The point.</param>
    void remove(arcl::vec2d pt) {
        if (!arcl::contains(_area, pt)) { return; }

        // Search the central bucket
        auto [r, c] = hash(pt);
        bucket& bucket = _buckets[r, c];
        for (size_t i = 0; i < bucket.items.size(); i++) if (bucket.items[i] == pt) {
            bucket.items[i] = bucket.items.back();
            bucket.items.pop_back();
            return;
        }
    }

    /// <summary>
    /// Clears all points from the geohash.
    /// </summary>
    void clear() { for (bucket& b: _buckets) { b.items.clear(); } }

    void regenerate(double proximity) {
        _proximity = proximity;

        // Create buckets
        _buckets = ds::grid<bucket>(100, 100);
        double cell_h = _area.h / _buckets.rows();
        double cell_w = _area.w / _buckets.cols();
        assert(cell_h > proximity && cell_w > proximity);
        double cell_y = _area.y;
        for (uint32 r = 0; r < _buckets.rows(); r++) {
            if (r != 0) { cell_y += cell_h; }
            double cell_x = _area.x;
            for (uint32 c = 0; c < _buckets.cols(); c++) {
                if (c != 0) { cell_x += cell_w; }
                arcl::rectd cell_area = { cell_x, cell_y, cell_w, cell_h };
                _buckets[r, c].area = cell_area;
            }
        }
    }

    /// <summary>
    /// Counts the number of points in the geohash that are within the
    /// radius of proximity to a given point.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <returns>The number of points in the geohash that are within the
    /// radius of proximity to the point.</returns>
    size_t check(arcl::vec2d pt) const {
        size_t count = 0;

        // Search the central bucket
        auto [r, c] = hash(pt);
        for (const arcl::vec2d& item: _buckets[r, c].items) {
            if (arcl::distance(pt, item) < _proximity) { count++; }
        }

        // Search the neighboring buckets
        for (int dr = -1; dr <= 1; dr++) {
            // Check row bounds
            if (r == 0 && dr == -1) { continue; }
            if (r == _buckets.rows() - 1 && dr == 1) { continue; }

            for (int dc = -1; dc <= 1; dc++) {
                // Check column bounds
                if (c == 0 && dc == -1) { continue; }
                if (c == _buckets.cols() - 1 && dc == 1) { continue; }
                if (dr == 0 && dc == 0) { continue; }

                // Check items
                for (const arcl::vec2d& item: _buckets[r + dr, c + dc].items) {
                    if (arcl::distance(pt, item) < _proximity) { count++; }
                }
            }
        }

        // Return
        return count;
    }

    /// <summary>
    /// Retrieves all points in the geohash.
    /// </summary>
    /// <returns>A vector containing all points in the geohash.</returns>
    std::vector<arcl::vec2d> get_points() const {
        std::vector<arcl::vec2d> pts;
        for (const bucket& b: _buckets) for (const arcl::vec2d& item: b.items) {
            pts.push_back(item);
        }
        return pts;
    }

private:
    struct bucket {
        arcl::rectd area;
        std::vector<arcl::vec2d> items;
    };

    // Data
    ds::grid<bucket> _buckets;
    arcl::rectd _area;
    double _proximity;

    /// <summary>
    /// Hashes a point to the corresponding bucket.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <returns>The row and column of the bucket.</returns>
    std::pair<uint32, uint32> hash(arcl::vec2d pt) const {
        double cell_w = _area.w / _buckets.cols();
        double cell_h = _area.h / _buckets.rows();
        pt = { pt.x - _area.x, pt.y - _area.y };

        // Compute index
        uint32 col = (uint32)(pt.x / cell_w);
        uint32 row = (uint32)(pt.y / cell_h);
        return { row, col };
    }
};

/// <summary>
/// Generates density waves for use in galaxy generation.
/// </summary>
/// <returns>A vector of ellipses representing the density waves.</returns>
static std::vector<ellipse> generate_density_waves() {
    // Settings
    constexpr int NUM_WAVES = 200;
    constexpr double PER_WAVE_ROTATION = 0.1;
    constexpr double PER_WAVE_EXPANSION = 1.025;
    constexpr double MINOR_ARM_WAVES = NUM_WAVES * 0.985;

    // Create major spirals
    std::vector<ellipse> waves;
    waves.emplace_back(arcl::vec2d(0, 0), 5, 4, std::numbers::pi / 2);
    for (int i = 1; i < NUM_WAVES; i++) {
        ellipse new_wave = waves.back();
        new_wave.theta = i * PER_WAVE_ROTATION;
        new_wave.semi_major *= PER_WAVE_EXPANSION;
        new_wave.semi_minor *= PER_WAVE_EXPANSION;
        waves.push_back(new_wave);
    }

    // Create minor spirals
    for (int i = 0; i < MINOR_ARM_WAVES; i++) {
        ellipse new_wave = waves[i];
        new_wave.theta += std::numbers::pi / 2;
        waves.push_back(new_wave);
    }

    // Return
    return waves;
}

std::vector<arcl::vec2d> gen::generate_stars_pos(random::engine& rng,
                                                 const galaxy_settings& settings,
                                                 const std::vector<arcl::vec2d>& predef) {
    double area_radius = settings.radius * 1.25;
    double area_diameter = area_radius * 2;
    arcl::rectd area = { -area_radius, -area_radius, area_diameter, area_diameter };

    // Generate candidate coordinates using density wave method
    std::vector<arcl::vec2d> candidates;
    for (const ellipse& wave: generate_density_waves()) {
        // Generate points for each wave
        for (int i = 0; i < wave.semi_minor / 2; i++) {
            // Choose random point along wave
            double theta = rng.randf() * 2 * std::numbers::pi;
            double x = wave.semi_major * std::cos(theta);
            double y = wave.semi_minor * std::sin(theta);
            double cos = std::cos(wave.theta);
            double sin = std::sin(wave.theta);
            candidates.emplace_back(x * cos - y * sin, x * sin + y * cos);
        }
    }

    // Blow up galaxy to desired radius
    double max_distance = 0.0;
    for (const arcl::vec2d& pt: candidates) {
        max_distance = std::max(max_distance, arcl::magnitude(pt));
    }
    for (arcl::vec2d& pt: candidates) { pt *= settings.radius / max_distance; }

    // Apply random offset to all stars
    for (arcl::vec2d& pt: candidates) {
        pt.x += (rng.randf() - 0.5) * 2 * settings.max_offset;
        pt.y += (rng.randf() - 0.5) * 2 * settings.max_offset;
    }

    // First round of handling isolated stars
    const double isolation_distance = settings.isolation_distance;
    Geohash geohash(area, isolation_distance);
    for (const arcl::vec2d& pt: candidates) { geohash.add(pt); }
    for (size_t i = 0; i < candidates.size();) {
        if (geohash.check(candidates[i]) == 1) {
            double chance = rng.randf();

            // 50% chance to prune
            if (chance < 0.5) {
                geohash.remove(candidates[i]);
                candidates[i] = candidates.back();
                candidates.pop_back();
            // 25% chance to generate neighbor
            } else if (chance < 0.75) {
                arcl::vec2d offset;
                offset.x = (rng.randf() - 0.5) * 2 * isolation_distance;
                offset.y = (rng.randf() - 0.5) * 2 * isolation_distance;
                candidates.push_back(candidates[i] + offset);
                geohash.add(candidates.back());
                i++;
            }
        } else i++;
    }

    // Add neighbors for every candidate
    size_t size = candidates.size();
    const double neighbor_distance = settings.neighbor_distance;
    for (size_t i = 0; i < size; i++) {
        const arcl::vec2d pt = candidates[i];

        // Generate close neighbor
        if (random::chance(settings.neighbor_chance, rng)) {
            arcl::vec2d offset;
            offset.x = (rng.randf() - 0.5) * 2 * neighbor_distance;
            offset.y = (rng.randf() - 0.5) * 2 * neighbor_distance;
            if (arcl::magnitude(offset) > settings.exclusion_distance) {
                candidates.push_back(pt + offset);
            }
        }

        // Add secondary neighbor
        if (random::chance(settings.neighbor_chance / 2, rng)) {
            arcl::vec2d offset;
            offset.x = (rng.randf() - 0.5) * 4 * neighbor_distance;
            offset.y = (rng.randf() - 0.5) * 4 * neighbor_distance;
            if (arcl::magnitude(offset) > settings.exclusion_distance) {
                candidates.push_back(pt + offset);
            }
        }
    }

    // Add extra stars
    for (int i = 0; i < settings.extra_stars; i++) {
        double dist = rng.randf() * settings.radius * 1.05;
        double theta = rng.randf() * 2 * std::numbers::pi;
        candidates.emplace_back(dist * std::cos(theta), dist * std::sin(theta));
    }

    // Second round of handling isolated stars
    geohash.clear();
    for (const arcl::vec2d& pt: candidates) { geohash.add(pt); }
    for (size_t i = 0; i < candidates.size();) {
        if (geohash.check(candidates[i]) == 1) {
            if (random::chance(0.5)) {
                geohash.remove(candidates[i]);
                candidates[i] = candidates.back();
                candidates.pop_back();
            } else i++;
        } else i++;
    }

    // Prune candidates and return
    geohash.regenerate(settings.exclusion_distance);
    for (const arcl::vec2d& pt: predef) { geohash.add(pt); }
    for (const arcl::vec2d& pt: candidates) {
        if (geohash.check(pt) == 0) { geohash.add(pt); }
    }
    return geohash.get_points();
}
