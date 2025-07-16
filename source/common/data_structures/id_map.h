#ifndef __ID_MAP_H
#define __ID_MAP_H

#include "common/id.h"

namespace ds {

    template <typename T>
    class id_map {
    public:
        constexpr id_map() = default;

        /// <summary>
        /// Creates a new ID-value pair.
        /// </summary>
        /// <param name="val">The value to associate with the new ID.
        /// The value is default-constructed if none is provided.</param>
        /// <returns>The ID associated with the new value.</returns>
        constexpr ID allocate(const T& val = { }) {
            ID id = _data.size();
            if (!_reuse.empty()) {
                id = _reuse.back();
                _reuse.pop_back();
                _data[id] = val;
            } else _data.emplace_back(val);
            return id;
        }

        /// <summary>
        /// Frees an ID-value pair. Accessing the value associated with the ID
        /// after calling this function will result in undefined behavior.
        /// </summary>
        /// <param name="id">The ID to free.</param>
        constexpr void free(ID id) { _reuse.emplace_back(id); }

        /// <summary>
        /// Checks what the next ID would be if allocate() were called instead.
        /// </summary>
        /// <returns>The ID that would be assigned if allocate() were called.</returns>
        constexpr ID next() const { return _reuse.empty() ? _data.size() : _reuse.back(); }

        // Subscript operator
        constexpr T& operator[](ID id) { return _data[id]; }
        constexpr const T& operator[](ID id) const { return _data[id]; }

    private:
        std::vector<T> _data;
        std::vector<ID> _reuse;
    };

}

#endif
