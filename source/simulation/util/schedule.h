#ifndef __SCHEDULE_H
#define __SCHEDULE_H

// =======================================================================================

#include <exl/memory.h>
#include <cassert>
#include <type_traits>

namespace sim::util {

// =======================================================================================
// schedule CLASS DEFINITION
// =======================================================================================

    /// <summary>
    /// sim::util::schedule implements an interface for storing items until retrieval at a
    /// later simulation tick. The stored type T must be trivially destructible.
    /// </summary>
    template <typename T>
    class schedule {
    private: // ==================================================================
        // PRIVATE MEMBERS

        static constexpr u32 INIT_CAP = 8;

    public: // ===================================================================
        // CONSTRUCTORS AND DESTRUCTORS

        // Default constructor
        schedule():
            _data(nullptr), _list_pool(nullptr),
            _alloc(0), _fhead(exl::U32_MAX) { }

        // Delete copy constructor
        schedule(const schedule&) = delete;

        // Delete move constructor
        schedule(schedule&&) = delete;

        // Destructor
        ~schedule() {
            static_assert(std::is_trivially_destructible_v<T>);
            exl::tyfree(_list_pool, _alloc);
        }

        // =======================================================================
        // ITEM SCHEDULING

        /// <summary>
        /// Inserts an item to the front of the queue for the specified tick.
        /// </summary>
        /// <param name="tick">The tick.</param>
        /// <param name="item">The item.</param>
        void insert_item(const u64 tick, const T& item) {
            // Add item to data block
            const u32 i = lp_get();
            std::construct_at(_data + i, item);

            // Prepend item to queue
            const auto it = _map.try_emplace(tick, exl::U32_MAX).first;
            it->second = lp_prepend(it->second, i);
        }

        /// <summary>
        /// Constructs an item in-place at the front of the queue for the
        /// specified tick.
        /// </summary>
        /// <param name="tick">The tick.</param>
        /// <param name="args">The constructor arguments.</param>
        template <typename... Args>
        void emplace_item(const u64 tick, Args&&... args) {
            // Add item to data block
            const u32 i = lp_get();
            std::construct_at(_data + i, std::forward<Args>(args)...);

            // Prepend item to queue
            const auto it = _map.try_emplace(tick, exl::U32_MAX).first;
            it->second = lp_prepend(it->second, i);
        }

        /// <summary>
        /// Attempts to retrieve an item from the queue for the specified tick.
        /// The item will be popped from the queue after retrieval.
        /// </summary>
        /// <param name="tick">The tick to retrieve items from.</param>
        /// <param name="buf">A pointer to a buffer to write the item to.</param>
        /// <returns>true if an item was retrieved from the schedule queue, or
        /// false if the queue for the specified tick is empty.</returns>
        bool get_item(const u64 tick, T* const buf) {
            assert(buf != nullptr);
            const auto it = _map.find(tick);
            if (it == _map.end() || it->second == exl::U32_MAX) {
                return false;
            }

            // Pop and return
            const u32 i = _map[tick];
            std::construct_at(buf, _data[i]);
            _map[tick] = lp_pop(i);
            return true;
        }

        /// <summary>
        /// De-initializes the item queue for the specified tick. The queue must
        /// either not exist or be empty.
        /// </summary>
        /// <param name="tick">The tick.</param>
        void deinit_tick(const u64 tick) {
            const auto it = _map.find(tick);
            if (it != _map.end()) {
                assert(it->second == exl::U32_MAX);
                _map.erase(it);
            }
        }

        // =======================================================================
        // OPERATORS

        // Delete copy assignment operator
        schedule& operator=(const schedule&) = delete;

        // Delete move assignment operator
        schedule& operator=(schedule&&) = delete;

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        // Data
        std::unordered_map<u64, u32> _map;
        T* _data;

        // List pool
        u32* _list_pool;
        u32 _alloc;
        u32 _fhead;

        // =======================================================================
        // MEMORY MANAGEMENT

        /// <summary>
        /// Reallocates the data to larger memory blocks.
        /// </summary>
        /// <param name="cap">The new capacity of the schedule.</param>
        void expand(const u32 cap) {
            assert(_alloc < cap);

            // Allocate and copy data
            static_assert(std::is_trivially_copyable_v<T>);
            T* const new_data = exl::tyalloc<T>(cap);
            u32* const new_list_pool = exl::tyalloc<u32>(cap);
            exl::tycopy(new_data, _data, _alloc);
            exl::tycopy(new_list_pool, _list_pool, _alloc);

            // Extend free list
            for (u32 i = _alloc; i < cap - 1; i++) {
                new_list_pool[i] = i + 1;
            }
            new_list_pool[cap - 1] = _fhead;
            _fhead = _alloc;

            // Replace memory block
            exl::tyfree(_data, _alloc);
            exl::tyfree(_list_pool, _alloc);
            _data = new_data;
            _list_pool = new_list_pool;
            _alloc = cap;
        }

        // =======================================================================
        // LIST POOL OPERATIONS

        /// <summary>
        /// Gets the index of a free slot in the list pool. If the list pool is
        /// full, it will be expanded to add free slots first. The returned slot
        /// in the list pool is guaranteed to contain the value exl::U32_MAX.
        /// </summary>
        /// <returns>The index of the free slot in the list pool.</returns>
        u32 lp_get() {
            if (_fhead == exl::U32_MAX) {
                const u32 cap = _alloc == 0 ? INIT_CAP : _alloc + (_alloc >> 1);
                expand(cap);
            }

            // Pop and return front of free list
            assert(_fhead < _alloc);
            const u32 idx = _fhead;
            _fhead = _list_pool[_fhead];
            _list_pool[idx] = exl::U32_MAX;
            return idx;
        }
        
        /// <summary>
        /// Prepends a node to a list in the list pool.
        /// </summary>
        /// <param name="list">The head of the list.</param>
        /// <param name="n">The index of the node to prepend.</param>
        /// <returns>The new head of the list.</returns>
        u32 lp_prepend(const u32 list, const u32 n) {
            _list_pool[n] = list;
            return n;
        }

        /// <summary>
        /// Pops the first node from a list in the list pool.
        /// </summary>
        /// <param name="list">The head of the list.</param>
        /// <returns>The new head of the list.</returns>
        u32 lp_pop(const u32 list) {
            assert(list != exl::U32_MAX);
            const u32 idx = _list_pool[list];
            _list_pool[list] = _fhead;
            _fhead = list;
            return idx;
        }

    };

}

// =======================================================================================
#endif
