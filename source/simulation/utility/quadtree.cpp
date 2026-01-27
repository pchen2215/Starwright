#include "quadtree.h"
#include "simulation/context/move_context.h"

constexpr int NODE_LIMIT = 50;

void Quadtree::initialize(const ctx::MoveStorage& storage, arcl::rectd area) {
    assert(_nodes.size() == 0);
    get_position = [&storage](uint32 id) { return storage.get_data(id).position; };
    _nodes.emplace(area, NULL_IDX, NULL_IDX, NULL_IDX, 0);
}

const std::vector<uint32>& Quadtree::query(arcl::rectd bbox) const {
    _query_buffer.clear();
    _to_visit.clear();

    // Begin traversing the tree
    _to_visit.push_back(0);
    while (!_to_visit.empty()) {
        idx_t idx = _to_visit.back();
        _to_visit.pop_back();

        // Break traversal if node does not overlap the bounding box
        const tree_node& node = _nodes[idx];
        if (!arcl::intersects(node.bbox, bbox)) { continue; }

        // Check all contained items on leaf nodes
        if (node.is_leaf()) {
            for (idx_t i = node.items; i != NULL_IDX; i = _items[i].next) {
                const item_node& item = _items[i];
                arcl::vec2d pos = get_position(item.id);
                if (arcl::contains(bbox, pos)) { _query_buffer.push_back(item.id); }
            }
        // Otherwise push child nodes onto stack
        } else for (int i = 0; i < 4; i++) {
            _to_visit.push_back(node.children + i);
        }
    }

    // Return
    return _query_buffer;
}

void Quadtree::attach(uint32 id) { percolate(_items.emplace(id).idx()); }

void Quadtree::detach(uint32 id) {
    tree_node& node = _nodes[find_leaf(get_position(id), 0)];
    idx_t i = node.items;
    while (i != NULL_IDX) {
        if (_items[i].id == id) {
            break;
        } else i = _items[i].next;
    }
    remove_from_node(i);
    _items.erase(i);
}

void Quadtree::update() {
    auto it = _items.begin();
    while (it != _items.end()) { percolate(it.key().idx()); }
    rebalance(0);
}

void Quadtree::percolate(idx_t i) {
    item_node& item = _items[i];
    arcl::vec2d pos = get_position(item.id);

    // Find appropriate leaf for the item
    if (item.node != NULL_IDX) {
        const tree_node& node = _nodes[item.node];
        if (arcl::contains(node.bbox, pos) && node.is_leaf()) { return; }
        remove_from_node(i);
        item.node = find_leaf(pos, item.node);
    } else item.node = find_leaf(pos, 0);
    tree_node& node = _nodes[item.node];

    // Add the item to the front of the new node's list
    item.prev = NULL_IDX;
    item.next = node.items;
    node.items = i;
    node.num_items++;
    if (item.next != NULL_IDX) { _items[item.next].prev = i; }
}

void Quadtree::remove_from_node(idx_t i) {
    item_node& item = _items[i];
    tree_node& node = _nodes[item.node];
    if (item.prev != NULL_IDX) {
        _items[item.prev].next = item.next;
    } else node.items = item.next;
    if (item.next != NULL_IDX) { _items[item.next].prev = item.prev; }
    node.num_items--;
}

// revisit (refactor to iteration maybe)
Quadtree::idx_t Quadtree::rebalance(idx_t n) {
    idx_t sum = 0;
    if (!_nodes[n].is_leaf()) {
        for (int i = 0; i < 4; i++) { sum += rebalance(_nodes[n].children + i); }
        if (sum == 0) { destroy_children(n); }
    } else if (_nodes[n].num_items > NODE_LIMIT) {
        partition(n);
        for (int i = 0; i < 4; i++) { sum += rebalance(_nodes[n].children + i); }
    } else sum = _nodes[n].num_items;

    return sum;
}

void Quadtree::partition(idx_t n) {
    make_children(n);
    while (_nodes[n].items != NULL_IDX) { percolate(_nodes[n].items); }
    _nodes[n].num_items = NULL_IDX;
}

void Quadtree::make_children(idx_t n) {
    // Allocate space for children
    _nodes[n].children = _nodes.emplace().idx();
    _nodes.emplace(); // TODO: this relies on undefined behavior in ds::slot_map to work
    _nodes.emplace();
    _nodes.emplace();
    tree_node& node = _nodes[n];

    // Split bounding box
    std::array<arcl::rectd, 4> quadrants = arcl::rect_split4(node.bbox);
    for (uint32 i = 0; i < 4; i++) {
        _nodes[node.children + i] = { quadrants[i], n, NULL_IDX, NULL_IDX, 0 };
    }
}

void Quadtree::destroy_children(idx_t n) {
    tree_node& node = _nodes[n];
    if (!node.is_leaf()) {
        // Destroy grandchildren if children are not leaves
        if (!_nodes[node.children].is_leaf()) {
            destroy_children(node.children);
            destroy_children(node.children + 1);
            destroy_children(node.children + 2);
            destroy_children(node.children + 3);
        }

        // Deallocate space in node array
        for (int i = 0; i < 4; i++) { _nodes.erase(node.children + i); }
        node.children = NULL_IDX;
        node.num_items = 0;
    }
}

Quadtree::idx_t Quadtree::find_leaf(arcl::vec2d pt, idx_t idx) const {
    while (!arcl::contains(_nodes[idx].bbox, pt)) { idx = _nodes[idx].parent; }
    while (!_nodes[idx].is_leaf()) {
        const tree_node& node = _nodes[idx];
        for (idx_t i = node.children; i < node.children + 4; i++) {
            const tree_node& child = _nodes[i];
            if (arcl::contains(child.bbox, pt)) { idx = i; break; }
        }
    }
    return idx;
}
