#pragma once
#include "core/math/rect.h"
#include "motion/components.h"
#include <entt/entt.hpp>

namespace sim {

// ================================================================================================
// sim::locate_grid CLASS DEFINITION

    class locate_grid {
    private:

        using cell = std::vector<entt::entity>;

        struct range {
            i32 x_begin = -1;
            i32 x_end = -1;
            i32 y_begin = -1;
            i32 y_end = -1;
        };

    public: // ==========================================================================

        locate_grid():
            _cell_width(0), _grid_size(0) { }

        void init(f64 world_width, i32 grid_size) {
            _grid_size = grid_size;
            _cell_width = world_width / _grid_size;
            _grid.resize(_grid_size * _grid_size);
        }

        void deinit() {
            _cell_width = _grid_size = 0;
            _grid.clear();
        }

        // ==============================================================================

        // Imprecise query for star systems near/within given area
        void query(mat::rectd area, std::vector<entt::entity>& buf) const {
            const range r = to_range(area);
            for (i32 i = r.x_begin; i < r.x_end; i++) {
                for (i32 j = r.y_begin; j < r.y_end; j++) {
                    const cell& cell = _grid[to_idx(i, j)];
                    buf.insert(buf.end(), cell.begin(), cell.end());
                }
            }
        }

        void insert(entt::entity e, mat::vec2d pos) {
            assert(in_bounds(pos));
            _grid[to_idx(pos)].push_back(e);
        }

    private: // =========================================================================

        std::vector<cell> _grid;
        f64 _cell_width;
        i32 _grid_size;
        
        i32 to_idx(i32 x, i32 y) const { return x * _grid_size + y; }
        i32 to_idx(mat::vec2d pos) const {
            const f64 shift = _cell_width * _grid_size / 2;
            pos += { shift, shift };

            return to_idx(pos.x / _cell_width, pos.y / _cell_width);
        }

        range to_range(mat::rectd area) const {
            const f64 shift = _cell_width * _grid_size / 2;
            area.shift(shift, shift);

            return {
                std::clamp<i32>(area.left() / _cell_width, 0, _grid_size),
                std::clamp<i32>(area.right() / _cell_width + 1, 0, _grid_size),
                std::clamp<i32>(area.bot() / _cell_width, 0, _grid_size),
                std::clamp<i32>(area.top() / _cell_width + 1, 0, _grid_size)
            };
        }

        bool in_bounds(mat::vec2d pos) const {
            const f64 max = _cell_width * _grid_size / 2;
            return pos.x == std::clamp(pos.x, -max, max) && pos.y == std::clamp(pos.y, -max, max);
        }

    };

// ================================================================================================
// UTILITY FUNCTIONS

    // Precise query for star systems lying within the given box
    inline void query_coarse(const entt::registry& reg, const locate_grid& grid,
                             mat::rectd area, std::vector<entt::entity>& buf) {
        u32 i = buf.size();
        grid.query(area, buf);

        while (i < buf.size()) {
            const auto& mot = reg.get<cmp::motion>(buf[i]);
            if (!area.contains(mot.pos)) {
                buf[i] = buf.back();
                buf.pop_back();
            } else i++;
        }
    }

    // Precise query for star systems lying within the given circle
    inline void query_coarse(const entt::registry& reg, const locate_grid& grid,
                             mat::vec2d c, f64 r, std::vector<entt::entity>& buf) {
        const mat::vec2d offset = { r, r };
        const mat::rectd area(c + offset, c - offset);

        u32 i = buf.size();
        grid.query(area, buf);

        while (i < buf.size()) {
            const auto& mot = reg.get<cmp::motion>(buf[i]);
            if (mat::distance2(c, mot.pos) > r * r) {
                buf[i] = buf.back();
                buf.pop_back();
            } else i++;
        }
    }

    // Precise query for discrete objects lying within the given box
    inline void query_fine(const entt::registry& reg, const locate_grid& grid,
                           mat::rectd area, std::vector<entt::entity>& buf);

    // Precise query for discrete objects lying within the given circle
    inline void query_fine(const entt::registry& reg, const locate_grid& grid,
                           mat::vec2d c, f64 r, std::vector<entt::entity>& buf);

}
