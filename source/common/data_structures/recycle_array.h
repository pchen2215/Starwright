#ifndef __RECYCLE_ARRAY_H
#define __RECYCLE_ARRAY_H

namespace ds {

    /// <summary>
    /// Class recycle_array is a contiguous random-access data structure that
    /// provides functionality for constant-time erasure of items anywhere in the
    /// data structure. The indices of erased items are reused to store items upon
    /// future insertions.
    /// </summary>
    /// <typeparam name="T">The data type to store.</typeparam>
    /// <typeparam name="I">The unsigned integer type to use for container indexing.</typeparam>
    template <typename T, typename I = size_t>
    class recycle_array {
    public:
        inline static const I null = -1;
        recycle_array() = default;
        recycle_array(const recycle_array& other) = default;

        /// <summary>
        /// Inserts a default-constructed item into the recycle_arary.
        /// </summary>
        /// <returns>The index the item was inserted at.</returns>
        I insert() {
            if (!_recycled.empty()) {
                I i = _recycled.back();
                _data[i] = { };
                _valid[i] = true;
                return i;
            } else {
                _data.emplace_back();
                _valid.emplace_back(true);
                return _data.size() - 1;
            }
        }

        /// <summary>
        /// Inserts an item into the recycle_array.
        /// </summary>
        /// <param name="item">The item to insert.</param>
        /// <returns>The index the item was inserted at.</returns>
        I insert(const T& item) {
            if (!_recycled.empty()) {
                I i = _recycled.back();
                _data[i] = item;
                _valid[i] = true;
                return i;
            } else {
                _data.emplace_back(item);
                _valid.emplace_back(true);
                return _data.size() - 1;
            }
        }

        /// <summary>
        /// Erases an item from the recycle_array. The index of the erased item
        /// may be reused to store another item in the future.
        /// </summary>
        /// <param name="i">The index of the item to erase.</param>
        void recycle(I i) { _recycled.push_back(i); _valid[i] = false; }

        /// <summary>
        /// Clears all items from the recycle_array.
        /// </summary>
        void clear() { _data.clear(); _recycled.clear(); _valid.clear(); }

        /// <summary>
        /// Checks the size of the recycle_array.
        /// </summary>
        /// <returns>The number of elements </returns>
        I size() const { return _data.size(); }

        /// <summary>
        /// Checks if an index contains a valid item.
        /// </summary>
        /// <param name="i">The index to check.</param>
        /// <returns>true if the index contains a valid data item, else false.</returns>
        bool valid(I i) const { return i < _valid.size() ? _valid[i] : false; }

        /// <summary>
        /// Finds the first valid index in the recycle_array.
        /// </summary>
        /// <returns>The first valid index in the array,
        /// or recycle_array::null if there is none.</returns>
        I first() const { return next(null); }

        /// <summary>
        /// Finds the last valid index in the recycle_array.
        /// </summary>
        /// <returns>The last valid index in the array,
        /// or recycle_array::null if there is none.</returns>
        I last() const { return prev(_data.size()); }

        /// <summary>
        /// Finds the next valid index after a given index in the recycle_array.
        /// </summary>
        /// <param name="i">The index.</param>
        /// <returns>The next valid index, or recycle_array::null if there is none.</returns>
        I next(I i) const {
            for (i++; i < _data.size(); i++) if (_valid[i]) { return i; }
            return null;
        }

        /// <summary>
        /// Finds the previous valid index before a given index in the recycle_array.
        /// </summary>
        /// <param name="i">The index.</param>
        /// <returns>The previous valid index, or recycle_array::null if there is none.</returns>
        I prev(I i) const {
            for (i--; i != null; i--) if (_valid[i]) { return i; }
            return null;
        }

        // Assignment operator
        recycle_array& operator=(const recycle_array& other) = default;

        // Subscript operator
        T& operator[](I i) { assert(_valid[i]); return _data[i]; }
        const T& operator[](I i) const { assert(_valid[i]); return _data[i]; }

    private:
        std::vector<T> _data;
        std::vector<I> _recycled;
        std::vector<bool> _valid;
    };

}

#endif
