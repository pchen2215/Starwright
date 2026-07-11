#pragma once

namespace ui {

    class metrics_table {
    public:

        metrics_table():
            _dpi(1) { }

        // Converts logical to render px
        f32 dp(f32 val) const {
            return val * _dpi;
        }

        // Converts logical to render px
        mat::vec2f dp(mat::vec2f val) const {
            return val * _dpi;
        }

        f32 dpi() const {
            return _dpi;
        }

        void insert(u32 id, mat::vec2f val) {
            assert(!_table.contains(id));
            _table[id] = { val, val * _dpi };
        }

        void insert(u32 id, f32 val) {
            insert(id, { val, 0 });
        }

        void rebuild(f32 dpi) {
            assert(dpi > 0);
            for (auto& [id, val]: _table) {
                val.second = val.first * dpi;
            }
            _dpi = dpi;
        }

        mat::vec2f operator[](u32 id) const {
            return _table.at(id).second;
        }

    private:

        f32 _dpi;
        std::unordered_map<u32, std::pair<mat::vec2f, mat::vec2f>> _table;

    };

    inline metrics_table metrics;

}
