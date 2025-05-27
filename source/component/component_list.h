#ifndef __COMPONENT_LIST_H
#define __COMPONENT_LIST_H

#include "entity/entity.h"

template <typename C>
class ComponentList {
public:
    ComponentList() = default;

    /// <summary>
    /// Gets the number of elements in the list.
    /// </summary>
    /// <returns>The number of elements in the list.</returns>
    const size_t size() const { return _list.size(); }

    /// <summary>
    /// Retrieves the component associated with the specified entity.
    /// </summary>
    /// <param name="e">The entity whose component to retrieve.</param>
    /// <returns>The entity's component.</returns>
    C& get(entity e) { return _list[_etoi[e]]; }

    /// <summary>
    /// Retrieves the component associated with the specified entity.
    /// </summary>
    /// <param name="e">The entity whose component to retrieve.</param>
    /// <returns>The entity's component.</returns>
    const C& get(entity e) const { return _list[_etoi.at(e)]; }

    /// <summary>
    /// Retrieves the index of the component associated with the specified entity.
    /// </summary>
    /// <param name="e">The entity whose component's index to retrieve.</param>
    /// <returns>The index of the entity's component.</returns>
    size_t index(entity e) const { return _etoi.at(e); };

    /// <summary>
    /// Checks if the list contains a component associated with the specified entity.
    /// </summary>
    /// <param name="e">The entity whose component to check.</param>
    /// <returns>True if the list contains a component associated with the
    /// entity, false otherwise.</returns>
    bool contains(entity e) const { return _etoi.contains(e); }

    void emplace(entity e, const C& c) {
        
        /// REVISIT:
        /// this is a naive implementation that just pushes back into the
        /// underlying vector. Maybe finding a way to forward arguments to emplace
        /// would be faster.  
        
        assert(!_etoi.contains(e) && "Component belonging to entity already exists");
        _etoi[e] = _list.size();
        _list.push_back(c);
        _itoe.push_back(e);
    }

    /// <summary>
    /// Deletes the component associated with the specified entity.
    /// </summary>
    /// <param name="e">The entity whose component to delete.</param>
    /// <returns>A pair containg the entity whose component was moved as a
    /// result of the erasure and its new index.</returns>
    std::pair<entity, size_t> erase(entity e) {
        assert(_etoi.contains(e) && "Component belonging to entity does not exist.");
        
        /// TODO:
        /// Make sure this function works properly in all cases
        /// - erase back element
        /// - erase front element
        /// - erase only element
        /// - erase middle element
        /// Also maybe see if it can be implemented more efficiently

        std::pair<entity, size_t> moved = { null_entity, -1 };
        if (e != _itoe.back()) {
            size_t i = _etoi[e];
            entity back = _itoe.back();
            // Swap with back element
            _list[i] = _list.back();
            // Update entity-index maps
            _itoe[i] = _itoe.back();
            _etoi[back] = i;
            moved = { back, i };
        }

        // Erase from list and entity-index maps
        _list.pop_back();
        _itoe.pop_back();
        _etoi.erase(e);
        return moved;
    }

    /// <summary>
    /// Deletes all components from the list.
    /// </summary>
    void clear() { _list.clear(); _itoe.clear(); _etoi.clear(); }

    /// <summary>
    /// Gets an iterator pointing to the first component in the list.
    /// </summary>
    /// <returns>An iterator pointing to the first component in the list.</returns>
    std::vector<C>::iterator begin() { return _list.begin(); }

    /// <summary>
    /// Gets an iterator pointing to the end of the list.
    /// </summary>
    /// <returns>An iterator pointing to the end of the list.</returns>
    std::vector<C>::iterator end() { return _list.end(); }

    // Subscript Operator
    C& operator[](size_t i) { return _list[i]; }
    const C& operator[](size_t i) const { return _list[i]; }

private:
    std::vector<C> _list;
    std::vector<entity> _itoe; // index to entity
    std::unordered_map<entity, size_t> _etoi; // entity to index
};

#endif
