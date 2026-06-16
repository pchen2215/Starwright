#ifndef __MOVE_PACKAGE_H
#define __MOVE_PACKAGE_H

// =======================================================================================

#include "data/sdat/move.h"
#include "data/sdat/kmove.h"
#include "common/data_structures/slot_map.h"

namespace sim {

// =======================================================================================
// move_package CLASS DECLARATION
// =======================================================================================

    class move_package {
    private: // ==================================================================
        // PRIVATE MEMBERS

        using key_t = ds::slot_map<sdat::move>::key;

        // The max # of kmove data instances the package can store
        static constexpr u64 KMOVE_MAX = 2'000'000;

        // The max # of move data instances the package can store
        static constexpr u64 MOVE_MAX = U32_MAX - KMOVE_MAX;

    public: // ===================================================================
        // PUBLIC MEMBER TYPES

        // An iterator over move data instances
        using move_iterator = ds::slot_map<sdat::move>::iterator;

        // An iterator over const move data instances
        using const_move_iterator = ds::slot_map<sdat::move>::const_iterator;

        // An iterator over kmove data instances
        using kmove_iterator = sdat::kmove*;

        // An iterator over const kmove data instances
        using const_kmove_iterator = const sdat::kmove*;

        // =======================================================================
        // ITERATORS AND RANGES

        /// <summary>
        /// Returns an iterator to the beginning of the move data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        move_iterator move_begin() {
            return _move_data.begin();
        }

        /// <summary>
        /// Returns an iterator to the beginning of the move data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_move_iterator move_begin() const {
            return move_cbegin();
        }

        /// <summary>
        /// Returns an iterator to the beginning of the move data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_move_iterator move_cbegin() const {
            return _move_data.cbegin();
        }

        /// <summary>
        /// Returns an iterator to the end of the move data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        move_iterator move_end() {
            return _move_data.end();
        }

        /// <summary>
        /// Returns an iterator to the end of the move data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_move_iterator move_end() const {
            return move_cend();
        }

        /// <summary>
        /// Returns an iterator to the end of the move data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_move_iterator move_cend() const {
            return _move_data.cend();
        }

        /// <summary>
        /// Returns an iterator to the beginning of the kmove data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        kmove_iterator kmove_begin() {
            return _kmove_data.data();
        }

        /// <summary>
        /// Returns an iterator to the beginning of the kmove data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_kmove_iterator kmove_begin() const {
            return kmove_cbegin();
        }

        /// <summary>
        /// Returns an iterator to the beginning of the kmove data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_kmove_iterator kmove_cbegin() const {
            return _kmove_data.data();
        }

        /// <summary>
        /// Returns an iterator to the end of the kmove data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        kmove_iterator kmove_end() {
            return _kmove_data.data() + _kmove_data.size();
        }

        /// <summary>
        /// Returns an iterator to the end of the kmove data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_kmove_iterator kmove_end() const {
            return kmove_cend();
        }

        /// <summary>
        /// Returns an iterator to the end of the kmove data range.
        /// </summary>
        /// <returns>The iterator.</returns>
        const_kmove_iterator kmove_cend() const {
            return _kmove_data.data() + _kmove_data.size();
        }

        /// <summary>
        /// Returns a vector containing the indices of kmove chunks in the kmove
        /// data range. The chunks are guaranteed to be in contiguous order in the
        /// returned vector.
        /// </summary>
        /// <returns>The vector.</returns>
        const std::vector<u32>& kmove_chunks() const {
            return _kmove_chunks;
        }

        // =======================================================================
        // DATA CREATION AND REMOVAL

        /// <summary>
        /// Adds a move data instance to the package.
        /// </summary>
        /// <param name="pos">The initial position component.</param>
        /// <param name="vel">The initial velocity component.</param>
        /// <returns>The ID of the added instance.</returns>
        u64 add_data(const mat::vec2d pos, const mat::vec2d vel) {
            assert(_move_data.size() < MOVE_MAX);
            const u64 id = to_id(_move_data.emplace(pos, vel));
            _move_ids.insert(id);
            return id;
        }

        /// <summary>
        /// Adds a move data instance to the package.
        /// </summary>
        /// <param name="m">The move data.</param>
        /// <returns>The ID of the added instance.</returns>
        u64 add_data(const sdat::move m) {
            assert(_move_data.size() < MOVE_MAX);
            const u64 id = to_id(_move_data.insert(m));
            _move_ids.insert(id);
            return id;
        }

        /// <summary>
        /// Erases the specified move data from the package. Since kmove data
        /// cannot be removed from the package once added, this function should
        /// never be used to attempt to remove a kmove data instance. This
        /// function should only be used to erase data that is known to exist in
        /// the package.
        /// </summary>
        /// <param name="id"></param>
        void erase_data(const u64 id) {
            assert(!is_kmove(id));
            _move_data.erase(to_key(id));
            _move_ids.erase(id);
        }

        // =======================================================================
        // DATA LOOKUP

        /// <summary>
        /// Accesses the specified move data instance from the package with ID
        /// validity checking.
        /// </summary>
        /// <param name="id">The ID of the move data instance.</param>
        /// <returns>A pointer to the move data instance, or nullptr if the ID
        /// does not refer to valid data in the package.</returns>
        sdat::move* find_data(const u64 id) {
            if (is_kmove(id)) {
                const u32 k = (u32)id;
                return k <= _kmove_data.size() ? &_kmove_data[k].move : nullptr;
            } else return (sdat::move*)_move_data.find(to_key(id));
        }

        /// <summary>
        /// Accesses the specified move data instance from the package with ID
        /// validity checking.
        /// </summary>
        /// <param name="id">The ID of the move data instance.</param>
        /// <returns>A pointer to the move data instance, or nullptr if the ID
        /// does not refer to valid data in the package.</returns>
        const sdat::move* find_data(const u64 id) const {
            if (is_kmove(id)) {
                const u32 k = (u32)id;
                return k <= _kmove_data.size() ? &_kmove_data[k].move : nullptr;
            } else return (const sdat::move*)_move_data.find(to_key(id));
        }

        /// <summary>
        /// Returns an unordered set containing the ID of all active non-kbody
        /// data instances in the package.
        /// </summary>
        /// <returns></returns>
        const std::unordered_set<u64>& move_ids() const {
            return _move_ids;
        }

        // =======================================================================
        // ACCESS OPERATORS

        // Subscript operator
        sdat::move& operator[](const u64 id) {
            const u32 k = (u32)id;
            return is_kmove(id) ? _kmove_data[k].move : _move_data[to_key(id)];
        }

        // Subscript operator
        const sdat::move& operator[](const u64 id) const {
            const u32 k = (u32)id;
            return is_kmove(id) ? _kmove_data[k].move : _move_data[to_key(id)];
        }

        // TEMP
        void test_generate_node(mat::vec2d pos);
        // TEMP

    private: // ==================================================================
        // PRIVATE DATA MEMBERS

        std::unordered_set<u64> _move_ids;
        ds::slot_map<sdat::move> _move_data;
        std::vector<sdat::kmove> _kmove_data;
        std::vector<u32> _kmove_chunks;

        // =======================================================================
        // PACKAGE ID RESOLUTION FUNCTIONS

        /// <summary>
        /// Checks if the specified package ID refers to a kmove data instance.
        /// </summary>
        /// <param name="id">The ID.</param>
        /// <returns>true if the ID refers to a kmove data instance stored by the
        /// package, else false.</returns>
        static constexpr bool is_kmove(const u64 id) {
            return id < KMOVE_MAX;
        }

        /// <summary>
        /// Converts a key of the underling slot_map to a package ID.
        /// </summary>
        /// <param name="key"></param>
        /// <returns></returns>
        static constexpr u64 to_id(const key_t key) {
            assert(key.gen() == key_t(key + KMOVE_MAX).gen());
            return key + KMOVE_MAX;
        }

        /// <summary>
        /// Converts a package ID to a key of the underling slot_map. The ID must
        /// not refer to a special kmove data instance that is also managed by the
        /// package.
        /// </summary>
        /// <param name="id">The ID.</param>
        /// <returns>The key.</returns>
        static constexpr key_t to_key(const u64 id) {
            assert(KMOVE_MAX <= id);
            return id - KMOVE_MAX;
        }

    };

}

// =======================================================================================
#endif
