#ifndef __ECS_REGISTRY_H
#define __ECS_REGISTRY_H

#include "components/all.h"

namespace ecs {

// ================================================================================================
// ecs::registry CLASS DEFINITION

    // Entity ID type
    using eid = u32;

    /// <summary>
    /// Unified registry for entities and components in the ECS system
    /// </summary>
    class registry {
    private: // ==============================================================================

        // Container base class
        class base_container {
        public:
            virtual ~base_container() = default;
            virtual void erase(const eid id) = 0;
        };

        // Component container class
        template <typename T>
        class container;

    public: // ===============================================================================

        // Default ctor
        registry() {
            _containers.fill(nullptr);
        }

        // Delete copy ctors
        registry(const registry&) = delete;
        registry(registry&&) = delete;

        ~registry() {
            for (base_container* pt: _containers) {
                delete pt;
            }
        }

        // Delete assignment operators
        registry& operator=(const registry&) = delete;
        registry& operator=(registry&&) = delete;

        // Initializes the ECS system
        void init();

        // ===================================================================================
        // ENTITIES

        // Creates an entity
        eid create_entity() {
            const eid id = _live_entities.size();
            _live_entities.push_back(true);
            _entity_components.push_back(0);
            return id;
        }

        // Destroys an entity and its components
        void destroy_entity(const eid id) {
            _live_entities[id] = false;

            // Clear mask
            u64 mask = _entity_components[id];
            while (mask) {
                u16 bit = std::countr_zero(mask);
                _containers[bit]->erase(id);
                mask &= mask - 1;
            }
            _entity_components[id] = 0;
        }

        // Checks if an entity has a component of the specified type
        template <typename T>
        bool has_component(const eid id) const {
            return _entity_components[id] & ((u64)1 << (u64)cmp::ID<T>);
        }

        template <typename T>
        void insert_component(const eid id, const T& cmp) {
            container<T>& r = get_container<T>();
            r.insert(id, cmp);
            _entity_components[id] |= ((u64)1 << (u64)cmp::ID<T>);
        }

        template <typename T>
        void insert_component(const eid id, T&& cmp) {
            container<T>& r = get_container<T>();
            r.insert(id, std::move(cmp));
            _entity_components[id] |= ((u64)1 << (u64)cmp::ID<T>);
        }

        template <typename T, typename... Args>
        void emplace_component(const eid id, Args&&... args) {
            container<T>& r = get_container<T>();
            r.emplace(id, std::forward<Args>(args)...);
            _entity_components[id] |= ((u64)1 << (u64)cmp::ID<T>);
        }

        // Removes a component from an entity
        template <typename T>
        void remove_component(const eid id) {
            container<T>& r = get_container<T>();
            r.erase(id);
            _entity_components[id] &= ~((u64)1 << (u64)cmp::ID<T>);
        }

        // ===================================================================================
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

    private: // ==============================================================================
        // ENTITIES

        std::vector<bool> _live_entities;
        std::vector<u64> _entity_components;

        // ===================================================================================
        // COMPONENT REGISTRIES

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
    public: // ===============================================================================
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

        // ===================================================================================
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

        // ===================================================================================
        // OPERATIONS

        void insert(const eid id, const T& item) {
            _eid_to_idx[id] = _data.size();
            _idx_to_eid.push_back(id);
            _data.push_back(item);
        }

        void insert(const eid id, T&& item) {
            _eid_to_idx[id] = _data.size();
            _idx_to_eid.push_back(id);
            _data.push_back(std::move(item));
        }

        template <typename... Args>
        void emplace(const eid id, Args&&... args) {
            _eid_to_idx[id] = _data.size();
            _idx_to_eid.push_back(id);
            _data.emplace_back(std::forward<Args>(args)...);
        }

        // Erase the data associated with the entity
        void erase(const eid id) override {
            const u32 idx = _eid_to_idx[id];
            const eid swapped = _idx_to_eid.back();

            if (swapped != id) {
                _data[idx] = std::move(_data.back());
                _idx_to_eid[idx] = swapped;
                _eid_to_idx[swapped] = idx;
            }

            _data.pop_back();
            _idx_to_eid.pop_back();
            _eid_to_idx.erase(id);
        }

        void clear() {
            _data.clear();
            _idx_to_eid.clear();
            _eid_to_idx.clear();
        }

    private: // ==============================================================================

        std::vector<T> _data;
        std::vector<eid> _idx_to_eid;
        std::unordered_map<eid, u32> _eid_to_idx;

    };

// ================================================================================================
// FUNCTION DEFS

    void registry::init() {
        // Create all component registries
        std::apply([this](auto... args) {
            ((_containers[cmp::ID<decltype(args)>] = new container<decltype(args)>), ...);
        }, cmp::type_list());
    }


}

#endif
