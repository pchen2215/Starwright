#ifndef COMPONENT_LIST_H
#define COMPONENT_LIST_H

#include "../entity/defines.h"

template <class T>
class ComponentList {
    // TODO: add a static_assert to ensure this is only templated to Components
public:
    /**
     * @returns The number of components in the list.
     **/
    size_t size() const {
        return m_list.size();
    }

    /**
     * @brief Adds an Entity-Component pair to the list.
     * @param e The Entity that owns the Component.
     * @param c The Component to add to the list.
     **/
    void insert(Entity e, T c) {
        assert(!m_etoi.contains(e));
        m_etoi[e] = m_list.size();
        m_itoe[m_list.size()] = e;
        m_list.push_back(c);
    }

    /**
     * @brief Removes the Component of the specified Entity from the list.
     * @param e The Entity whose Component should be removed.
     **/
    void erase(Entity e) {
        if (m_etoi.contains(e)) {
            size_t i = m_etoi[e];
            size_t last = m_list.size() - 1;
            Entity last_entity = m_itoe[last];
            // Move back to i
            m_list[i] = m_list.back();
            m_list.pop_back();
            // Update index maps
            m_etoi.erase(e);
            m_etoi[last_entity] = i;
            m_itoe.erase(last);
            m_itoe[i] = last_entity;
        }
    }

    /**
     * @brief Removes all Components from the list.
     **/
    void clear() {
        m_list.clear();
        m_etoi.clear();
        m_itoe.clear();
    }

    /* ===== Iterators ===== */

    std::vector<T>::iterator begin() {
        return m_list.begin();
    }
    std::vector<T>::reverse_iterator rbegin() {
        return m_list.rbegin();
    }
    std::vector<T>::const_iterator cbegin() const {
        return m_list.cbegin();
    }
    std::vector<T>::iterator end() {
        return m_list.end();
    }
    std::vector<T>::reverse_iterator rend() {
        return m_list.rend();
    }
    std::vector<T>::const_iterator cend() const {
        return m_list.cend();
    }

private:
    std::vector<T> m_list;
    std::unordered_map<Entity, size_t> m_etoi; // Entity to index
    std::unordered_map<size_t, Entity> m_itoe; // index to Entity
};

#endif
