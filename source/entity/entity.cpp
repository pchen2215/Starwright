#include "entity.h"

EntityCreator::EntityCreator(): _next(0) { }

entity EntityCreator::create() {
    assert(_next != UINT32_MAX);
    if (_recycle.empty()) {
        return _next++;
    } else {
        entity e = _recycle.front();
        _recycle.pop();
        return e;
    }
}

void EntityCreator::destroy(entity e) { _recycle.push(e); }
