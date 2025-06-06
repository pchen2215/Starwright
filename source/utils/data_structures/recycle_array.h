#ifndef __RECYCLE_ARRAY_H
#define __RECYCLE_ARRAY_H

/// <summary>
/// Class recycle_array is a contiguous random-access data structure that
/// provides functionality for constant-time erasure of items anywhere in the
/// data structure. The indices of erased items are reused to store items upon
/// future insertions.
/// </summary>
/// <typeparam name="T">The data type to store.</typeparam>
template <typename T>
class recycle_array {
public:
    recycle_array() = default;

    /// <summary>
    /// Inserts a default-constructed item into the recycle_arary.
    /// </summary>
    /// <returns>The index the item was inserted at.</returns>
    size_t insert() {
        if (!_recycled.empty()) {
            size_t i = _recycled.back();
            _data[i] = { };
            return i;
        } else { _data.emplace_back(); return _data.size() - 1; }
    }

    /// <summary>
    /// Inserts an item into the recycle_array.
    /// </summary>
    /// <param name="item">The item to insert.</param>
    /// <returns>The index the item was inserted at.</returns>
    size_t insert(const T& item) {
        if (!_recycled.empty()) {
            size_t i = _recycled.back();
            _data[i] = item;
            return i;
        } else { _data.emplace_back(item); return _data.size() - 1; }
    }

    /// <summary>
    /// Erases an item from the recycle_array. The index of the erased item
    /// may be reused to store another item in the future.
    /// </summary>
    /// <param name="i">The index of the item to erase.</param>
    void recycle(size_t i) { _recycled.push_back(i); }

    /// <summary>
    /// Clears all items from the recycle_array.
    /// </summary>
    void clear() { _data.clear(); _recycled.clear(); }

    // Subscript Operator
    T& operator[](size_t i) { return _data[i]; }
    const T& operator[](size_t i) const { return _data[i]; }

private:
    std::vector<T> _data;
    std::vector<size_t> _recycled;
};

#endif
