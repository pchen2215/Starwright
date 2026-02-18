#include "quadtree.h"
#include <ezlib/memory.h>

ds::quadtree::~quadtree() {
    ez::tyfree(_list_pool, _alloc);
}

void ds::quadtree::lp_expand(const u32 cap) {
    assert(_alloc < cap);

    // Allocate new list pool
    listnode* new_list_pool = ez::tyalloc<listnode>(cap);
    ez::tycopy(new_list_pool, _list_pool, _size);

    // Replace memory block
    ez::tyfree(_list_pool, _alloc);
    _list_pool = new_list_pool;
    _alloc = cap;
}
