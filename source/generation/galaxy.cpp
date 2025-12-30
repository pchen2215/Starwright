#include "galaxy.h"
#include "common/random/random.h"
#include "common/math/rect.h"

/// <summary>
/// Geohash is a specialized utility class used by galaxy generation to efficiently
/// check proximity of vec2 points to one another. It provides functionality to check
/// the proximity of a given points against all points in the geohash in logarithmic
/// time.
/// </summary>
class Geohash {
    using idx_t = size_t;
    static constexpr idx_t NULL_IDX = -1;
public:
    Geohash(): _proximity(0), _cols(0), _rows(0) { }

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="area">The area to be managed by the geohash.</param>
    /// <param name="proximity">The radius of proximity for contained points.</param>
    Geohash(rect area, double proximity) { regenerate(area, proximity); }

    /// <summary>
    /// Adds a point to the geohash.
    /// </summary>
    /// <param name="pt">The point.</param>
    void add(vec2 pt) {
        assert(_area.contains(pt));
        _buckets[hash(pt)].items.emplace_back(pt);
    }

    /// <summary>
    /// Removes a point from the geohash.
    /// </summary>
    /// <param name="pt">The point.</param>
    void remove(vec2 pt) {
        if (!_area.contains(pt)) { return; }

        // Search the central bucket
        idx_t b = hash(pt);
        bucket& bucket = _buckets[b];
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

    /// <summary>
    /// Regenerates the geohash with new parameters.
    /// </summary>
    /// <param name="area">The area to be managed by the geohash.</param>
    /// <param name="proximity">The radius of proximity for contained points.</param>
    void regenerate(rect area, double proximity) {
        clear();

        // Populate parameters
        _area = area;
        _proximity = proximity;
        _cols = 100;
        _rows = 100;
        
        // Ensure buckets are large enough
        double cell_w = _area.w / _cols;
        double cell_h = _area.h / _rows;
        if (cell_w < _proximity) {
            _cols = _area.w / (_proximity * 1.5);
            cell_w = _area.w / _cols;
        }
        if (cell_h < _proximity) {
            _rows = _area.h / (_proximity * 1.5);
            cell_h = _area.h / _rows;
        }

        // Create buckets
        double cell_y = _area.y;
        _buckets.reserve((size_t)_cols * _rows);
        for (int i = 0; i < _rows; i++) {
            if (i != 0) { cell_y += cell_h; }
            double cell_x = area.x;
            for (int j = 0; j < _cols; j++) {
                if (j != 0) { cell_x += cell_w; }
                rect area = { cell_x, cell_y, cell_w, cell_h };
                _buckets.emplace_back(area);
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
    size_t check(vec2 pt) const {
        size_t count = 0;

        // Search the central bucket
        idx_t b = hash(pt);
        for (const vec2& item: _buckets[b].items) {
            if (vec2::distance(pt, item) < _proximity) { count++; }
        }

        // Search the neighboring buckets
        std::array<size_t, 8> neighbors = get_neighbors(b);
        for (size_t i: neighbors) if (i != NULL_IDX) {
            for (const vec2& item: _buckets[i].items) {
                if (vec2::distance(pt, item) < _proximity) { count++; }
            }
        }

        // Return
        return count;
    }

    /// <summary>
    /// Retrieves all points in the geohash.
    /// </summary>
    /// <returns>A vector containing all points in the geohash.</returns>
    std::vector<vec2> get_points() const {
        std::vector<vec2> pts;
        for (const bucket& b: _buckets) for (const vec2& item: b.items) {
            pts.push_back(item);
        }
        return pts;
    }

private:
    struct bucket {
        rect area;
        std::vector<vec2> items;
    };

    // Data
    std::vector<bucket> _buckets;
    rect _area;
    double _proximity;
    uint32 _cols;
    uint32 _rows;

    /// <summary>
    /// Hashes a point to the corresponding bucket.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <returns>The index of the bucket.</returns>
    idx_t hash(vec2 pt) const {
        double cell_w = _area.w / _cols;
        double cell_h = _area.h / _rows;
        pt = { pt.x - _area.x, pt.y - _area.y };

        // Compute index
        idx_t col = (idx_t)(pt.x / cell_w);
        idx_t row = (idx_t)(pt.y / cell_h);
        return row * _cols + col;
    }

    /// <summary>
    /// Finds the eight buckets neighboring a given bucket.
    /// </summary>
    /// <param name="idx">The index of the central bucket.</param>
    /// <returns>An array containing the indexes of up to eight
    /// neighboring buckets, if they exist.</returns>
    std::array<idx_t, 8> get_neighbors(idx_t idx) const {
        std::array<idx_t, 8> neighbors = { };
        neighbors.fill(NULL_IDX);

        // Find row and column of central cell
        idx_t col = idx % _cols;
        idx_t row = idx / _cols;

        // Iterate through surrounding rows
        int count = 0;
        for (int dr = -1; dr < 2; dr++) {
            if (row == 0 && dr == -1) { continue; }
            if (row == (idx_t)(_rows - 1) && dr == 1) { continue; }

            // Iterate through surrounding columns
            for (int dc = -1; dc < 2; dc++) {
                if (col == 0 && dc == -1) { continue; }
                if (col == (idx_t)(_cols - 1) && dc == 1) { continue; }
                if (dr == 0 && dc == 0) { continue; }

                // Add cell
                neighbors[count++] = (row + dr) * _cols + (col + dc);
            }
        }

        // Return
        return neighbors;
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
    waves.emplace_back(vec2(0, 0), 5, 4, std::numbers::pi / 2);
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

std::vector<vec2> gen::generate_stars_pos(random::engine& rng,
                                          const galaxy_settings& settings,
                                          const std::vector<vec2>& predefined) {
    vec2 corner = { settings.radius, settings.radius };
    rect area(corner * 1.1, corner * -1.1);
    Geohash geohash;

    // Generate candidate coordinates using density wave method
    std::vector<vec2> candidates;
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
    for (const vec2& pt: candidates) {
        max_distance = std::max(max_distance, pt.magnitude());
    }
    for (vec2& pt: candidates) { pt *= settings.radius / max_distance; }

    // Apply random offset to all stars
    for (vec2& pt: candidates) {
        pt.x += (rng.randf() - 0.5) * 2 * settings.max_offset;
        pt.y += (rng.randf() - 0.5) * 2 * settings.max_offset;
    }

    // First round of handling isolated stars
    const double isolation_distance = settings.isolation_distance;
    geohash.regenerate(area, isolation_distance);
    for (const vec2& pt: candidates) { geohash.add(pt); }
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
                vec2 offset;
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
        const vec2 pt = candidates[i];

        // Generate close neighbor
        if (random::chance(settings.neighbor_chance, rng)) {
            vec2 offset;
            offset.x = (rng.randf() - 0.5) * 2 * neighbor_distance;
            offset.y = (rng.randf() - 0.5) * 2 * neighbor_distance;
            if (offset.magnitude() > settings.exclusion_distance) {
                candidates.push_back(pt + offset);
            }
        }

        // Add secondary neighbor
        if (random::chance(settings.neighbor_chance / 2, rng)) {
            vec2 offset;
            offset.x = (rng.randf() - 0.5) * 4 * neighbor_distance;
            offset.y = (rng.randf() - 0.5) * 4 * neighbor_distance;
            if (offset.magnitude() > settings.exclusion_distance) {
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
    for (const vec2& pt: candidates) { geohash.add(pt); }
    for (size_t i = 0; i < candidates.size();) {
        if (geohash.check(candidates[i]) == 1) {
            double chance = rng.randf();

            // 75% chance to prune
            if (chance < 0.75) {
                geohash.remove(candidates[i]);
                candidates[i] = candidates.back();
                candidates.pop_back();
            }
        } else i++;
    }

    // Prune candidates and return
    geohash.regenerate(area, settings.exclusion_distance);
    for (const vec2& pt: predefined) { geohash.add(pt); }
    for (const vec2& pt: candidates) {
        if (geohash.check(pt) == 0) { geohash.add(pt); }
    }
    return geohash.get_points();
}
