#ifndef __SLOT_MAP_H
#define __SLOT_MAP_H

// External headers
#include <optional>

// Defines
#define NULLVAL UINT32_MAX

namespace ds {

    /// <summary>
    /// ds::slot_key is produced upon element insertion into a slot_map and
    /// is guaranteed to uniquely refer to the inserted element for its
    /// lifetime in the slot_map. It provides access to the underlying index
    /// of the element in the slot_map.
    /// </summary>
    struct slot_key {
        template <typename T>
        friend class slot_map;
    public:
        // Construction
        constexpr slot_key(): _idx(NULLVAL), _ver(NULLVAL) { }
        constexpr slot_key(const slot_key& other) = default;

        /// <summary>
        /// Retrieves the index of the key.
        /// </summary>
        /// <returns>The index of the key.</returns>
        constexpr uint32 idx() const { return _idx; }

        /// <summary>
        /// Checks if the key is the null key.
        /// </summary>
        /// <returns>true if the key is the null key, else false.</returns>
        constexpr bool is_null() const { return _idx == NULLVAL && _ver == NULLVAL; }

        /// <summary>
        /// Transforms the key into the null key.
        /// </summary>
        constexpr void nullify() { _idx = _ver = NULLVAL; }

        // Assignment operator
        constexpr slot_key& operator=(const slot_key& other) = default;

        // Comparison operators
        constexpr bool operator==(const slot_key& other) const = default;
        constexpr bool operator!=(const slot_key& other) const = default;

    private:
        constexpr slot_key(uint32 idx, uint32 ver): _idx(idx), _ver(ver) {}
        uint32 _idx;
        uint32 _ver;
    };

    /// <summary>
    /// ds::slot_map is a random-access data structure that stores elements
    /// sequentially in index-based slots. Upon insertion, elements are
    /// associated with a key that can be used to uniquely retrieve or
    /// erase the element in constant time. The key is guaranteed to uniquely
    /// refer to the associated element for its lifetime in the container.
    /// </summary>
    template <typename T>
    class slot_map {
    public:
        class iterator;
        class const_iterator;

        // Construction
        constexpr slot_map(): _size(0) { }
        constexpr slot_map(const slot_map& other) = default;
        constexpr slot_map(slot_map&& other): _size(other._size) {
            other._size = 0;
            _slots = std::move(other._slots);
            _reuse = std::move(other._reuse);
        }

        /// <summary>
        /// Retrieves an iterator to the first element.
        /// </summary>
        /// <returns>An iterator to the first element.</returns>
        constexpr iterator begin() {
            for (uint32 i = 0; i < _slots.size(); i++) if (_slots[i].has_value()) {
                return iterator(this, i, _slots[i].version());
            }
            return end();
        }

        /// <summary>
        /// Retrieves an iterator to the first element.
        /// </summary>
        /// <returns>An iterator to the first element.</returns>
        constexpr const_iterator begin() const { return cbegin(); }

        /// <summary>
        /// Retrieves an iterator to the first element.
        /// </summary>
        /// <returns>An iterator to the first element.</returns>
        constexpr const_iterator cbegin() const {
            for (uint32 i = 0; i < _slots.size(); i++) if (_slots[i].has_value()) {
                return const_iterator(this, i, _slots[i].version());
            }
            return end();
        }

        /// <summary>
        /// Retrieves an iterator to the element after the last element.
        /// </summary>
        /// <returns>An iterator to the element after the last element.</returns>
        constexpr iterator end() { return iterator(this, slot_key()); }

        /// <summary>
        /// Retrieves an iterator to the element after the last element.
        /// </summary>
        /// <returns>An iterator to the element after the last element.</returns>
        constexpr const_iterator end() const { return cend(); }
        
        /// <summary>
        /// Retrieves an iterator to the element after the last element.
        /// </summary>
        /// <returns>An iterator to the element after the last element.</returns>
        constexpr const_iterator cend() const { return const_iterator(this, slot_key()); }

        /// <summary>
        /// Checks if a given key maps to a valid element in the slot_map.
        /// </summary>
        /// <param name="k">The key.</param>
        /// <returns>true if the key is valid, else false.</returns>
        constexpr bool check_key(slot_key k) const {
            return check_slot(k._idx) && k._ver == _slots[k._idx].version();
        }

        /// <summary>
        /// Checks if the slot at a given index contains a valid element.
        /// </summary>
        /// <param name="idx">The index of the slot.</param>
        /// <returns>true if the slot contains an element, else false.</returns>
        constexpr bool check_slot(uint32 idx) const {
            return idx < _slots.size() && _slots[idx].has_value();
        }

        /// <summary>
        /// Checks if the slot_map is empty.
        /// </summary>
        /// <returns>true if the slot_map has no elements, else false.</returns>
        constexpr bool empty() const { return _size == 0; }

        /// <summary>
        /// Retrieves the number of elements of the slot_map.
        /// </summary>
        /// <returns>The number of elements in the slot_map.</returns>
        constexpr uint32 size() const { return _size; }

        /// <summary>
        /// Increases the capacity of the slot_map to specified number of slots. If the
        /// requested capacity is not greater than the current number of allocated slots,
        /// the function will do nothing.
        /// </summary>
        /// <param name="cap">The desired capacity.</param>
        constexpr void reserve(uint32 cap) {
            if (cap <= _slots.size()) { return; }
            for (uint32 i = capacity(); i < cap; i++) { _reuse.emplace_back(i); }
            _slots.resize(cap);
        }

        /// <summary>
        /// Retrieves the capacity of the slot_map.
        /// </summary>
        /// <returns>The number of empty and non-empty slots currently
        /// allocated by the slot_map.</returns>
        constexpr uint32 capacity() const { return _slots.size(); }

        /// <summary>
        /// Clears all elements from the slot_map.
        /// </summary>
        constexpr void clear() { _size = 0; _slots.clear(); _reuse.clear(); }

        /// <summary>
        /// Inserts an element at the next avaliable slot.
        /// </summary>
        /// <param name="val">The value to insert.</param>
        /// <returns>The key of the new element.</returns>
        constexpr slot_key insert(const T& val) {
            // Get index of avaliable slot
            uint32 idx = next();

            // If the slot already exists just copy the new element into it
            if (idx < _slots.size()) {
                _reuse.pop_back();
                _slots[idx].copy_into_empty(val);
            // Otherwise copy the new element into a new slot
            } else _slots.push_back(val);

            // Update size and return
            _size++;
            return slot_key(idx, _slots[idx].version());
        }

        /// <summary>
        /// Inserts an element at the next avaliable slot.
        /// </summary>
        /// <param name="val">The value to insert.</param>
        /// <returns>The key of the new element.</returns>
        constexpr slot_key insert(T&& val) {
            // Get index of avaliable slot
            uint32 idx = next();

            // If the slot already exists just move the new element into it
            if (idx < _slots.size()) {
                _reuse.pop_back();
                _slots[idx].move_into_empty(std::move(val));
            // Otherwise move the new element into a new slot
            } else _slots.push_back(std::move(val));

            // Update size and return
            _size++;
            return slot_key(idx, _slots[idx].version());
        }

        /// <summary>
        /// Inserts an element at the specified slot. If an element is already
        /// contained there, the existing element will be destructed and overwritten.
        /// </summary>
        /// <param name="idx">The index to insert the value at.</param>
        /// <param name="val">The value.</param>
        /// <returns>The key of the new element.</returns>
        constexpr slot_key insert_at(uint32 idx, const T& val) {
            // Validate provided index
            reserve(idx + 1);
            if (clean_reuse_stack(idx)) { _size++; }

            // Move new element into the slot
            slot& slot = _slots[idx];
            slot.copy_into(val);
            return slot_key(idx, slot.version());
        }

        /// <summary>
        /// Inserts an element at the specified slot. If an element is already
        /// contained there, the existing element will be destructed and overwritten.
        /// </summary>
        /// <param name="idx">The index to insert the value at.</param>
        /// <param name="val">The value.</param>
        /// <returns>The key of the new element.</returns>
        constexpr slot_key insert_at(uint32 idx, T&& val) {
            // Validate provided index
            reserve(idx + 1);
            if (clean_reuse_stack(idx)) { _size++; }

            // Move new element into the slot
            slot& slot = _slots[idx];
            slot.move_into(std::move(val));
            return slot_key(idx, slot.version());
        }

        /// <summary>
        /// Constructs an element in-place at the next avaliable slot.
        /// </summary>
        /// <param name="...args">The constructor arguments.</param>
        /// <returns>The key of the new element.</returns>
        template <typename... Args>
        constexpr slot_key emplace(Args&&... args) {
            // Get index of avaliable slot
            uint32 idx = next();

            // If the slot already exists just emplace the new element into it
            if (idx < _slots.size()) {
                _reuse.pop_back();
                _slots[idx].emplace_into_empty(std::forward<Args>(args)...);
            // Otherwise emplace the new element into a new slot
            } else _slots.emplace_back(std::in_place, std::forward<Args>(args)...);

            // Update size and return
            _size++;
            return slot_key(idx, _slots[idx].version());
        }

        /// <summary>
        /// Constructs an element in-place at the specified slot. If an element is
        /// already contained there, the existing element will be destructed
        /// and overwritten.
        /// </summary>
        /// <param name="idx">The index to insert the value at.</param>
        /// <param name="...args">The constructor arguments.</param>
        /// <returns>The key of the new element.</returns>
        template <typename... Args>
        constexpr slot_key emplace_at(uint32 idx, Args&&... args) {
            // Validate provided index
            reserve(idx + 1);
            if (clean_reuse_stack(idx)) { _size++; }

            // Move new element into the slot
            slot& slot = _slots[idx];
            _slots[idx].emplace_into(std::forward<Args>(args)...);
            return slot_key(idx, slot.version());
        }

        /// <summary>
        /// Erases an element from the slot_map. All keys and iterators that refer
        /// to the element will be invalidated.
        /// </summary>
        /// <param name="it">An iterator to the element to be erased.</param>
        constexpr void erase(iterator it) { assert(it._map == this); erase(it._key); }

        /// <summary>
        /// Erases an element from the slot_map. All keys and iterators that refer
        /// to the element will be invalidated.
        /// </summary>
        /// <param name="k">The key of the element to be erased.</param>
        constexpr void erase(slot_key k) {
            assert(check_key(k) && "Invalid or stale key used for slot_map operation");
            erase(k._idx);
        }

        /// <summary>
        /// Erases an element from the slot_map. All keys and iterators that refer
        /// to the element will be invalidated.
        /// </summary>
        /// <param name="idx"></param>
        constexpr void erase(uint32 idx) {
            slot& slot = _slots[idx];
            slot.reset();
            _reuse.emplace_back(idx);
            _size--;
        }

        // Assignment operator
        constexpr slot_map& operator=(const slot_map& other) = default;
        constexpr slot_map& operator=(slot_map&& other) {
            _size = other._size;
            other._size = 0;
            _slots = std::move(other._slots);
            _reuse = std::move(other._reuse);
            return *this;
        }

        // Subscript operator
        constexpr T& operator[](slot_key k) {
            assert(check_key(k) && "Invalid or stale key used for slot_map operation");
            return (*this)[k._idx];
        }
        constexpr const T& operator[](slot_key k) const {
            assert(check_key(k) && "Invalid or stale key used for slot_map operation");
            return (*this)[k._idx];
        }
        constexpr T& operator[](uint32 idx) { return _slots[idx].value(); }
        constexpr const T& operator[](uint32 idx) const { return _slots[idx].value(); }

    private:
        struct slot;

        // Data
        uint32 _size;
        std::vector<slot> _slots;
        std::vector<uint32> _reuse;

        /// <summary>
        /// Find the next avaliable slot at which a new element can be constructed
        /// without overwriting an existing element.
        /// </summary>
        /// <returns>The index of the next avaliable slot at which a new element
        /// can be constructed without overwriting an existing element.</returns>
        constexpr uint32 next() const { return _reuse.empty() ? _slots.size() : _reuse.back(); }

        /// <summary>
        /// Checks if a slot is contained in the reuse stack and removes it if so.
        /// </summary>
        /// <param name="idx">The index of the slot whose reuse status to update.</param>
        /// <returns>true if the slot was cleaned from the stack, else false.</returns>
        constexpr bool clean_reuse_stack(uint32 idx) {
            auto it = std::find(_reuse.rbegin(), _reuse.rend(), idx);
            if (it != _reuse.rend()) {
                *it = _reuse.back();
                _reuse.pop_back();
                return true;
            }
            return false;
        }
    };



    /// <summary>
    /// ds::slot_map::slot is the basic container for elements stored in a slot_map.
    /// </summary>
    template <typename T>
    struct slot_map<T>::slot {
    public:
        // Construction and destruction
        constexpr slot(): _ver(0), _val(std::nullopt) { }
        constexpr slot(const slot& other) = default;
        constexpr slot(slot&& other) = default;
        constexpr ~slot() = default;

        // Value constuctor
        constexpr slot(const T& val): _ver(0), _val(val) { }
        constexpr slot(T&& val): _ver(0), _val(std::move(val)) { }

        // Variadic in-place constructor
        template <typename... Args>
        constexpr slot(std::in_place_t, Args&&... args):
            _ver(0), _val(std::in_place, std::forward<Args>(args)...) { }
        
        /// <summary>
        /// Retrieves the current data version of the slot.
        /// </summary>
        /// <returns>The version.</returns>
        constexpr uint32 version() const { return _ver; }

        /// <summary>
        /// Checks if the slot contains an element.
        /// </summary>
        /// <returns>true if the slot contains an element, else false.</returns>
        constexpr bool has_value() const { return _val.has_value(); }

        /// <summary>
        /// Retrieves the element contained in the slot.
        /// </summary>
        /// <returns>The contained element.</returns>
        constexpr T& value() { assert(has_value()); return _val.value(); }

        /// <summary>
        /// Retrieves the element contained in the slot.
        /// </summary>
        /// <returns>The contained element.</returns>
        constexpr const T& value() const { assert(has_value()); return _val.value(); }

        /// <summary>
        /// Empties the contained element from the slot, if there is any.
        /// </summary>
        constexpr void reset() { _ver++; _val.reset(); }

        /// <summary>
        /// Copies an lvalue of type T into the slot.
        /// </summary>
        /// <param name="val">The value.</param>
        constexpr void copy_into(const T& val) {
            if (has_value()) { _ver++; }
            _val = val;
        }

        /// <summary>
        /// Copies an lvalue of type T into the slot. This function is a use-case
        /// optimization of copy_into that should be called only when it is certain
        /// that the slot is empty.
        /// </summary>
        /// <param name="val">The value.</param>
        constexpr void copy_into_empty(const T& val) {
            assert(!has_value());
            _val = val;
        }

        /// <summary>
        /// Moves an rvalue of type T into the slot.
        /// </summary>
        /// <param name="val">The value.</param>
        constexpr void move_into(T&& val) {
            if (has_value()) { _ver++; }
            _val = std::move(val);
        }

        /// <summary>
        /// Moves an lvalue of type T into the slot. This function is a use-case
        /// optimization of move_into that should be called only when it is certain
        /// that the slot is empty.
        /// </summary>
        /// <param name="val">The value.</param>
        constexpr void move_into_empty(T&& val) {
            assert(!has_value());
            _val = std::move(val);
        }

        /// <summary>
        /// Constructs an element in-place into the slot.
        /// </summary>
        /// <param name="...args">The constructor arguments.</param>
        template <typename... Args>
        constexpr void emplace_into(Args&&... args) {
            if (has_value()) { _ver++; }
            _val.emplace(std::forward<Args>(args)...);
        }

        /// <summary>
        /// Constructs an element in-place into the slot. This function is a use-case
        /// optimization of emplace_into that should be called only when it is certain
        /// that the slot is empty.
        /// </summary>
        /// <param name="...args">The constructor arguments.</param>
        template <typename... Args>
        constexpr void emplace_into_empty(Args&&... args) {
            assert(!has_value());
            _val.emplace(std::forward<Args>(args)...);
        }

        // Assignment operator
        constexpr slot& operator=(const slot& other) = default;
        constexpr slot& operator=(slot&& other) = default;

    private:
        std::optional<T> _val;
        uint32 _ver;
    };

    /// <summary>
    /// ds::slot_map::iterator provides a traversal interface over slot_map containers.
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
        /// Retrieves the underlying key of the iterator.
        /// </summary>
        /// <returns>The underlying key.</returns>
        constexpr slot_key key() const { return _key; }

        // Assignment operator
        constexpr iterator& operator=(const iterator& other) = default;

        // Increment operator
        constexpr iterator& operator++() {
            assert(*this != _map->end() && "Increment operator called on end()");

            // Move the index of the key forward until non-empty slot found
            while (++_key._idx != _map->_slots.size()) {
                const slot& slot = _map->_slots[_key._idx];
                if (slot.has_value()) {
                    _key._ver = slot.version();
                    return *this;
                }
            }

            // If no non-empty slot was found then set to end()
            _key.nullify();
            return *this;
        }
        constexpr iterator operator++(int) {
            slot_key old = _key;
            ++(*this);
            return iterator(_map, old);
        }

        // Decrement operator
        constexpr iterator& operator--() {
            assert(*this != _map->begin() && "Decrement operator called on begin()");

            // If current iterator is end() move it to the last slot
            if (_key._idx == NULLVAL) { _key._idx = _map->_slots.size(); }

            // Move the index of the key back until non-empty slot found
            while (--_key._idx != NULLVAL) {
                const slot& slot = _map->_slots[_key._idx];
                if (slot.has_value()) {
                    _key._ver = slot.version();
                    return *this;
                }
            }

            // Should not reach here unless called on begin()
            return *this;
        }
        constexpr iterator operator--(int) {
            slot_key old = _key;
            --(*this);
            return iterator(_map, old);
        }

        // Dereference operator
        constexpr T& operator*() { return (*_map)[_key]; }
        constexpr const T& operator*() const { return (*_map)[_key]; }
        constexpr T* operator->() { return &(**this); }
        constexpr const T* operator->() const { return &(**this); }

        // Comparison operators
        constexpr bool operator==(const iterator& other) const = default;
        constexpr bool operator==(const const_iterator& other) const {
            return _map == other._map && _key == other._key;
        }
        constexpr bool operator!=(const iterator& other) const = default;
        constexpr bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }

    private:
        constexpr iterator(slot_map* map, uint32 idx, uint32 ver):
            _map(map), _key(idx, ver) { }
        constexpr iterator(slot_map* map, slot_key key): _map(map), _key(key) { }
        slot_map* _map;
        slot_key _key;
    };



    /// <summary>
    /// ds::slot_map::const_iterator provides a traversal interface over slot_map containers.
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
        constexpr const_iterator(const iterator& other): _map(other._map), _key(other._key) { }
        constexpr const_iterator(const const_iterator& other) = default;

        /// <summary>
        /// Retrieves the underlying key of the iterator.
        /// </summary>
        /// <returns>The underlying key.</returns>
        constexpr slot_key key() const { return _key; }

        // Assignment operator
        constexpr const_iterator& operator=(const iterator& other) {
            _map = other._map;
            _key = other._key;
            return *this;
        }
        constexpr const_iterator& operator=(const const_iterator& other) = default;
        
        // Increment operator
        constexpr const_iterator& operator++() {
            assert(*this != _map->end() && "Increment operator called on end()");

            // Move the index of the key forward until non-empty slot found
            while (++_key._idx != _map->_slots.size()) {
                const slot& slot = _map->_slots[_key._idx];
                if (slot.has_value()) {
                    _key._ver = slot.version();
                    return *this;
                }
            }

            // If no non-empty slot was found then set to end()
            _key.nullify();
            return *this;
        }
        constexpr const_iterator operator++(int) {
            slot_key old = _key;
            ++(*this);
            return const_iterator(_map, old);
        }

        // Decrement operator
        constexpr const_iterator& operator--() {
            assert(*this != _map->begin() && "Decrement operator called on begin()");

            // If current iterator is end() move it to the last slot
            if (_key._idx == NULLVAL) { _key._idx = _map->_slots.size(); }

            // Move the index of the key back until non-empty slot found
            while (--_key._idx != NULLVAL) {
                const slot& slot = _map->_slots[_key._idx];
                if (slot.has_value()) {
                    _key._ver = slot.version();
                    return *this;
                }
            }

            // Should not reach here unless called on begin()
            return *this;
        }
        constexpr const_iterator operator--(int) {
            slot_key old = _key;
            --(*this);
            return const_iterator(_map, old);
        }

        // Dereference operator
        constexpr const T& operator*() const { return (*_map)[_key]; }
        constexpr const T* operator->() const { return &(**this); }

        // Comparison operators
        constexpr bool operator==(const iterator& other) const {
            return _map == other._map && _key == other._key;
        }
        constexpr bool operator==(const const_iterator& other) const = default;
        constexpr bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
        constexpr bool operator!=(const const_iterator& other) const = default;

    private:
        constexpr const_iterator(const slot_map* map, uint32 idx, uint32 ver):
            _map(map), _key(idx, ver) { }
        constexpr const_iterator(const slot_map* map, slot_key key): _map(map), _key(key) { }
        const slot_map* _map;
        slot_key _key;
    };

}

// Clear defines
#undef NULLVAL

#endif
