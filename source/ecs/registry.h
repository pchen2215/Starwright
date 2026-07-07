#ifndef __ECS_REGISTRY_H
#define __ECS_REGISTRY_H

#include "defs.h"
#include "components.h"
#include <bitset>

namespace ecs {

// ================================================================================================
// ecs::registry CLASS DEFINITION

    /// <summary>
    /// Unified registry for entities and components in the ECS system
    /// </summary>
    class registry {
    private: // =========================================================================

        // Container base class
        class base_container {
        public:
            virtual ~base_container() = default;
            virtual void erase(const eid id) = 0;
            virtual void clear() = 0;
            virtual void update_id(const eid id_old, const eid id_new) = 0;
        };

        // Component container class
        template <typename T>
        class container;

    public: // ==========================================================================

        registry();

        ~registry() {
            for (base_container* pt: _containers) { delete pt; }
        }

        registry(const registry&) = delete;
        registry(registry&&) = delete;

        registry& operator=(const registry&) = delete;
        registry& operator=(registry&&) = delete;

        // ==============================================================================
        // ENTITIES

        // Checks if an entity with the given ID exists
        bool exists(const eid id) const {
            if (id < _entities.size()) {
                return _entities[id].any();
            } else return false;
        }

        u32 entity_count() const {
            return _entities.size() - _destroyed.size();
        }

        // Creates an entity
        template <typename... Cmps>
        eid create_entity(Cmps&&... cmps) {
            eid id = NULL_ENT;
            if (_destroyed.empty()) {
                id = _entities.size();
                _entities.emplace_back();
            } else {
                id = _destroyed.back();
                _destroyed.pop_back();
            }

            (emplace_component<std::decay_t<Cmps>>(id, std::forward<Cmps>(cmps)), ...);
            return id;
        }

        // Destroys an entity and its components
        void destroy_entity(const eid id) {
            // Erase all components
            for (u16 i = 0; i < cmp::COUNT; i++) {
                if (_entities[id][i]) {
                    _containers[i]->erase(id);
                }
            }
            _entities[id].reset();
            _destroyed.push_back(id);
        }

        // ==============================================================================
        // COMPONENTS

        template <typename T>
        bool has_component(const eid id) const {
            return _entities[id][cmp::ID<T>];
        }

        template <typename T>
        T& get_component(const eid id) {
            return get_container<T>().get(id);
        }

        template <typename T>
        const T& get_component(const eid id) const {
            return get_container<T>().get(id);
        }

        template <typename T>
        T& insert_component(const eid id, const T& cmp) {
            container<T>& r = get_container<T>();
            _entities[id].set(cmp::ID<T>, true);
            return r.insert(id, cmp);
        }

        template <typename T>
        T& insert_component(const eid id, T&& cmp) {
            using U = std::decay_t<T>;
            container<U>& r = get_container<U>();
            _entities[id].set(cmp::ID<U>, true);
            return r.insert(id, std::move(cmp));
        }

        template <typename T, typename... Args>
        T& emplace_component(const eid id, Args&&... args) {
            container<T>& r = get_container<T>();
            _entities[id].set(cmp::ID<T>, true);
            return r.emplace(id, std::forward<Args>(args)...);
        }

        template <typename T>
        void remove_component(const eid id) {
            container<T>& r = get_container<T>();
            r.erase(id);
            _entities[id].set(cmp::ID<T>, false);
        }

        // ==============================================================================
        // DATA VIEWS

        template <typename T>
        struct view {
            T* begin = nullptr;
            T* end = nullptr;
        };

        template <typename T>
        struct const_view {
            const T* begin = nullptr;
            const T* end = nullptr;
        };

        template <typename T>
        view<T> get_view() {
            container<T>& r = get_container<T>();
            return { r.begin(), r.end() };
        }

        template <typename T>
        const_view<T> get_view() const {
            return get_const_view<T>();
        }

        template <typename T>
        const_view<T> get_const_view() const {
            const container<T>& r = get_container<T>();
            return { r.begin(), r.end() };
        }

        // ==============================================================================
        // RUNTIME OPERATIONS

        // Clears all data from the registry
        void clear() {
            _destroyed.clear();
            _entities.clear();
            for (base_container* pt: _containers) { pt->clear(); }
        }

        // Reassign entity IDs and returns a map of old IDs to new IDs
        std::unordered_map<eid, eid> compress_ids() {
            std::unordered_map<eid, eid> map;

            for (eid i = 0; i < _entities.size(); i++) {
                if (exists(i)) { continue; }

                for (eid j = i + 1; j < _entities.size(); j++) {
                    if (!exists(j)) { continue; }

                    _entities[i] = _entities[j];
                    _entities[j].reset();

                    for (u16 k = 0; k < _entities[i].size(); k++) {
                        if (_entities[i][k]) {
                            _containers[k]->update_id(j, i);
                        }
                    }
                    map[j] = i;
                    break;
                }
            }

            _entities.resize(map.size());
            return map;
        }

    private: // =========================================================================

        std::vector<std::bitset<cmp::COUNT>> _entities;
        std::vector<eid> _destroyed;
        std::array<base_container*, cmp::COUNT> _containers;

        template <typename T>
        container<T>& get_container() {
            return *(container<T>*)(_containers[cmp::ID<T>]);
        }

        template <typename T>
        const container<T>& get_container() const {
            return *(const container<T>*)(_containers[cmp::ID<T>]);
        }

    };

// ================================================================================================
// ecs::registry::container CLASS DEFINITION

    template <typename T>
    class ecs::registry::container: public ecs::registry::base_container {
    public: // ==========================================================================
        // ACCESS

        // Returns the component associated with the entity
        T& get(const eid id) {
            return _data[_eid_to_idx[id]];
        }

        // Returns the component associated with the entity
        const T& get(const u32 id) const {
            return _data[_eid_to_idx[id]];
        }

        u32 size() const {
            return _data.size();
        }

        // ==============================================================================
        // ITERATORS

        using iterator = T*;
        using const_iterator = const T*;

        iterator begin() {
            return _data.data();
        }

        const_iterator begin() const {
            return cbegin();
        }

        const_iterator cbegin() const {
            return _data.data();
        }

        iterator end() {
            return _data.data() + _data.size();
        }

        const_iterator end() const {
            return cend();
        }

        const_iterator cend() const {
            return _data.data() + _data.size();
        }

        // ==============================================================================
        // OPERATIONS

        T& insert(const eid id, const T& item) {
            if (id >= _eid_to_idx.size()) { _eid_to_idx.resize(id + 1); }
            _eid_to_idx[id] = _data.size();
            _idx_to_eid.push_back(id);
            _data.push_back(item);
            return _data.back();
        }

        T& insert(const eid id, T&& item) {
            if (id >= _eid_to_idx.size()) { _eid_to_idx.resize(id + 1); }
            _eid_to_idx[id] = _data.size();
            _idx_to_eid.push_back(id);
            _data.push_back(std::move(item));
            return _data.back();
        }

        template <typename... Args>
        T& emplace(const eid id, Args&&... args) {
            if (id >= _eid_to_idx.size()) { _eid_to_idx.resize(id + 1); }
            _eid_to_idx[id] = _data.size();
            _idx_to_eid.push_back(id);
            return _data.emplace_back(std::forward<Args>(args)...);
        }

        // ==============================================================================
        // OVERRIDES

        // Erase the data associated with the entity
        void erase(const eid id) final {
            const u32 idx = _eid_to_idx[id];
            const eid swapped = _idx_to_eid.back();

            if (swapped != id) {
                _data[idx] = std::move(_data.back());
                _idx_to_eid[idx] = swapped;
                _eid_to_idx[swapped] = idx;
            }

            _data.pop_back();
            _idx_to_eid.pop_back();
        }

        void clear() final {
            _data.clear();
            _idx_to_eid.clear();
            _eid_to_idx.clear();
        }

        void update_id(const eid id_old, const eid id_new) final {
            const u32 idx = _eid_to_idx[id_new] = _eid_to_idx[id_old];
            _idx_to_eid[idx] = id_new;
        }

    private: // =========================================================================

        std::vector<T> _data;
        std::vector<eid> _idx_to_eid;
        std::vector<u32> _eid_to_idx;

    };

// ================================================================================================
// FUNCTION DEFS

    inline registry::registry() {
        std::apply([this](auto... args) {
            ((_containers[cmp::ID<decltype(args)>] = new container<decltype(args)>), ...);
        }, cmp::type_list());
    }

}

#endif
