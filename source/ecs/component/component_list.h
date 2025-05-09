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
    size_t size() const {
        return _list.size();
    }

    /**
     * @returns A view of the list.
     **/
    View get_view() {
        return View(*this);
    }

    /**
     * @returns A read-only view of the list.
     **/
    ConstView get_const_view() {
        return ConstView(*this);
    }

    /**
     * @param c The component to add to the list.
     * @returns The newly-added component.
     **/
    C& insert(const C& c) {
        assert(0 <= c.entity && c.entity < ENTITY_LIMIT);
        assert(!_etoi.contains(c.entity));
        _etoi[c.entity] = _list.size();
        _list.push_back(c);
        return _list.back();
    }

    /**
     * @param e The entity whose component should be erased.
     **/
    void erase(Entity e) {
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

    /**
     * @param e The entity whose component should be erased.
     **/
    void delete_entity(Entity e) override {
        assert(0 <= e && e < ENTITY_LIMIT);
        erase(e);
    }

    /**
     * @brief Removes all components from the list.
     **/
    void clear() override {
        _list.clear();
        _etoi.clear();
    }

private:
    std::vector<C> _list;
    std::unordered_map<Entity, size_t> _etoi;
};

template <typename C>
class ComponentList<C>::View {
    friend class ComponentList<C>;
public:
    size_t size() const {
        return _cl.size();
    }

    C& get(Entity e) {
        return _cl._list[_cl._etoi[e]];
    }

    C& operator[](size_t i) {
        return _cl._list[i];
    }

private:
    View(ComponentList<C>& cl): _cl(cl) { }
    ComponentList<C>& _cl;
};

template <typename C>
class ComponentList<C>::ConstView {
    friend class ComponentList<C>;
public:
    size_t size() const {
        return _cl.size();
    }

    const C& get(Entity e) {
        return _cl._list[_cl._etoi[e]];
    }

    const C& operator[](size_t i) {
        return _cl._list[i];
    }

private:
    ConstView(const ComponentList<C>& cl): _cl(cl) { }
    const ComponentList<C>& _cl;
};

#endif
