#ifndef __ECS_H
#define __ECS_H

#include "components/all.h"

// ================================================================================================
// ecs CLASS DEFINITION

class ecs {
public: // ===================================================================================
    // TYPES

    // Entity ID type
    using eid = u32;

    // Registry base class
    class base_registry {
    public:
        virtual ~base_registry() = default;
    };

    // Component registry class
    template <typename T>
    class registry: public base_registry {

    public:

        registry() = default;

    };

    // =======================================================================================
    // OPERATIONS

    ecs() = default;

    // Delete copy ctors
    ecs(const ecs&) = delete;
    ecs(ecs&&) = delete;

    ~ecs() { for (base_registry* pt : _registries) { delete pt; } }

    // Delete assignment operators
    ecs& operator=(const ecs&) = delete;
    ecs& operator=(ecs&&) = delete;

    // Initializes the ECS system
    void init();

    // Creates an entity
    eid create_entity() {
        const eid id = _live_entities.size();
        _live_entities.push_back(true);
        return id;
    }

    // Destroys an entity and its components
    void destroy_entity(const eid id);

    // Adds a component to an entity
    template <typename T>
    void add_component(const eid id, const T& cmp);

    // Removes a component from an entity
    template <typename T>
    void remove_component(const eid id);

    template <typename T>
    registry<T>& get_registry() {
        return *(registry<T>*)(_registries[cmp::id<T>]);
    }

    template <typename T>
    const registry<T>& get_registry() const {
        return *(const registry<T>*)(_registries[cmp::id<T>]);
    }

private: // ==================================================================================

    std::vector<bool> _live_entities;
    std::array<base_registry*, cmp::COUNT> _registries;

};

#endif
