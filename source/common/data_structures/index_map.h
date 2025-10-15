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
    /// <typeparam name="T">The value type.</typeparam>
    template <typename I, typename T>
    class index_map {
        static_assert(std::is_integral<I>::value, "The index type must be an integer type.");
        static constexpr I null = (I)-1;
    public:
        class iterator;
        class const_iterator;

        // Construction
        constexpr index_map(): _size(0) { }
        constexpr index_map(const index_map& other) = default;

        /// <summary>
        /// Creates a new index-value pair.
        /// </summary>
        /// <typeparam name="...Args">The constructor argument types.</typeparam>
        /// <param name="args">The constructor arguments.</param>
        /// <returns>The index of the index-value pair.</returns>
        template <typename... Args>
        constexpr I insert(Args&&... args) {
            _size++;
            I idx = next();
            if (idx == capacity()) {
                _data.emplace_back(std::forward<Args>(args)...);
                _valid.emplace_back(true);
            } else {
                _reuse.pop_back();
                assert(!valid(idx));
                _valid[idx] = true;

                // Call constructor for new value
                T* pt = _data.data() + idx;
                new (pt) T(std::forward<Args>(args)...);
            }
            assert(_data.size() == _valid.size());
            return idx;
        }

        /// <summary>
        /// Erases an index-value pair. The destructor will be called on the value.
        /// </summary>
        /// <param name="idx">The index of the index-value pair.</param>
        constexpr void erase(I idx) {
            assert(valid(idx));
            _size--;
            _valid[idx] = false;
            _reuse.emplace_back(idx);

            // Call destructor on erased value
            T* pt = _data.data() + idx;
            pt->~T();
        }

        /// <summary>
        /// Clears all index-value pairs.
        /// </summary>
        constexpr void clear() { _size = 0; _data.clear(); _reuse.clear(); _valid.clear(); }

        /// <summary>
        /// Retrieves the number of elements in the map.
        /// </summary>
        /// <returns>The number of elements.</returns>
        constexpr I size() const { return _size; }

        /// <summary>
        /// Increases the capacity of the map to fit the requested number of items.
        /// </summary>
        /// <param name="capacity">The new capacity.</param>
        constexpr void reserve(I capacity) { _data.reserve(capacity); }

        /// <summary>
        /// Retrieves the capacity of the map. The capacity includes invalidated incides that
        /// have not yet been allocated to a new index-value pair.
        /// </summary>
        /// <returns>The number of elements.</returns>
        constexpr I capacity() const { return _data.size(); }

        /// <summary>
        /// Checks whether a given index contains a valid element.
        /// </summary>
        /// <param name="idx">The index to check.</param>
        /// <returns>true if the index contains a valid element, else false.</returns>
        constexpr bool valid(I idx) { return idx < capacity() ? _valid[idx] : false; }

        /// <summary>
        /// Checks what the index of the next index-value pair would be if insert() were
        /// called. The return value is guaranteed to be exactly equal to the return value
        /// of the next call to insert(), unless elements were removed or inserted in
        /// the meantime.
        /// </summary>
        /// <returns>The index that would be used if insert() were called instead.</returns>
        constexpr I next() const { return _reuse.empty() ? capacity() : _reuse.back(); }

        // Iterators
        constexpr iterator begin() {
            I idx = 0;
            for (; idx < _valid.size(); idx++) if (_valid[idx]) {
                return iterator(*this, idx);
            }
            return end();
        }
        constexpr iterator end() { return iterator(*this, null); }
        constexpr const_iterator begin() const {
            I idx = 0;
            for (; idx < _valid.size(); idx++) if (_valid[idx]) {
                return const_iterator(*this, idx);
            }
            return end();
        }
        constexpr const_iterator end() const { return const_iterator(*this, null); }

        // Assignment operator
        constexpr index_map& operator=(const index_map& other) = default;

        // Subscript operator
        constexpr T& operator[](I idx) { assert(_valid[idx]); return _data[idx]; }
        constexpr const T& operator[](I idx) const { assert(_valid[idx]); return _data[idx]; }

    private:
        I _size;
        std::vector<T> _data;
        std::vector<I> _reuse;
        std::vector<bool> _valid;
    };

    template <typename I, typename T>
    class index_map<I, T>::iterator {
        friend class index_map<I, T>;
        friend class index_map<I, T>::const_iterator;
    public:
        // Construction
        iterator() = delete;
        iterator(const iterator& other) = default;

        /// <summary>
        /// Retrieves the underlying index of the iterator.
        /// </summary>
        /// <returns>The underlying index.</returns>
        constexpr I idx() const { return _idx; }

        // Dereference operator
        constexpr T& operator*() { return _map[_idx]; }
        constexpr const T& operator*() const { return _map[_idx]; }

        // Assignment operator
        constexpr iterator& operator=(const iterator& other) {
            assert(&_map == &other._map);
            _idx = other._idx;
            return *this;
        }

        // Increment operator
        constexpr iterator& operator++() {
            while (++_idx != _map._valid.size()) if (_map._valid[_idx]) { return *this; }
            _idx = null;
            return *this;
        }
        constexpr iterator operator++(int) {
            I old = _idx;
            ++(*this);
            return iterator(_map, old);
        }

        // Decrement operator
        constexpr iterator& operator--() {
            while (--_idx != null) if (_map._valid[_idx]) { return *this; }
            return *this;
        }
        constexpr iterator operator--(int) {
            I old = _idx;
            --(*this);
            return iterator(_map, old);
        }

        // Comparison operators
        template <typename it>
        constexpr bool operator==(const it& other) const {
            static_assert(std::is_same<it, iterator>::value ||
                          std::is_same<it, const_iterator>::value);
            return &_map == &other._map && _idx == other._idx;
        }
        template <typename it>
        constexpr bool operator!=(const it& other) const {
            static_assert(std::is_same<it, iterator>::value ||
                          std::is_same<it, const_iterator>::value);
            return !(*this == other);
        }

    private:
        constexpr iterator(index_map& map, I idx): _map(map), _idx(idx) { }
        index_map& _map;
        I _idx;
    };

    template <typename I, typename T>
    class index_map<I, T>::const_iterator {
        friend class index_map<I, T>;
        friend class index_map<I, T>::iterator;
    public:
        // Construction
        constexpr const_iterator() = delete;
        constexpr const_iterator(const iterator& other): _map(other._map), _idx(other._idx) { }
        constexpr const_iterator(const const_iterator& other) = default;

        /// <summary>
        /// Retrieves the underlying index of the iterator.
        /// </summary>
        /// <returns>The underlying index.</returns>
        constexpr I idx() const { return _idx; }

        // Dereference operator
        constexpr const T& operator*() const { return _map[_idx]; }

        // Assignment operator
        template <typename it>
        constexpr const_iterator& operator=(const it& other) {
            assert(&_map == &other._map);
            _idx = other._idx;
            return *this;
        }

        // Increment operator
        constexpr const_iterator& operator++() {
            while (++_idx != _map._valid.size()) if (_map._valid[_idx]) { return *this; }
            _idx = null;
            return *this;
        }
        constexpr const_iterator operator++(int) {
            I old = _idx;
            ++(*this);
            return const_iterator(_map, old);
        }

        // Decrement operator
        constexpr const_iterator& operator--() {
            while (--_idx != null) if (_map._valid[_idx]) { return *this; }
            return *this;
        }
        constexpr const_iterator operator--(int) {
            I old = _idx;
            --(*this);
            return const_iterator(_map, old);
        }

        // Comparison operators
        template <typename it>
        constexpr bool operator==(const it& other) const {
            static_assert(std::is_same<it, iterator>::value ||
                          std::is_same<it, const_iterator>::value);
            return &_map == &other._map && _idx == other._idx;
        }
        template <typename it>
        constexpr bool operator!=(const it& other) const {
            static_assert(std::is_same<it, iterator>::value ||
                          std::is_same<it, const_iterator>::value);
            return &_map == &other._map && _idx == other._idx;
        }

    private:
        constexpr const_iterator(const index_map& map, I idx): _map(map), _idx(idx) { }
        const index_map& _map;
        I _idx;
    };

}

#endif
