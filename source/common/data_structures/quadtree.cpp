#include "quadtree.h"
#include "common/memory.h"

ds::quadtree::~quadtree() {
    tyfree(_list_pool, _alloc);
}

void ds::quadtree::lp_expand(const u32 cap) {
    assert(_alloc < cap);

    // Allocate new list pool
    listnode* new_list_pool = tyalloc<listnode>(cap);
    tycopy(new_list_pool, _list_pool, _size);

    // Replace memory block
    tyfree(_list_pool, _alloc);
    _list_pool = new_list_pool;
    _alloc = cap;
}
