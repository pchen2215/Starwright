#include "move_tree.h"
#include "move_module.h"

constexpr int NODE_LIMIT = 50;

/// <summary>
/// Retrieves the current position of an entity.
/// </summary>
/// <param name="id">The move id of the entity.</param>
/// <returns>The position of the entity.</returns>
#define get_position(id) _move_module.get_component(id).position

MoveTree::MoveTree(const MoveModule& move_module): _move_module(move_module) { }

void MoveTree::initialize(const BoundingBox& area) {
    assert(_nodes.size() == 0);
    _nodes.insert({ area, null, null, null, 0 });
}

// revisit (refactor to iteration maybe)
std::vector<moveID> MoveTree::query(const BoundingBox& bbox) const {
    std::vector<moveID> result;
    query(bbox, result);
    return result;
}

void MoveTree::query(const BoundingBox& bbox, std::vector<moveID>& vec) const {
    collect_items(bbox, vec, 0);
}

void MoveTree::attach(moveID id) { percolate(_items.insert(item_node{ id })); }

void MoveTree::detach(moveID id) {
    tree_node& node = _nodes[find_leaf(get_position(id))];
    idx_t i = node.items;
    while (i != null) {
        if (_items[i].id == id) {
            break;
        } else i = _items[i].next;
    }
    remove_from_node(i);
    _items.erase(i);
}

void MoveTree::update() {
    for (idx_t i = 0; i < _items.size(); i++) if (_items[i].id != id::null) {
        percolate(i);
    }
    rebalance(0);
}

void MoveTree::percolate(idx_t i) {
    item_node& item = _items[i];
    const vec2& pos = get_position(item.id);

    // Find appropriate leaf for the item
    if (item.node != null) {
        const tree_node& node = _nodes[item.node];
        if (node.bbox.contains(pos) && node.is_leaf()) { return; }
        remove_from_node(i);
        item.node = find_leaf(pos, item.node);
    } else item.node = find_leaf(pos);
    tree_node& node = _nodes[item.node];

    // Add the item to the front of the new node's list
    item.prev = null;
    item.next = node.items;
    node.items = i;
    node.num_items++;
    if (item.next != null) { _items[item.next].prev = i; }
}

void MoveTree::remove_from_node(idx_t i) {
    item_node& item = _items[i];
    tree_node& node = _nodes[item.node];
    if (item.prev != null) {
        _items[item.prev].next = item.next;
    } else node.items = item.next;
    if (item.next != null) { _items[item.next].prev = item.prev; }
    node.num_items--;
}

// revisit (refactor to iteration maybe)
MoveTree::idx_t MoveTree::rebalance(idx_t n) {
    #define node _nodes[n]
    idx_t sum = 0;
    if (!node.is_leaf()) {
        for (int i = 0; i < 4; i++) { sum += rebalance(node.children + i); }
        if (sum == 0) { destroy_children(n); }
    } else if (node.num_items > NODE_LIMIT) {
        partition(n);
        for (int i = 0; i < 4; i++) { sum += rebalance(node.children + i); }
    } else sum = node.num_items;

    return sum;
    #undef node
}

void MoveTree::partition(idx_t n) {
    #define node _nodes[n]
    make_children(n);
    while (node.items != null) { percolate(node.items); }
    node.num_items = null;
    #undef node
}

void MoveTree::make_children(idx_t n) {
    #define node _nodes[n]

    // Allocate space for children
    node.children = _nodes.insert();
    _nodes.insert();
    _nodes.insert();
    _nodes.insert();

    // Split bounding boxes
    const BoundingBox& bbox = node.bbox;
    const vec2 center = bbox.center();
    for (int i = 0; i < 4; i++) {
        BoundingBox::corner corner = static_cast<BoundingBox::corner>(i);
        BoundingBox quadrant({ bbox.get_corner(corner), center });
        _nodes[node.children + i] = { quadrant, n, null, null, 0 };
    }
    #undef node
}

void MoveTree::destroy_children(idx_t n) {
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
        node.children = null;
        node.num_items = 0;
    }
}

MoveTree::idx_t MoveTree::find_leaf(const vec2& pt, idx_t n) const {
    while (!_nodes[n].bbox.contains(pt)) { n = _nodes[n].parent; }
    while (!_nodes[n].is_leaf()) {
        const tree_node& node = _nodes[n];
        for (idx_t i = node.children; i < node.children + 4; i++) {
            const tree_node& child = _nodes[i];
            if (child.bbox.contains(pt)) { n = i; break; }
        }
    }
    return n;
}

void MoveTree::collect_items(const BoundingBox& bbox, std::vector<ID>& vec, idx_t n) const {
    const tree_node& node = _nodes[n];
    if (node.is_leaf()) for (idx_t i = node.items; i != null; i = _items[i].next) {
        const item_node& item = _items[i];
        if (bbox.contains(get_position(item.id))) { vec.emplace_back(item.id); }
    } else for (idx_t i = node.children; i < node.children + 4; i++) {
        if (BoundingBox::overlaps(bbox, _nodes[i].bbox)) { collect_items(bbox, vec, i); }
    }
}

bool MoveTree::tree_node::is_leaf() const { return children == null; }
