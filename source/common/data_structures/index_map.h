#ifndef __INDEX_MAP_H
#define __INDEX_MAP_H

namespace ds {

    /// <summary>
    /// Class index_map is a contiguous random-access data structure that stores
    /// index-value pairs and provides constant-time erasure and insertion into
    /// the container. The indices of erased items are reused to store items upon
    /// future insertions. Erased indices will be reused in FIFO order.
    /// </summary>
    /// <typeparam name="I">The integer index type.</typeparam>
    /// <typeparam name="T">The value type. It must be default-constructable.</typeparam>
    template <typename I, typename T>
    class index_map {
        static_assert(std::is_integral<I>::value, "The index type must be an integer type.");
    public:
        constexpr index_map() = default;

        /// <summary>
        /// Creates a new index-value pair. The value will be default-constructed.
        /// </summary>
        /// <returns>The index of the index-value pair.</returns>
        constexpr I insert() {
            I idx = next();
            if (idx != _data.size()) {
                _reuse.pop_back();
            } else _data.emplace_back();
            return idx;
        }

        /// <summary>
        /// Creates a new index-value pair.
        /// </summary>
        /// <param name="val">The value.</param>
        /// <returns>The index of the index-value pair.</returns>
        constexpr I insert(const T& val) {
            I idx = insert();
            _data[idx] = val;
            return idx;
        }

        /// <summary>
        /// Erases an index-value pair. The value will be overwritten by a default-constructed
        /// instance of the value type.
        /// </summary>
        /// <param name="idx">The index of the index-value pair.</param>
        constexpr void erase(I idx) { _data[idx] = { }; _reuse.emplace_back(idx); }

        /// <summary>
        /// Clears all index-value pairs.
        /// </summary>
        constexpr void clear() { _data.clear(); _reuse.clear(); }

        /// <summary>
        /// Retrieves the size of the underlying vector.
        /// This value does not represent the number of index-value pairs. It does not recognize
        /// changes to the number of valid elements as a result of erase(). It does account for
        /// calls to clear().
        /// </summary>
        /// <returns></returns>
        constexpr I size() const { return _data.size(); }

        /// <summary>
        /// Checks what the index of the next index-value pair would be if insert() were
        /// called instead. The return value is guaranteed to be exactly equal to the return value
        /// of the next call to insert(), unless elements were removed in the meantime.
        /// </summary>
        /// <returns>The index that would be used if insert() were called instead.</returns>
        constexpr I next() const { return _reuse.empty() ? _data.size() : _reuse.back(); }

        // Subscript operator
        constexpr T& operator[](I idx) { return _data[idx]; }
        constexpr const T& operator[](I idx) const { return _data[idx]; }

    private:
        std::vector<T> _data;
        std::vector<I> _reuse;
    };

}

#endif
