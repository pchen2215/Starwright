#ifndef COMPONENT_MANAGER
#define COMPONENT_MANAGER

#include "component_list.h"
#include "types/position.h"
#include "types/move.h"
#include "types/orbital.h"

struct ComponentManager {
    using ComponentKey = const char*;
public:
    /**
     * @brief Default constructor.
     **/
    ComponentManager(): m_count(0) { }

    /**
     * @brief Destructor.
     **/
    ~ComponentManager() {
        for (auto& entry : m_lists) {
            delete entry.second;
        }
    }

    /**
     * @brief Initializes the ComponentManager.
     *
     * Clears all data in the manager.
     **/
    void initialize() {
        clear();
        /* ===== Move Components ===== */
        register_component<MoveComponent>();
        register_component<OrbitalComponent>();
        register_component<PositionComponent>();
    }

    /**
     * @returns The number of Components in the ComponentManager.
     **/
    size_t count() const {
        return m_count;
    }

    /**
     * @returns The ComponentList for the specified Component type C.
     **/
    template <typename C>
    // TODO: add a static_assert to ensure this is only templated to Components
    ComponentList<C>& get_list() {
        ComponentKey key = typeid(C).name();
        assert(m_lists.contains(key) && m_ids.contains(key));
        return *static_cast<ComponentList<C>*>(m_lists[key]);
    }

    /**
     * @returns The ID of the specified Component type C.
     **/
    template <typename C>
    // TODO: add a static_assert to ensure this is only templated to Components
    ComponentID get_id() {
        ComponentKey key = typeid(C).name();
        assert(m_lists.contains(key) && m_ids.contains(key));
        return m_ids[key];
    }

    /**
     * @brief Erases all Components of a specified Entity.
     * @param e The Entity to remove all Components of.
     **/
    void erase_all(Entity e) {
        for (auto& entry : m_lists) {
            entry.second->erase_v(e);
        }
    }

    /**
     * @brief Removes all Components in the manager.
     **/
    void clear() {
        for (auto& entry : m_lists) {
            entry.second->clear();
        }
    }

private:
    ComponentID m_count;
    std::unordered_map<ComponentKey, iComponentList*> m_lists;
    std::unordered_map<ComponentKey, ComponentID> m_ids;

    /**
     * @brief Registers the Component type C to the manager.
     **/
    template <class C>
    void register_component() {
        ComponentKey key = typeid(C).name();
        if (!m_lists.contains(key)) {
            m_lists[key] = new ComponentList<C>();
            m_ids[key] = m_count;
            m_count++;
        }
    }
};

#endif
