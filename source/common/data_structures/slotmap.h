#ifndef __SLOTMAP_H
#define __SLOTMAP_H

namespace ds {

// ================================================================================================
// slotmap CLASS DEFINITION

    template <typename T>
    class slotmap {
    public: // ===============================================================================
        // ACCESS

        T& get(const u32 id) { return _data[_id_to_idx[id]]; }
        const T& get(const u32 id) const { return _data[_id_to_idx[id]]; }

        // Checks if an ID is stale
        bool stale(const u32 id) const {
            return id < _id_to_idx.size() ? _id_to_idx[id] == U32_MAX : true;
        }

        u32 size() const { return _data.size(); }

        // Underlying array
        T* data() { return _data.data(); }
        const T* data() const { return _data.data(); }

        // ===================================================================================
        // ITERATORS

        using iterator = T*;
        using const_iterator = const T*;

        iterator begin() { return _data.data(); }
        const_iterator begin() const { return cbegin(); }
        const_iterator cbegin() const { return _data.data(); }

        iterator end() { return _data.data() + _data.size(); }
        const_iterator end() const { return cend(); }
        const_iterator cend() const { return _data.data() + _data.size(); }

        // ===================================================================================
        // OPERATIONS

        // Constructs data and returns ID
        template <typename... Args>
        u32 create(Args&&... args) {
            const u32 id = _id_to_idx.size();

            _idx_to_id.push_back(id);
            _id_to_idx.push_back(_data.size());

            _data.emplace_back(std::forward<Args>(args)...);
            return id;
        }

        // Destroys the data associated with the ID
        void destroy(const u32 id) {
            const u32 idx = _id_to_idx[id];
            const u32 swap_id = _idx_to_id.back();

            if (swap_id != id) {
                _data[idx] = std::move(_data.back());
                _idx_to_id[idx] = swap_id;
                _id_to_idx[swap_id] = idx;
            }

            _data.pop_back();
            _idx_to_id.pop_back();
            _id_to_idx[id] = U32_MAX;
        }

        void wipe() {
            _data.clear();
            _idx_to_id.clear();
            _id_to_idx.clear();
        }

        // Regenerates IDs and returns a map of old to new IDs
        std::unordered_map<u32, u32> compact_ids() {
            std::unordered_map<u32, u32> map;

            std::vector<u32> id_to_idx_new(_data.size());
            for (u32 i = 0; i < _data.size(); i++) {
                const u32 old_id = _idx_to_id[i];
                map[old_id] = _idx_to_id[i] = id_to_idx_new[i] = i;
            }

            _id_to_idx = std::move(id_to_idx_new);
            return map;
        }

    private: // ==============================================================================

        std::vector<T> _data;
        std::vector<u32> _idx_to_id;
        std::vector<u32> _id_to_idx;

    };

}

#endif
