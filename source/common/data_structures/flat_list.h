#ifndef __FLAT_LIST_H
#define __FLAT_LIST_H

#include <initializer_list>

namespace ds {

    /// <summary>
    /// Class flat_list implements a doubly-linked list using an underlying array
    /// and indices instead of nodes and pointers. It provides cache-efficient list
    /// operations but does not not guarantee reference stability or provide any
    /// splicing functionality.
    /// </summary>
    /// <typeparam name="T">The data type.</typeparam>
    template <typename T>
    class flat_list {
        static constexpr size_t null = -1;
    public:
        class iterator;
        class const_iterator;

        // Construction
        constexpr flat_list(): _size(0), _first(null), _last(null), _reuse(null) { }
        constexpr flat_list(const flat_list& other) = default;
        constexpr flat_list(std::initializer_list<T> init):
            _size(init.size()), _first(null), _last(null), _reuse(null) {
            if (auto it = init.begin()) {
                _first = 0;
                _last = init.size() - 1;
                _data.emplace_back(null, null, *it);
                while (++it != init.end()) {
                    _data.back().next = _data.size();
                    _data.emplace_back(_data.size() - 1, null, *it);
                }
            }
        }

        /// <summary>
        /// Increases the capacity of the list to the requested value.
        /// </summary>
        /// <param name="capacity">The new capacity.</param>
        constexpr void reserve(size_t capacity) {
            _data.reserve(capacity);
            if (_reuse == null) {
                _reuse = _data.size();
                _data.emplace_back();
            }
            while (_data.size() < capacity) {
                _data.emplace_back(null, _reuse);
                _reuse = _data.size() - 1;
            }
        }

        /// <summary>
        /// Inserts a value before a specified position.
        /// </summary>
        /// <param name="val">The value.</param>
        /// <param name="it">An iterator to the position.</param>
        /// <returns>An iterator to the new value.</returns>
        constexpr iterator insert(const T& val, const iterator& it) {
            // Handle insertion at front and back
            if (it._idx == _first) { return push_front(val); }
            if (it._idx == null) { return push_back(val); }

            // Handle mid-list insertion
            size_t prev = _data[it._idx].prev;
            size_t idx = allocate(prev, it._idx, val);
            if (prev != null) { _data[prev].next = idx; }
            _data[it._idx].prev = idx;
            return iterator(*this, idx);
        }

        /// <summary>
        /// Erases the value at a given position.
        /// </summary>
        /// <param name="it">An iterator to the position.</param>
        /// <returns>An iterator to the value directly after the erased value.</returns>
        constexpr iterator erase(const iterator& it) {
            // Handle erasure at front and back
            if (it._idx == _first) { pop_front(); return begin(); }
            if (it._idx == _last) { pop_back(); return end(); }

            // Handle mid-list erasure
            node& node = _data[it._idx];
            if (node.prev != null) { _data[node.prev].next = node.next; }
            if (node.next != null) { _data[node.next].prev = node.prev; }
            iterator next(*this, node.next);
            free(it._idx);
            return next;
        }

        /// <summary>
        /// Adds a value to the back of the list.
        /// </summary>
        /// <param name="val">The value.</param>
        /// <returns>An iterator to the new value.</returns>
        constexpr iterator push_back(const T& val) {
            _last = allocate(_last, null, val);
            if (_size == 1) {
                _first = _last;
            } else _data[_data[_last].prev].next = _last;
            return iterator(*this, _last);
        }

        /// <summary>
        /// Adds a value to the front of the list.
        /// </summary>
        /// <param name="val">The value.</param>
        /// <returns>An iterator to the new value.</returns>
        constexpr iterator push_front(const T& val) {
            _first = allocate(null, _first, val);
            if (_size == 1) {
                _last = _first;
            } else _data[_data[_first].next].prev = _first;
            return iterator(*this, _first);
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
        /// </summary>
        constexpr void pop_back() {
            assert(!empty());
            if (_first == _last) { clear(); return; }
            size_t idx = _last;
            _last = _data[idx].prev;
            _data[_last].next = null;
            free(idx);
        }

        /// <summary>
        /// Erases the value at the front of the list.
        /// </summary>
        constexpr void pop_front() {
            assert(!empty());
            if (_first == _last) { clear(); return; }
            size_t idx = _first;
            _first = _data[idx].next;
            _data[_first].prev = null;
            free(idx);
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

        /// <summary>
        /// Retrieves the first element in the list.
        /// </summary>
        /// <returns>The first element in the list.</returns>
        constexpr T& front() { return _data[_first].val; }

        /// <summary>
        /// Retrieves the first element in the list.
        /// </summary>
        /// <returns>The first element in the list.</returns>
        constexpr const T& front() const { return _data[_first].val; }

        /// <summary>
        /// Retrieves the last element in the list.
        /// </summary>
        /// <returns>The last element in the list.</returns>
        constexpr T& back() { return _data[_last].val; }

        /// <summary>
        /// Retrieves the last element in the list.
        /// </summary>
        /// <returns>The last element in the list.</returns>
        constexpr const T& back() const { return _data[_last].val; }

        // Iterators
        constexpr iterator begin() { return iterator(*this, _first); }
        constexpr iterator end() { return iterator(*this, null); }
        constexpr const_iterator begin() const { return const_iterator(*this, _first); }
        constexpr const_iterator end() const { return const_iterator(*this, null); }

        // Assignment operator
        constexpr flat_list& operator=(const flat_list& other) = default;

    private:
        size_t _size;
        size_t _first;
        size_t _last;
        size_t _reuse;

        // Data storage
        struct node { size_t prev = null; size_t next = null; T val; };
        std::vector<node> _data;

        /// <summary>
        /// Allocates a new node in the underlying vector.
        /// Updates the reuse list as necessary. Does not update other nodes.
        /// </summary>
        /// <param name="prev">The index of the previous node.</param>
        /// <param name="next">The index of the next node.</param>
        /// <param name="val">The node's value.</param>
        /// <returns>The index of the new node.</returns>
        constexpr size_t allocate(size_t prev, size_t next, const T& val) {
            _size++;
            if (_reuse == null) {
                _data.emplace_back(prev, next, val);
                return _data.size() - 1;
            } else {
                size_t idx = _reuse;
                _reuse = _data[idx].next;
                _data[idx] = { prev, next, val };
                return idx;
            }
        }

        /// <summary>
        /// Frees an node in the underlying array.
        /// </summary>
        /// <param name="idx">The index of the node to free.</param>
        constexpr void free(size_t idx) { _size--; _data[idx].next = _reuse; _reuse = idx; }
    };

    template <typename T>
    class flat_list<T>::iterator {
        friend class flat_list<T>;
        friend class flat_list<T>::const_iterator;
    public:
        // Construction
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
            size_t old = _idx;
            ++(*this);
            return iterator(_list, old);
        }

        // Decrement operator
        constexpr iterator& operator--() { _idx = _list._data[_idx].prev; return *this; }
        constexpr iterator operator--(int) {
            size_t old = _idx;
            --(*this);
            return iterator(_list, old);
        }

        // Comparison operators
        template <typename I>
        constexpr bool operator==(const I& other) const {
            static_assert(std::is_same<I, iterator>::value ||
                          std::is_same<I, const_iterator>::value);
            return &_list == &other._list && _idx == other._idx;
        }
        template <typename I>
        constexpr bool operator!=(const I& other) const {
            static_assert(std::is_same<I, iterator>::value ||
                          std::is_same<I, const_iterator>::value);
            return !(*this == other);
        }

    private:
        constexpr iterator(flat_list& list, size_t idx): _list(list), _idx(idx) { }
        flat_list& _list;
        size_t _idx;
    };

    template <typename T>
    class flat_list<T>::const_iterator {
        friend class flat_list<T>;
        friend class flat_list<T>::iterator;
    public:
        // Construction
        constexpr const_iterator() = delete;
        constexpr const_iterator(const iterator& other): _list(other._list), _idx(other._idx) { }
        constexpr const_iterator(const const_iterator& other) = default;

        // Dereference operator
        constexpr const T& operator*() const { return _list._data[_idx].val; }

        // Assignment operator
        template <typename it>
        constexpr const_iterator& operator=(const it& other) {
            static_assert(std::is_same<it, iterator>::value ||
                          std::is_same<it, const_iterator>::value);
            assert(&_list == &other._list);
            _idx = other._idx;
            return *this;
        }

        // Increment operator
        constexpr const_iterator& operator++() { _idx = _list._data[_idx].next; return *this; }
        constexpr const_iterator operator++(int) {
            size_t old = _idx;
            ++(*this);
            return iterator(_list, old);
        }

        // Decrement operator
        constexpr const_iterator& operator--() { _idx = _list._data[_idx].prev; return *this; }
        constexpr const_iterator operator--(int) {
            size_t old = _idx;
            --(*this);
            return iterator(_list, old);
        }

        // Comparison operators
        template <typename it>
        constexpr bool operator==(const it& other) const {
            static_assert(std::is_same<it, iterator>::value ||
                          std::is_same<it, const_iterator>::value);
            return &_list == &other._list && _idx == other._idx;
        }
        template <typename it>
        constexpr bool operator!=(const it& other) const {
            static_assert(std::is_same<it, iterator>::value ||
                          std::is_same<it, const_iterator>::value);
            return !(*this == other);
        }

    private:
        constexpr const_iterator(const flat_list& list, size_t idx): _list(list), _idx(idx) { }
        const flat_list& _list;
        size_t _idx;
    };

}

#endif
