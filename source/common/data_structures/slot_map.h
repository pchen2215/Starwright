#ifndef __SLOT_MAP_H
#define __SLOT_MAP_H

#include "common/memory.h"
#include <algorithm>
#include <cassert>
#include <type_traits>

namespace ds {

// ================================================================================================
// FORWARD DECLARATIONS
    
    template <typename T>
    class slot_map;

    /// <summary>
    /// Swaps the contents of two slot_maps.
    /// </summary>
    /// <param name="a">The first slot_map.</param>
    /// <param name="b">The second slot_map.</param>
    template <typename T>
    void swap(slot_map<T>& a, slot_map<T>& b);

// ================================================================================================
// slot_map CLASS DEFINITION

    template <typename T>
    class slot_map {
    private: // ==============================================================================
        // FRIEND DECLARATIONS

        friend void swap<T>(slot_map&, slot_map&);
    
    private: // ==============================================================================
        // PRIVATE MEMBERS

        struct slot {
            u32 idx;
            u32 gen;
        };

        // The # of slots to reserve when inserting to an empty container
        static constexpr u32 INIT_CAP = 8;

    public: // ===============================================================================
        // PUBLIC MEMBER TYPES

        class key;
        using iterator = T*;
        using const_iterator = const T*;

        // ==============================================================================
        // CONSTRUCTORS AND DESTRUCTOR

        // Default constructor
        slot_map():
            _data(nullptr), _itos(nullptr), _slots(nullptr),
            _alloc(0), _size(0), _slist(U32_MAX) { }

        // Copy constructor
        slot_map(const slot_map& sm):
            _data(nullptr), _itos(nullptr), _slots(nullptr),
            _alloc(0), _size(0), _slist(U32_MAX) {
            if (sm.empty()) { return; }

            // Allocate memory
            _alloc = sm._alloc;
            _size = sm._size;
            _data = tyalloc<T>(_alloc);
            _itos = tyalloc<u32>(_alloc);
            _slots = tyalloc<slot>(_alloc);

            // Copy data
            if constexpr (!std::is_trivially_copyable_v<T>) {
                for (u32 i = 0; i < _size; i++) {
                    std::construct_at(_data + i, sm._data[i]);
                }
            } else tycopy(_data, sm._data, _size);
            tycopy(_itos, sm._itos, _size);
            tycopy(_slots, sm._slots, _alloc);
        }

        // Move constructor
        slot_map(slot_map&& sm) noexcept:
            _data(sm._data), _itos(sm._itos), _slots(sm._slots),
            _alloc(sm._alloc), _size(sm._size), _slist(sm._slist) {

            // Reset other slot_map to empty state
            sm._data = nullptr;
            sm._itos = nullptr;
            sm._slots = nullptr;
            sm._alloc = sm._size = 0;
        }

        // Destructor
        ~slot_map() {
            std::destroy_n(_data, _size);
            tyfree(_data, _alloc);
            tyfree(_itos, _alloc);
            tyfree(_slots, _alloc);
        }

        // ==============================================================================
        // ITERATORS

        /// <summary>
        /// Returns an iterator to the beginning of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        iterator begin() {
            return _data;
        }

        /// <summary>
        /// Returns an iterator to the beginning of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator begin() const {
            return cbegin();
        }

        /// <summary>
        /// Returns an iterator to the beginning of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator cbegin() const {
            return _data;
        }

        /// <summary>
        /// Returns an iterator to the end of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        iterator end() {
            return _data + _size;
        }

        /// <summary>
        /// Returns an iterator to the end of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator end() const {
            return cend();
        }

        /// <summary>
        /// Returns an iterator to the end of the container.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_iterator cend() const {
            return _data + _size;
        }

        // ==============================================================================
        // CAPACITY

        /// <summary>
        /// Checks if the container is empty.
        /// </summary>
        /// <returns>true if the container is empty, else false.</returns>
        constexpr bool empty() const {
            return _size == 0;
        }

        /// <summary>
        /// Returns the number of elements in the container.
        /// </summary>
        /// <returns>The size.</returns>
        constexpr u32 size() const {
            return _size;
        }

        // ==============================================================================
        // MODIFIERS

        /// <summary>
        /// Erases the specified element from the container. The provided key
        /// should refer to a valid element in the container.
        /// </summary>
        /// <param name="k">A key to the element to erase.</param>
        void erase(const key k) {
            assert(contains(k));
            u32 s = k.slot();
            slot& sl = _slots[s];

            // Destroy element and mark slot as empty
            const u32 idx = sl.idx;
            std::destroy_at(_data + idx);
            sl.gen++;
            _size--;
            slist_push(s);

            // Move last element to previous index
            if (idx == _size) { return; }
            std::construct_at(_data + idx, std::move(_data[_size]));
            std::destroy_at(_data + _size);
            s = _itos[idx] = _itos[_size];
            _slots[s].idx = idx;
        }

        /// <summary>
        /// Erases all elements from the container.
        /// </summary>
        void clear() {
            for (u32 i = 0; i < _size; i++) {
                std::destroy_at(_data + i);
                const u32 s = _itos[i];
                _slots[s].gen++;
                slist_push(s);
            }
            _size = 0;
        }

        /// <summary>
        /// Inserts an element into the container.
        /// </summary>
        /// <param name="elem">The element to insert.</param>
        /// <returns>A key to the inserted element.</returns>
        key insert(const T& elem) {
            // Find empty slot to use
            const u32 s = slist_get();
            slot& sl = _slots[s];

            // Place element
            assert(_size < _alloc);
            std::construct_at(_data + _size, elem);
            _itos[_size] = s;
            sl.idx = _size;
            _size++;

            // Return key
            return mint_key(s, sl.gen);
        }

        /// <summary>
        /// Inserts an element into the container.
        /// </summary>
        /// <param name="elem">The element to insert.</param>
        /// <returns>A key to the inserted element.</returns>
        key insert(T&& elem) {
            // Find empty slot to use
            const u32 s = slist_get();
            slot& sl = _slots[s];

            // Place element
            assert(_size < _alloc);
            std::construct_at(_data + _size, std::move(elem));
            _itos[_size] = s;
            sl.idx = _size;
            _size++;

            // Return key
            return mint_key(s, sl.gen);
        }

        /// <summary>
        /// Constructs an element in-place inside the container.
        /// </summary>
        /// <param name="...args">The constructor arguments.</param>
        /// <returns>A key to the emplaced element.</returns>
        template <typename... Args>
        key emplace(Args&&... args) {
            // Find empty slot to use
            const u32 s = slist_get();
            slot& sl = _slots[s];

            // Place element
            assert(_size < _alloc);
            std::construct_at(_data + _size, std::forward<Args>(args)...);
            _itos[_size] = s;
            sl.idx = _size;
            _size++;

            // Return key
            return mint_key(s, sl.gen);
        }

        // ==============================================================================
        // ELEMENT LOOKUP

        /// <summary>
        /// Finds the specified element in the container.
        /// </summary>
        /// <param name="k">A key to the element to access.</param>
        /// <returns>An iterator to the element or end() if the key does not refer
        /// to a valid element.</returns>
        iterator find(const key k) {
            const u32 s = k.slot();
            if (_alloc <= s) { return end(); }
            const slot& sl = _slots[s];
            if (sl.gen != k.gen()) { return end(); }
            return _data + sl.idx;
        }

        /// <summary>
        /// Finds the specified element in the container.
        /// </summary>
        /// <param name="k">A key to the element to access.</param>
        /// <returns>An iterator to the element or end() if the key does not refer
        /// to a valid element.</returns>
        const_iterator find(const key k) const {
            const u32 s = k.slot();
            if (_alloc <= s) { return cend(); }
            const slot& sl = _slots[s];
            if (sl.gen != k.gen()) { return cend(); }
            return _data + sl.idx;
        }

        /// <summary>
        /// Checks if the specified element is contained in the map.
        /// </summary>
        /// <param name="k">A key to the element.</param>
        /// <returns>true if the key refers to a valid element in the map, else
        /// false.</returns>
        bool contains(const key k) const {
            const u32 s = k.slot();
            return s < _alloc && _slots[s].gen == k.gen();
        }

        // ==============================================================================
        // ASSIGNMENT OPERATORS

        // Copy and move assignment operator
        slot_map& operator=(slot_map sm) {
            using std::swap;
            swap(*this, sm);
            return *this;
        }

        // ==============================================================================
        // ACCESS OPERATORS

        // Subscript operator
        T& operator[](const key k) {
            assert(contains(k));
            return _data[_slots[k.slot()].idx];
        }

        // Subscript operator
        const T& operator[](const key k) const {
            assert(contains(k));
            return _data[_slots[k.slot()].idx];
        }

    private: // ==============================================================================
        // PRIVATE DATA MEMBERS

        T* _data;
        u32* _itos;
        slot* _slots;
        u32 _alloc;
        u32 _size;
        u32 _slist; // the idx of the first slot in the in-place empty slot list

        // ==============================================================================
        // MEMORY MANAGEMENT

        /// <summary>
        /// Expands the container to the requested capacity.
        /// </summary>
        /// <param name="cap">The new capacity of the container. It must be larger
        /// than the current capacity.</param>
        void expand(const u32 cap) {
            assert(_alloc < cap);
            
            // Allocate new memory
            T* const new_data = tyalloc<T>(cap);
            u32* const new_itos = tyalloc<u32>(cap);
            slot* const new_slots = tyalloc<slot>(cap);

            // Move data
            if (!std::is_trivially_copyable_v<T>) {
                for (u32 i = 0; i < _size; i++) {
                    std::construct_at(new_data + i, std::move(_data[i]));
                    std::destroy_at(_data + i);
                }
            } else tycopy(new_data, _data, _size);
            tycopy(new_itos, _itos, _size);

            // Initialize new slots into the empty slot list
            tycopy(new_slots, _slots, _alloc);
            for (u32 i = _alloc; i < cap - 1; i++) {
                new_slots[i] = { i + 1, 0 };
            }
            new_slots[cap - 1] = { _slist, 0 };
            _slist = _alloc;

            // Replace data
            tyfree(_data, _alloc);
            tyfree(_itos, _alloc);
            tyfree(_slots, _alloc);
            _data = new_data;
            _itos = new_itos;
            _slots = new_slots;
            _alloc = cap;
        }

        // ==============================================================================
        // SLIST OPERATIONS

        /// <summary>
        /// Gets the index of an empty slot. If there are no empty slots, this
        /// function will expand the allocation of the container. The returned
        /// slot will be popped from the list of empty slots.
        /// </summary>
        /// <returns>The index of any empty slot.</returns>
        u32 slist_get() {
            if (_slist == U32_MAX) {
                assert(_size == _alloc);
                const u32 cap = _alloc == 0 ? INIT_CAP : _alloc + (_alloc >> 1);
                expand(cap);
            }
            assert(_slist != U32_MAX);
            const u32 s = _slist;
            _slist = _slots[_slist].idx;
            return s;
        }

        /// <summary>
        /// Adds an empty slot to the in-place empty slot list.
        /// </summary>
        /// <param name="s">The index of the slot to mark as empty.</param>
        void slist_push(const u32 s) {
            slot& sl = _slots[s];
            sl.idx = _slist;
            _slist = s;
        }

        // ==============================================================================
        // KEY OPERATIONS

        /// <summary>
        /// Compresses the slot ID and generation components into a key.
        /// </summary>
        /// <param name="slot">The slot ID component of the key.</param>
        /// <param name="gen">The generation component of the key.</param>
        /// <returns>The key.</returns>
        static constexpr key mint_key(const u32 slot, const u32 gen) {
            return ((u64)gen << 32) | slot;
        }

    };

// ================================================================================================
// slot_map::key CLASS DEFINITION

    template <typename T>
    class slot_map<T>::key {
    public: // ===============================================================================
        // CONSTRUCTORS

        // Delete default constructor
        constexpr key() = delete;

        // Value constructor
        constexpr key(const u64 k):
            _k(k) { }

        // ==============================================================================
        // EXTRACTION FUNCTIONS

        /// <summary>
        /// Extracts the slot component from the key.
        /// </summary>
        /// <returns>The ID of the slot being used to store the element associated
        /// with the key in the containing slot_map.</returns>
        constexpr u32 slot() const {
            return (u32)_k;
        }

        /// <summary>
        /// Extracts the generation component from the key.
        /// </summary>
        /// <returns>The generation counter value of the element associated with
        /// the key in its containing slot.</returns>
        constexpr u32 gen() const {
            return (u32)(_k >> 32);
        }

        // ==============================================================================
        // TYPE CAST OPERATORS

        // u64 cast operator
        constexpr operator u64() const {
            return _k;
        }

    private: // ==============================================================================
        // UNDERLYING U64

        u64 _k;
    
    };

// ================================================================================================
// UTILITY FUNCTIONS

    /// <summary>
    /// Swaps the contents of two slot_maps.
    /// </summary>
    /// <param name="a">The first slot_map.</param>
    /// <param name="b">The second slot_map.</param>
    template <typename T>
    void swap<T>(slot_map<T>& a, slot_map<T>& b) {
        using std::swap;
        swap(a._data, b._data);
        swap(a._itos, b._itos);
        swap(a._slots, b._slots);
        swap(a._alloc, b._alloc);
        swap(a._size, b._size);
        swap(a._slist, b._slist);
    }

}

#endif
