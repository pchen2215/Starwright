#ifndef __SLOT_MAP_H
#define __SLOT_MAP_H

// External headers
#include <optional>

namespace ds {

    /// <summary>
    /// ds::slot_map is a random-access data structure that stores elements
    /// sequentially in index-based slots. Upon insertion, elements are
    /// associated with an index key that can be used to uniquely retrieve or
    /// erase the element in constant time. The key is guaranteed to uniquely
    /// refer to the associated element for its lifetime in the container.
    /// </summary>
    template <typename T>
    class slot_map {
        using idx_t = uint32;
        static constexpr idx_t IDX_NULL = -1;
    public:
        class iterator;
        class const_iterator;

        // Construction
        slot_map(): _size(0) { }
        slot_map(const slot_map& other) = default;
        slot_map(slot_map&& other): _size(other._size) {
            other._size = 0;
            _data = std::move(other._data);
            _reuse = std::move(other._reuse);
        }

        /// <summary>
        /// Retrieves an iterator to the first element.
        /// </summary>
        /// <returns>An iterator to the first element.</returns>
        iterator begin() {
            for (idx_t i = 0; i < _data.size(); i++) if (_data[i]) {
                return iterator(this, i);
            }
            return end();
        }

        /// <summary>
        /// Retrieves an iterator to the first element.
        /// </summary>
        /// <returns>An iterator to the first element.</returns>
        const_iterator begin() const {
            for (idx_t i = 0; i < _data.size(); i++) if (_data[i]) {
                return const_iterator(this, i);
            }
            return end();
        }

        /// <summary>
        /// Retrieves an iterator to the element after the last element.
        /// </summary>
        /// <returns>An iterator to the element after the last element.</returns>
        iterator end() { return iterator(this, IDX_NULL); }

        /// <summary>
        /// Retrieves an iterator to the element after the last element.
        /// </summary>
        /// <returns>An iterator to the element after the last element.</returns>
        const_iterator end() const { return const_iterator(this, IDX_NULL); }

        /// <summary>
        /// Checks if the slot map is empty.
        /// </summary>
        /// <returns>true if the slot map has no elements, else false.</returns>
        bool empty() const { return _size == 0; }

        /// <summary>
        /// Checks the size of the slot map.
        /// </summary>
        /// <returns>The number of elements in the slot map.</returns>
        size_t size() const { return _size; }

        /// <summary>
        /// Increases the capacity of the slot map to fit the specified number of elements.
        /// </summary>
        /// <param name="new_cap">The desired capacity.</param>
        void reserve(size_t cap) { if (cap > _data.size()) { _data.reserve(cap); } }

        /// <summary>
        /// Retrieves the capacity of the slot map.
        /// </summary>
        /// <returns>The maximum number of items the slot map can store in its currently
        /// allocated storage.</returns>
        size_t capacity() const { return _data.capacity(); }

        /// <summary>
        /// Clears all elements from the slot map.
        /// </summary>
        void clear() { _size = 0; _data.clear(); _reuse.clear(); }

        /// <summary>
        /// Inserts an element at the next avaliable slot.
        /// </summary>
        /// <param name="val">The value to insert.</param>
        /// <returns>An iterator to the new element.</returns>
        iterator insert(const T& val) {
            _size++;
            idx_t idx = next();
            if (idx < _data.size()) {
                _reuse.pop_back();
                _data[idx] = val;
            } else _data.push_back(val);
            return iterator(this, idx);
        }

        /// <summary>
        /// Inserts an element at the next avaliable slot.
        /// </summary>
        /// <param name="val">The value to insert.</param>
        /// <returns>An iterator to the new element.</returns>
        iterator insert(T&& val) {
            _size++;
            idx_t idx = next();
            if (idx < _data.size()) {
                _reuse.pop_back();
                _data[idx] = std::move(val);
            } else _data.push_back(std::move(val));
            return iterator(this, idx);
        }

        /// <summary>
        /// Inserts an element at the specified slot. If an element is already
        /// contained there, the existing element will be destructed and overwritten.
        /// </summary>
        /// <param name="idx">The index to insert the value at.</param>
        /// <param name="val">The value.</param>
        /// <returns>An iterator to the new element.</returns>
        iterator insert_at(idx_t idx, const T& val) {
            if (idx >= _data.size()) { expand((size_t)idx + 1); }
            update_index(idx);
            if (!_data[idx]) { _size++; }
            _data[idx] = val;
            return iterator(this, idx);
        }

        /// <summary>
        /// Inserts an element at the specified slot. If an element is already
        /// contained there, the existing element will be destructed and overwritten.
        /// </summary>
        /// <param name="idx">The index to insert the value at.</param>
        /// <param name="val">The value.</param>
        /// <returns>An iterator to the new element.</returns>
        iterator insert_at(idx_t idx, T&& val) {
            if (idx >= _data.size()) { expand((size_t)idx + 1); }
            update_index(idx);
            if (!_data[idx]) { _size++; }
            _data[idx] = std::move(val);
            return iterator(this, idx);
        }

        /// <summary>
        /// Constructs an element in-place at the next avaliable slot.
        /// </summary>
        /// <param name="...args">The constructor arguments.</param>
        /// <returns>An iterator to the new element.</returns>
        template <typename... Args>
        iterator emplace(Args&&... args) {
            std::vector<T> vec;
            _size++;
            idx_t idx = next();
            if (idx < _data.size()) {
                _reuse.pop_back();
                _data[idx].emplace(std::forward<Args>(args)...);
            } else _data.emplace_back(std::in_place, std::forward<Args>(args)...);
            return iterator(this, idx);
        }

        /// <summary>
        /// Constructs an element in-place at the specified slot. If an element is
        /// already contained there, the existing element will be destructed
        /// and overwritten.
        /// </summary>
        /// <param name="idx">The index to insert the value at.</param>
        /// <param name="...args">The constructor arguments.</param>
        /// <returns>An iterator to the new element.</returns>
        template <typename... Args>
        iterator emplace_at(idx_t idx, Args&&... args) {
            if (idx >= _data.size()) { expand((size_t)idx + 1); }
            update_index(idx);
            if (!_data[idx]) { _size++; }
            _data[idx].emplace(std::forward<Args>(args)...);
            return iterator(this, idx);
        }

        /// <summary>
        /// Erases an element from the slot map.
        /// </summary>
        /// <param name="it">An iterator to the element to be erased.</param>
        /// <returns>An iterator to the element after the erased element.</returns>
        iterator erase(iterator it) {
            _size--;
            _data[it._idx].reset();
            _reuse.emplace_back(it._idx);
            return ++it;
        }

        /// <summary>
        /// Erases an element from the slot map.
        /// </summary>
        /// <param name="it">An iterator to the element to be erased.</param>
        /// <returns>An iterator to the element after the erased element.</returns>
        iterator erase(size_t idx) { return erase(iterator(this, idx)); }

        // Assignment operator
        slot_map& operator=(const slot_map& other) = default;
        slot_map& operator=(slot_map&& other) {
            _size = other._size;
            other._size = 0;
            _data = std::move(other._data);
            _reuse = std::move(other._reuse);
            return *this;
        }

        // Subscript operator
        T& operator[](idx_t idx) { return _data[idx].value(); }
        const T& operator[](idx_t idx) const { return _data[idx].value(); }

    private:
        // Data
        size_t _size;
        std::vector<std::optional<T>> _data;
        std::vector<idx_t> _reuse;

        /// <summary>
        /// Find the next avaliable index at which a new element can be constructed
        /// without overwriting an existing element.
        /// </summary>
        /// <returns>The next avaliable space at which a new element
        /// can be constructed without overwriting an existing element.</returns>
        idx_t next() const { return _reuse.empty() ? _data.size() : _reuse.back(); }

        /// <summary>
        /// Checks if an index is contained in the reuse stack and removes it if it is.
        /// </summary>
        /// <param name="idx">The index whose reuse status to update.</param>
        void update_index(idx_t idx) {
            for (size_t i = _reuse.size(); i != 0; i--) if (_reuse[i - 1] == idx) {
                _reuse[i - 1] = _reuse.back();
                _reuse.pop_back();
                return;
            }
        }

        /// <summary>
        /// Expands the underlying vector to fit the requested number of elements by
        /// emplacing null optionals until the size of the vector is equal to the
        /// requested size. If the requested size is less than the current side, the
        /// function will do nothing.
        /// </summary>
        /// <param name="size">The requested size.</param>
        void expand(size_t size) {
            if (size <= _data.size()) { return; }
            for (size_t i = _data.size(); i < size; i++) { _reuse.emplace_back(i); }
            _data.resize(size);
        }
    };



    /// <summary>
    /// slotmap::iterator provides a traversal interface over slot_map containers.
    /// The iterator will not be invalidated by any operation in the slot_map except for
    /// the erasure of the element at the iterator's current position.
    /// </summary>
    template <typename T>
    class slot_map<T>::iterator {
        friend class slot_map<T>;
        friend class slot_map<T>::const_iterator;
    public:
        // Construction
        constexpr iterator() = delete;
        constexpr iterator(const iterator& other) = default;

        /// <summary>
        /// Retrieves the underlying index of the iterator.
        /// </summary>
        /// <returns>The index.</returns>
        constexpr idx_t idx() const { return _idx; }

        // Assignment operator
        constexpr iterator& operator=(const iterator& other) = default;

        // Increment operator
        constexpr iterator& operator++() {
            while (++_idx != _map->_data.size()) if (_map->_data[_idx]) { return *this; }
            _idx = IDX_NULL;
            return *this;
        }
        constexpr iterator operator++(int) {
            idx_t old = _idx;
            ++(*this);
            return iterator(_map, old);
        }

        // Decrement operator
        constexpr iterator& operator--() {
            if (_idx == IDX_NULL) { _idx = _map->_data.size(); }
            while (--_idx != IDX_NULL) if (_map->_data[_idx]) { break; }
            return *this;
        }
        constexpr iterator operator--(int) {
            idx_t old = _idx;
            --(*this);
            return iterator(_map, old);
        }

        // Dereference operator
        constexpr T& operator*() { return (*_map)[_idx]; }
        constexpr const T& operator*() const { return (*_map)[_idx]; }
        constexpr T* operator->() { return &(**this); }
        constexpr const T* operator->() const { return &(**this); }

        // Comparison operators
        constexpr bool operator==(const iterator& other) const {
            return _map == other._map && _idx == other._idx;
        }
        constexpr bool operator==(const const_iterator& other) const {
            return _map == other._map && _idx == other._idx;
        }
        constexpr bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
        constexpr bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }

        // Type cast operator
        operator const_iterator() const { return const_iterator(_map, _idx); }

    private:
        constexpr iterator(slot_map* map, idx_t idx): _map(map), _idx(idx) { }
        slot_map* _map;
        idx_t _idx;
    };



    /// <summary>
    /// slotmap::const_iterator provides a traversal interface over slot_map containers.
    /// The iterator will not be invalidated by any operation in the slot_map except for
    /// the erasure of the element at the iterator's current position.
    /// </summary>
    template <typename T>
    class slot_map<T>::const_iterator {
        friend class slot_map<T>;
        friend class slot_map<T>::iterator;
    public:
        // Construction
        constexpr const_iterator() = delete;
        constexpr const_iterator(const iterator& other): _map(other._map), _idx(other._idx) { }
        constexpr const_iterator(const const_iterator& other) = default;

        /// <summary>
        /// Retrieves the underlying index of the iterator.
        /// </summary>
        /// <returns>The underlying index.</returns>
        constexpr idx_t idx() const { return _idx; }

        // Assignment operator
        constexpr const_iterator& operator=(const iterator& other) {
            _map = other._map;
            _idx = other._idx;
            return *this;
        }
        constexpr const_iterator& operator=(const const_iterator& other) {
            _map = other._map;
            _idx = other._idx;
            return *this;
        }
        
        // Increment operator
        constexpr const_iterator& operator++() {
            while (++_idx != _map->_data.size()) if (_map->_data[_idx]) { return *this; }
            _idx = IDX_NULL;
            return *this;
        }
        constexpr const_iterator operator++(int) {
            idx_t old = _idx;
            ++(*this);
            return const_iterator(_map, old);
        }

        // Decrement operator
        constexpr const_iterator& operator--() {
            if (_idx == IDX_NULL) { _idx = _map->_data.size(); }
            while (--_idx != IDX_NULL) if (_map->_data[_idx]) { break; }
            return *this;
        }
        constexpr const_iterator operator--(int) {
            idx_t old = _idx;
            --(*this);
            return const_iterator(_map, old);
        }

        // Dereference operator
        constexpr const T& operator*() const { return (*_map)[_idx]; }
        constexpr const T* operator->() const { return &(**this); }

        // Comparison operators
        constexpr bool operator==(const iterator& other) const {
            return _map == other._map && _idx == other._idx;
        }
        constexpr bool operator==(const const_iterator& other) const {
            return _map == other._map && _idx == other._idx;
        }
        constexpr bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
        constexpr bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }

    private:
        const_iterator(const slot_map* map, idx_t idx): _map(map), _idx(idx) { }
        const slot_map* _map;
        idx_t _idx;
    };

}

#endif
