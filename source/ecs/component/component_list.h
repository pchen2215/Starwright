#ifndef __COMPONENT_LIST_H__
#define __COMPONENT_LIST_H__

#include "types/include.h"
#include "../entity.h"

class iComponentList {
public:
    virtual ~iComponentList() = default;

    /**
     * @param e The entity whose component should be erased.
     **/
    virtual void delete_entity(Entity e) = 0;

    virtual void clear() = 0;
};

template <typename C>
class ComponentList: public iComponentList {
    static_assert(std::derived_from<C, GenericComponent>);
    static_assert(!std::is_same<C, GenericComponent>::value);
public:
    class View;
    class ConstView;

    /**
     * @returns The number of components in the list.
     **/
    size_t size() const;

    /**
     * @returns A view of the list.
     **/
    View get_view();

    /**
     * @returns A read-only view of the list.
     **/
    ConstView get_const_view();

    /**
     * @param c The component to add to the list.
     * @returns The newly-added component.
     **/
    C& insert(const C& c);

    /**
     * @param e The entity whose component should be erased.
     **/
    void erase(Entity e);

    /**
     * @param e The entity whose component should be erased.
     **/
    void delete_entity(Entity e) override;

    void clear() override;
private:
    std::vector<C> _list;
    std::unordered_map<Entity, size_t> _etoi;
};

template <typename C>
class ComponentList<C>::View {
    friend class ComponentList<C>;
public:
    /**
     * @returns The size of the list.
     **/
    size_t size() const;

    /**
     * @param e The entity whose component of type C to get.
     * @returns The entity's component of type C.
     **/
    C& get(Entity e);

    C& operator[](size_t i);
private:
    View(ComponentList<C>& cl);
    ComponentList<C>& _cl;
};

template <typename C>
class ComponentList<C>::ConstView {
    friend class ComponentList<C>;
public:
    /**
     * @returns The size of the list.
     **/
    size_t size() const;

    /**
     * @param e The entity whose component of type C to get.
     * @returns The entity's component of type C.
     **/
    const C& get(Entity e);

    const C& operator[](size_t i);
private:
    ConstView(const ComponentList<C>& cl);
    const ComponentList<C>& _cl;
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
ComponentList<C>::ConstView ComponentList<C>::get_const_view() {
    return ConstView(*this);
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
C& ComponentList<C>::View::get(Entity e) {
    return _cl._list[_cl._etoi[e]];
}

template <typename C>
C& ComponentList<C>::View::operator[](size_t i) {
    return _cl._list[i];
}

template <typename C>
ComponentList<C>::View::View(ComponentList<C>& cl): _cl(cl) { }

template <typename C>
size_t ComponentList<C>::ConstView::size() const {
    return _cl.size();
}

template <typename C>
const C& ComponentList<C>::ConstView::get(Entity e) {
    return _cl._list[_cl._etoi[e]];
}

template <typename C>
const C& ComponentList<C>::ConstView::operator[](size_t i) {
    return _cl._list[i];
}

template <typename C>
ComponentList<C>::ConstView::ConstView(const ComponentList<C>& cl): _cl(cl) { }

#endif
