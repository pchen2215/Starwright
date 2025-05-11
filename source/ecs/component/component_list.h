#ifndef __COMPONENT_LIST_H__
#define __COMPONENT_LIST_H__

#include "types/include.h"
#include "../entity.h"

/// <summary>
/// Abstract interface for ComponentLists.
/// </summary>
class iComponentList {
public:
    virtual ~iComponentList() = default;

    /// <summary>
    /// Deletes the component in the list owned by the specified entity.
    /// This is the virtual interface method for deletion and should not be
    /// called over ComponentList::erase().
    /// </summary>
    /// <param name="e">The entity whose component to erase.</param>
    virtual void delete_entity(Entity e) = 0;

    /// <summary>
    /// Deletes all components from the list.
    /// </summary>
    virtual void clear() = 0;
};

/// <summary>
/// A ComponentList stores all component data for a specific component.
/// ComponentList will only handle the insertion and deletion of data from the list.
/// To read or modify entries, ComponentList::View or ComponentList::WriteView should be used.
/// </summary>
/// <typeparam name="C">The component whose data the list contains.</typeparam>
template <typename C>
class ComponentList: public iComponentList {
    static_assert(std::derived_from<C, GenericComponent>);
    static_assert(!std::is_same<C, GenericComponent>::value);
public:
    /// <summary>
    /// A view of a ComponentList. Provides only read access.
    /// </summary>
    class View;

    /// <summary>
    /// A writable view of a ComponentList. 
    /// Allows modification of entries, but not insertion or deletion.
    /// </summary>
    class WriteView;

    /// <summary>
    /// Getter for number of components.
    /// </summary>
    /// <returns>The number of components in the list.</returns>
    size_t size() const;

    /// <summary>
    /// Gets a read-only view of the list.
    /// </summary>
    /// <returns>A read-only view of the list.</returns>
    View get_view();

    /// <summary>
    /// Gets a writable view of the list.
    /// </summary>
    /// <returns>A writable view of the list.</returns>
    WriteView get_write_view();

    /// <summary>
    /// Adds a component to the list.
    /// </summary>
    /// <param name="c">The component to insert into the list.</param>
    /// <returns>The component data that was inserted into the list.</returns>
    C& insert(const C& c);

    /// <summary>
    /// Deletes the component owned by the specified entity.
    /// </summary>
    /// <param name="e">The entity whose component to erase.</param>
    void erase(Entity e);

    /// <summary>
    /// Deletes the component owned by the specified entity.
    /// This is the virtual interface method for deletion and should not be
    /// called over ComponentList::erase().
    /// </summary>
    /// <param name="e">The entity whose component to erase.</param>
    void delete_entity(Entity e) override;

    /// <summary>
    /// Deletes all components from the list.
    /// </summary>
    void clear() override;
private:
    std::vector<C> _list;
    std::unordered_map<Entity, size_t> _etoi;
};

template <typename C>
class ComponentList<C>::View {
    friend class ComponentList<C>;
public:
    /// <summary>
    /// Getter for number of components.
    /// </summary>
    /// <returns>The number of components in the list.</returns>
    size_t size() const;

    /// <summary>
    /// Getter for component of specific entity.
    /// </summary>
    /// <param name="e">The entity whose component to get.</param>
    /// <returns>The component data of the entity.</returns>
    const C& get(Entity e);

    const C& operator[](size_t i);
private:
    View(const ComponentList<C>& cl);
    const ComponentList<C>& _cl;
};

template <typename C>
class ComponentList<C>::WriteView {
    friend class ComponentList<C>;
public:
    /// <summary>
    /// Getter for number of components.
    /// </summary>
    /// <returns>The number of components in the list.</returns>
    size_t size() const;

    /// <summary>
    /// Getter for component of specific entity.
    /// </summary>
    /// <param name="e">The entity whose component to get.</param>
    /// <returns>The component data of the entity.</returns>
    C& get(Entity e);

    C& operator[](size_t i);
private:
    WriteView(ComponentList<C>& cl);
    ComponentList<C>& _cl;
};

/* Templated Function Definition */

template <typename C>
size_t ComponentList<C>::size() const {
    return _list.size();
}

template <typename C>
ComponentList<C>::View ComponentList<C>::get_view() {
    return View(*this);
}

template <typename C>
ComponentList<C>::WriteView ComponentList<C>::get_write_view() {
    return WriteView(*this);
}

template <typename C>
C& ComponentList<C>::insert(const C& c) {
    assert(0 <= c.entity && c.entity < ENTITY_LIMIT);
    assert(!_etoi.contains(c.entity));
    _etoi[c.entity] = _list.size();
    _list.push_back(c);
    return _list.back();
}

template <typename C>
void ComponentList<C>::erase(Entity e) {
    assert(0 <= e && e < ENTITY_LIMIT);
    if (_etoi.contains(e)) {
        size_t i = _etoi[e];
        size_t j = _list.size() - 1;
        // Edge case for deleting last item
        if (i == j) {
            _list.pop_back();
            _etoi.erase(e);
        } else {
            // Move last item to i
            _list[i] = _list.back();
            _list.pop_back();
            // Update index map
            _etoi[_list[i].entity] = i;
            _etoi.erase(e);
        }
    }
}

template <typename C>
void ComponentList<C>::delete_entity(Entity e) {
    assert(0 <= e && e < ENTITY_LIMIT);
    erase(e);
}

template <typename C>
void ComponentList<C>::clear() {
    _list.clear();
    _etoi.clear();
}

template <typename C>
size_t ComponentList<C>::View::size() const {
    return _cl.size();
}

template <typename C>
const C& ComponentList<C>::View::get(Entity e) {
    return _cl._list[_cl._etoi[e]];
}

template <typename C>
const C& ComponentList<C>::View::operator[](size_t i) {
    return _cl._list[i];
}

template <typename C>
ComponentList<C>::View::View(const ComponentList<C>& cl): _cl(cl) { }

template <typename C>
size_t ComponentList<C>::WriteView::size() const {
    return _cl.size();
}

template <typename C>
C& ComponentList<C>::WriteView::get(Entity e) {
    return _cl._list[_cl._etoi[e]];
}

template <typename C>
C& ComponentList<C>::WriteView::operator[](size_t i) {
    return _cl._list[i];
}

template <typename C>
ComponentList<C>::WriteView::WriteView(ComponentList<C>& cl): _cl(cl) { }

#endif
