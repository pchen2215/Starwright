#ifndef __SYS_GRID_H
#define __SYS_GRID_H

#include "common/math/rect.h"
#include "ecs/defs.h"

namespace sim::util {

// ================================================================================================
// sim::util::sys_grid CLASS DEFINITION

    class sys_grid {
    private: // =========================================================================

        using cell = std::vector<ecs::eid>;
        struct coords {
            i32 x = 0;
            i32 y = 0;
        };

    public: // ==========================================================================

        sys_grid():
            _cell_size(0), _grid_dim(0) { }

        // ==============================================================================
        // SETUP

        void init(const u32 dim, const f64 wsize) {
            const u32 num_cells = dim * dim;
            _grid.resize(num_cells);
            _cell_size = wsize / dim;
            _grid_dim = dim;
        }

        // Inserts node at position
        void insert(const ecs::eid id, const mat::vec2d pos) {
            const coords c = to_coords(pos);
            _grid[to_idx(c.x, c.y)].push_back(id);
        }

        // Box query, appends results to buffer
        void query(const mat::rectd bbox, std::vector<ecs::eid>& buf) const {
            const coords min = to_coords(bbox.bl());
            const coords max = to_coords(bbox.tr());

            for (i32 y = min.y; y < max.y; y++) {
                for (i32 x = min.x; x < max.x; x++) {
                    const std::vector<ecs::eid>& systems = _grid[to_idx(x, y)];
                    buf.insert(buf.end(), systems.begin(), systems.end());
                }
            }
        }

        // ==============================================================================

        // Debug stats
        void print_stats() const {
            u32 sum = 0;
            u32 count = 0;
            u32 max = 0;
            u32 max_idx = 0;
            for (u32 i = 0; i < _grid.size(); i++) {
                const cell& c = _grid[i];

                if (c.empty()) { continue; }
                count++;
                sum += c.size();
                if (max < c.size()) {
                    max = c.size();
                    max_idx = i;
                }
            }
            std::cout << "non-empty cells: " << count << "\n";
            std::cout << "average systems per cell: " << (f32)sum / count << "\n";
            std::cout << "max: " << max << " at index " << max_idx << "\n";
        }

    private: // =========================================================================

        std::vector<cell> _grid;
        f64 _cell_size;
        i32 _grid_dim;

        coords to_coords(const mat::vec2d pos) const {
            i32 x = pos.x / _cell_size;
            i32 y = pos.y / _cell_size;
            x += _grid_dim / 2;
            y += _grid_dim / 2;
            return { x, y };
        }

        i32 to_idx(const i32 x, const i32 y) const {
            return y * _grid_dim + x;
        }

    };

}

#endif
