#include "galaxy.h"
#include "common/random/random.h"
#include "common/math/rect.h"

/// <summary>
/// Geohash is a specialized utility class used by galaxy generation to efficiently
/// check proximity of candidate star systems and prune close neighbors. It will
/// prevent insertion of items within a given radius of existing items and provides
/// functionality for retrieving all successfully added items after construction.
/// </summary>
class Geohash {
    using idx_t = size_t;
    static constexpr idx_t NULL_IDX = -1;
public:
    Geohash() = delete;

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="area">The area to be managed by the geohash.</param>
    /// <param name="cols">The number of columns to split the x-area into.</param>
    /// <param name="rows">The number of rows to split the y-area into.</param>
    /// <param name="r">The radius of exclusion for contained items.</param>
    Geohash(rect area, double exclusion, uint32 cols, uint32 rows):
        _area(area), _exclusion(exclusion), _cols(cols), _rows(rows) {
        double cell_w = _area.w / _cols;
        double cell_h = _area.h / _rows;
        double cell_y = _area.y;

        // Ensure cells are large enough
        if (cell_w < exclusion) {
            _cols = _area.w / (exclusion * 1.1);
            cell_w = _area.w / _cols;
        }
        if (cell_h < exclusion) {
            _rows = _area.h / (exclusion * 1.1);
            cell_h = _area.h / _rows;
        }
        
        // Create buckets
        _buckets.reserve((size_t)cols * rows);
        for (int i = 0; i < rows; i++) {
            if (i != 0) { cell_y += cell_h; }
            double cell_x = area.x;
            for (int j = 0; j < cols; j++) {
                if (j != 0) { cell_x += cell_w; }
                rect area = { cell_x, cell_y, cell_w, cell_h };
                _buckets.emplace_back(area);
            }
        }
    }

    /// <summary>
    /// Loads a position into the geohash. The radius of exclusion will be
    /// ignored when adding the position into the geohash.
    /// </summary>
    /// <param name="pos">The position.</param>
    void load(vec2 pos) {
        assert(_area.contains(pos));
        _buckets[hash(pos)].items.emplace_back(pos);
    }

    /// <summary>
    /// Adds an position to the geohash. If the position is within the radius
    /// of exclusion from a previously added item, it will not be added.
    /// </summary>
    /// <param name="pos">The position.</param>
    void add(vec2 pos) {
        assert(_area.contains(pos));

        // Search the central bucket
        idx_t b = hash(pos);
        bucket& bucket = _buckets[b];
        for (const vec2& item: bucket.items) {
            if (vec2::distance(pos, item) < _exclusion) { return; }
        }

        // Search the neighboring buckets
        std::array<size_t, 8> neighbors = get_neighbors(b);
        for (size_t i: neighbors) if (i != NULL_IDX) {
            for (const vec2& item: _buckets[i].items) {
                if (vec2::distance(pos, item) < _exclusion) { return; }
            }
        }

        // Add item to bucket
        bucket.items.emplace_back(pos);
    }

    /// <summary>
    /// Retrieves the position of all items in the bucket in a flattened vector.
    /// </summary>
    /// <param name="pos">The position.</param>
    /// <returns>A vector of the positions of all items.</returns>
    std::vector<vec2> flatten() const {
        std::vector<vec2> result;
        for (const bucket& b: _buckets) for (const vec2& item: b.items) {
            result.push_back(item);
        }
        return result;
    }

private:
    struct bucket {
        rect area;
        std::vector<vec2> items;
    };

    // Data
    std::vector<bucket> _buckets;
    rect _area;
    double _exclusion;
    int _cols;
    int _rows;

    /// <summary>
    /// Hashes a position to the corresponding bucket.
    /// </summary>
    /// <param name="pos">The position.</param>
    /// <returns>The index of the bucket.</returns>
    size_t hash(vec2 pos) const {
        double cell_w = _area.w / _cols;
        double cell_h = _area.h / _rows;
        pos = { pos.x - _area.x, pos.y - _area.y };

        // Compute index
        idx_t col = (idx_t)(pos.x / cell_w);
        idx_t row = (idx_t)(pos.y / cell_h);
        return row * _cols + col;
    }

    /// <summary>
    /// Finds the eight buckets neighboring a given bucket.
    /// </summary>
    /// <param name="idx">The index of the central bucket.</param>
    /// <returns>An array containing the indexes of up to eight
    /// neighboring buckets, if they exist.</returns>
    std::array<size_t, 8> get_neighbors(size_t idx) const {
        std::array<size_t, 8> neighbors = { };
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
    // Load geohash
    vec2 corner = { settings.radius, settings.radius };
    rect area(corner * 1.1, corner * -1.1);
    Geohash geohash(area, settings.exclusion_distance, 100, 100);
    for (const vec2& predef: predefined) { geohash.load(predef); }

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
    for (const vec2& candidate: candidates) {
        max_distance = std::max(max_distance, candidate.magnitude());
    }
    for (vec2& pt: candidates) { pt *= settings.radius / max_distance; }

    // Apply random offset to all stars
    for (vec2& pt: candidates) {
        pt.x += (rng.randf() - 0.5) * 2 * settings.max_offset;
        pt.y += (rng.randf() - 0.5) * 2 * settings.max_offset;
    }

    // First round of handling isolated stars
    const double neighborhood_distance = settings.neighborhood_distance;
    for (size_t i = 0; i < candidates.size(); i++) {
        vec2 first = candidates[i];
        bool has_neighbors = false;
        for (size_t j = i + 1; j < candidates.size(); j++) {
            vec2 second = candidates[j];
            if (vec2::distance(first, second) < neighborhood_distance) {
                has_neighbors = true;
                break;
            }
        }

        // Handle stars without neighbors
        if (!has_neighbors) {
            double chance = rng.randf();
            // 50% chance to prune
            if (chance < 0.5) {
                candidates[i] = candidates.back();
                candidates.pop_back();
                i--;
            // 25% chance to generate neighbor
            } else if (chance < 0.75) {
                vec2 offset;
                offset.x = (rng.randf() - 0.5) * 2 * neighborhood_distance;
                offset.y = (rng.randf() - 0.5) * 2 * neighborhood_distance;
                candidates.push_back(candidates[i] + offset);
            }
        }
    }

    // Add neighbors for every candidate
    size_t size = candidates.size();
    const double neighbor_distance = settings.neighbor_distance;
    for (size_t i = 0; i < size; i++) {
        const vec2 candidate = candidates[i];

        // Generate close neighbor
        if (random::chance(settings.neighbor_chance, rng)) {
            vec2 offset;
            offset.x = (rng.randf() - 0.5) * 2 * neighbor_distance;
            offset.y = (rng.randf() - 0.5) * 2 * neighbor_distance;
            if (!(offset.magnitude() < settings.exclusion_distance)) {
                candidates.push_back(candidate + offset);
            }
        }

        // Add secondary neighbor
        if (random::chance(settings.neighbor_chance / 2, rng)) {
            vec2 offset;
            offset.x = (rng.randf() - 0.5) * 4 * neighbor_distance;
            offset.y = (rng.randf() - 0.5) * 4 * neighbor_distance;
            if (!(offset.magnitude() < settings.exclusion_distance)) {
                candidates.push_back(candidate + offset);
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
    for (size_t i = 0; i < candidates.size(); i++) {
        vec2 first = candidates[i];
        bool has_neighbors = false;
        for (size_t j = i + 1; j < candidates.size(); j++) {
            vec2 second = candidates[j];
            if (vec2::distance(first, second) < neighborhood_distance) {
                has_neighbors = true;
                break;
            }
        }

        // 75% chance to prune remaining isolated stars
        if (!has_neighbors && random::chance(0.75, rng)) {
            candidates[i] = candidates.back();
            candidates.pop_back();
            i--;
        }
    }

    // Prune candidates and return
    for (const vec2& candidate: candidates) { geohash.add(candidate); }
    return geohash.flatten();
}
