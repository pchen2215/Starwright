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
    Geohash(rect area, double exclusion, int cols, int rows):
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
        _buckets.reserve(cols * rows);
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
            if (row == _rows - 1 && dr == 1) { continue; }

            // Iterate through surrounding columns
            for (int dc = -1; dc < 2; dc++) {
                if (col == 0 && dc == -1) { continue; }
                if (col == _cols - 1 && dc == 1) { continue; }
                if (dr == 0 && dc == 0) { continue; }

                // Add cell
                neighbors[count++] = (row + dr) * _cols + (col + dc);
            }
        }

        // Return
        return neighbors;
    }
};

std::vector<vec2> generation::create_galaxy(double radius, const std::vector<vec2>& predefined) {
    // Random number generation engine used for galaxy generation
    random::engine rng;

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

    // Settings
    constexpr double NEIGHBOR_DISTANCE = units::ly_to_au(7.5);
    constexpr double MIN_SEPARATION = units::ly_to_au(2);
    constexpr double MAX_OFFSET = 0.0375;
    constexpr double EXTRA_STARS_FACTOR = 0.25;
    constexpr int RANDOM_EXTRA_STARS = 1000;

    // Load geohash
    rect area = { radius * -1.25, radius * -1.25, radius * 2.5, radius * 2.5 };
    Geohash geohash(area, MIN_SEPARATION, 100, 100);
    for (const vec2& predef: predefined) { geohash.add(predef); }

    // Generate candidate coordinates using density wave method
    std::vector<vec2> candidates;
    for (const ellipse& wave: waves) {
        // Generate points for each wave
        for (int i = 0; i < wave.semi_minor / 2; i++) {
            // Choose random point along wave
            double angle = rng.randf() * 2 * std::numbers::pi;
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
        pt.x += (rng.randf() - 0.5) * MAX_OFFSET * radius;
        pt.y += (rng.randf() - 0.5) * MAX_OFFSET * radius;
    }
    
    // Add extra stars
    size_t size = candidates.size();
    for (size_t i = 0; i < size; i++) {
        // Add close neighbor
        if (random::chance(EXTRA_STARS_FACTOR, rng)) { continue; }
        double x_offset = (2 * NEIGHBOR_DISTANCE) - (4 * NEIGHBOR_DISTANCE * rng.randf());
        double y_offset = (2 * NEIGHBOR_DISTANCE) - (4 * NEIGHBOR_DISTANCE * rng.randf());
        candidates.emplace_back(candidates[i].x + x_offset, candidates[i].y + y_offset);

        // Add distant neighbor
        if (random::chance(EXTRA_STARS_FACTOR * 2, rng)) { continue; }
        x_offset = (4 * NEIGHBOR_DISTANCE) - (8 * NEIGHBOR_DISTANCE * rng.randf());
        y_offset = (4 * NEIGHBOR_DISTANCE) - (8 * NEIGHBOR_DISTANCE * rng.randf());
        candidates.emplace_back(candidates[i].x + x_offset, candidates[i].y + y_offset);
        candidates.back().x += (rng.randf() - 0.5) * MAX_OFFSET * radius;
        candidates.back().y += (rng.randf() - 0.5) * MAX_OFFSET * radius;
    }

    // Add random stars
    for (size_t i = 0; i < RANDOM_EXTRA_STARS; i++) {
        candidates.emplace_back(2 * rng.randf() - 1, 2 * rng.randf() - 1);
        candidates.back() *= 1.075 * radius;
        if (candidates.back().magnitude() > 1.075 * radius) { candidates.pop_back(); }
    }

    // Prune candidates and return
    for (const vec2& candidate: candidates) { geohash.add(candidate); }
    return geohash.flatten();
}
