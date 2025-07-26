#ifndef __LIST_H
#define __LIST_H

namespace ds {

    template <typename T>
    class list {
        using idx_t = size_t;
        static inline const idx_t null = -1;
    public:
        class iterator;

        constexpr list(): _size(0), _first(null), _last(null), _reuse(null) { }
        constexpr list(const list& other) = default;

        /// <summary>
        /// Inserts a value before a specified position.
        /// </summary>
        /// <param name="val">The value.</param>
        /// <param name="it">An iterator to the position.</param>
        /// <returns>An iterator to the new value.</returns>
        constexpr iterator insert(const T& val, const iterator& it) {
            if (it == end()) { return push_back(val); }
            if (it == begin()) { return push_front(val); }
            node& pos = _data[it._idx];
            node& prev = _data[pos.prev];
            
            idx_t idx = next();
            if (idx == null) {
                _data.emplace_back(it._idx, pos.prev, val);
                idx = _data.size() - 1;
            } else _data[idx] = { it._idx, pos.prev, val };
            pos.prev = idx;
            prev.next = idx;
            _size++;
            return iterator(*this, idx);
        }

        /// <summary>
        /// Erases the value at a given position.
        /// </summary>
        /// <param name="it">An iterator to the position.</param>
        /// <returns>An iterator to the value directly after the erased value.</returns>
        constexpr iterator erase(const iterator& it) {
            if (it._idx == _first) { pop_front(); return begin(); }
            if (it._idx == _last) { pop_back(); return end(); }
            node& node = _data[it._idx];
            if (node.prev != null) { _data[node.prev].next = node.next; }
            if (node.next != null) { _data[node.next].prev = node.prev; }
            _size--;
            iterator next(*this, node.next);
            reuse(it._idx);
            return next;
        }

        /// <summary>
        /// Adds a value to the back of the list.
        /// </summary>
        /// <param name="val">The value.</param>
        /// <returns>An iterator to the new value.</returns>
        constexpr iterator push_back(const T& val) {
            idx_t idx = next();
            if (idx == null) {
                _data.emplace_back(null, _last, val);
                idx = _data.size() - 1;
            } else _data[idx] = { null, _last, val };
            if (_last != null) { _data[_last].next = idx; }
            _last = idx;
            if (_size++ == 0) { _first = idx; }
            return iterator(*this, idx);
        }

        /// <summary>
        /// Adds a value to the front of the list.
        /// </summary>
        /// <param name="val">The value.</param>
        /// <returns>An iterator to the new value.</returns>
        constexpr iterator push_front(const T& val) {
            idx_t idx = next();
            if (idx == null) {
                _data.emplace_back(_first, null, val);
                idx = _data.size() - 1;
            } else _data[idx] = { _first, null, val };
            if (_first != null) { _data[_first].prev = idx; }
            _first = idx;
            if (_size++ == 0) { _last = idx; }
            return iterator(*this, idx);
        }

        /// <summary>
        /// Clears all values from the list.
        /// </summary>
        constexpr void clear() {
            _size = 0;
            _first = _last = _reuse = null;
            _data.clear();
        }

        /// <summary>
        /// Erases the value at the back of the list.
        /// Results in undefined behavior if the list is empty.
        /// </summary>
        constexpr void pop_back() {
            if (_first == _last) { clear(); return; }
            idx_t idx = _first;
            node& node = _data[idx];
            _last = node.prev;
            _data[_last].next = null;
            _size--;
            reuse(idx);
        }

        /// <summary>
        /// Erases the value at the front of the list.
        /// Results in undefined behavior if the list is empty.
        /// </summary>
        constexpr void pop_front() {
            if (_first == _last) { clear(); return; }
            idx_t idx = _first;
            node& node = _data[idx];
            _first = node.next;
            _data[_first].prev = null;
            _size--;
            reuse(idx);
        }

        /// <summary>
        /// Retreives the number of elements in the list.
        /// </summary>
        /// <returns>The number of elements in the list.</returns>
        constexpr size_t size() const { return _size; }

        /// <summary>
        /// Checks if the list ie empty.
        /// </summary>
        /// <returns>true if the list if empty, else false.</returns>
        constexpr bool empty() const { return _size == 0; }

        // Iterators
        constexpr iterator begin() { return iterator(*this, _first); }
        constexpr iterator end() { return iterator(*this, null); }
        constexpr iterator begin() const { return iterator(*this, _first); }
        constexpr iterator end() const { return iterator(*this, null); }

    private:
        size_t _size;
        size_t _first;
        size_t _last;
        size_t _reuse;

        // Data storage
        struct node { idx_t next = null; idx_t prev = null; T val; };
        std::vector<node> _data;

        constexpr void reuse(idx_t idx) { _data[idx] = { _reuse, null }; _reuse = idx; }
        idx_t next() {
            if (_reuse == null) { return null; }
            idx_t idx = _reuse;
            _reuse = _data[idx].next;
            if (_reuse != null) { _data[_reuse].prev = null; }
            return idx;
        }
    };

    template <typename T>
    class list<T>::iterator {
        friend class list<T>;
    public:
        constexpr iterator() = delete;
        constexpr iterator(const iterator& other) = default;

        // Dereference operator
        constexpr T& operator*() { return _list._data[_idx].val; }
        constexpr const T& operator*() const { return _list._data[_idx].val; }

        // Assignment operator
        constexpr iterator& operator=(const iterator& other) {
            assert(&_list == &other._list);
            _idx = other._idx;
            return *this;
        }

        // Increment operator
        constexpr iterator& operator++() { _idx = _list._data[_idx].next; return *this; }
        constexpr iterator operator++(int) {
            idx_t old = _idx;
            _idx = _list._data[_idx].next;
            return iterator(_list, old);
        }

        // Decrement operator
        constexpr iterator& operator--() { _idx = _list._data[_idx].prev; return *this; }
        constexpr iterator operator--(int) {
            idx_t old = _idx;
            _idx = _list._data[_idx].prev;
            return iterator(_list, old);
        }

        // Comparison operators
        constexpr bool operator==(const iterator& other) {
            return &_list == &other._list && _idx == other._idx;
        }
        constexpr bool operator!=(const iterator& other) { return !(*this == other); }

    private:
        constexpr iterator(list& list, idx_t idx): _list(list), _idx(idx) { }

        list& _list;
        idx_t _idx;
    };

}

#endif
