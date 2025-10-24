#include "move_tree.h"
#include "move_context.h"

constexpr int NODE_LIMIT = 50;

#define get_position(id) _context->get_component(id).position

MoveTree::MoveTree(): _context(nullptr) { }

void MoveTree::initialize(const MoveContext& context, const AABB& area) {
    assert(_nodes.size() == 0);
    _context = &context;
    _nodes.emplace(area, IDX_NULL, IDX_NULL, IDX_NULL, 0);
}

// revisit (refactor to iteration maybe)
std::vector<id_t> MoveTree::query(const AABB& bbox) const {
    std::vector<id_t> result;
    collect_items(bbox, result, 0);
    return result;
}

void MoveTree::attach(id_t id) { percolate(_items.emplace(id).idx()); }

void MoveTree::detach(id_t id) {
    tree_node& node = _nodes[find_leaf(get_position(id))];
    idx_t i = node.items;
    while (i != IDX_NULL) {
        if (_items[i].id == id) {
            break;
        } else i = _items[i].next;
    }
    remove_from_node(i);
    _items.erase(i);
}

void MoveTree::update() {
    auto it = _items.begin();
    while (it != _items.end()) { percolate(it.get_key().idx()); }
    rebalance(0);
}

void MoveTree::percolate(idx_t i) {
    item_node& item = _items[i];
    const vec2& pos = get_position(item.id);

    // Find appropriate leaf for the item
    if (item.node != IDX_NULL) {
        const tree_node& node = _nodes[item.node];
        if (node.bbox.contains(pos) && node.is_leaf()) { return; }
        remove_from_node(i);
        item.node = find_leaf(pos, item.node);
    } else item.node = find_leaf(pos);
    tree_node& node = _nodes[item.node];

    // Add the item to the front of the new node's list
    item.prev = IDX_NULL;
    item.next = node.items;
    node.items = i;
    node.num_items++;
    if (item.next != IDX_NULL) { _items[item.next].prev = i; }
}

void MoveTree::remove_from_node(idx_t i) {
    item_node& item = _items[i];
    tree_node& node = _nodes[item.node];
    if (item.prev != IDX_NULL) {
        _items[item.prev].next = item.next;
    } else node.items = item.next;
    if (item.next != IDX_NULL) { _items[item.next].prev = item.prev; }
    node.num_items--;
}

// revisit (refactor to iteration maybe)
MoveTree::idx_t MoveTree::rebalance(idx_t n) {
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

void MoveTree::partition(idx_t n) {
    make_children(n);
    while (_nodes[n].items != IDX_NULL) { percolate(_nodes[n].items); }
    _nodes[n].num_items = IDX_NULL;
}

void MoveTree::make_children(idx_t n) {
    // Allocate space for children
    _nodes[n].children = _nodes.emplace().idx();
    _nodes.emplace();
    _nodes.emplace();
    _nodes.emplace();
    tree_node& node = _nodes[n];

    // Split bounding box
    const AABB& bbox = node.bbox;
    const vec2 center = bbox.center();
    AABB quadrant = AABB(bbox.get_corner(AABB::quadrant::TL), center);
    _nodes[node.children] = { quadrant, n, IDX_NULL, IDX_NULL, 0 };
    quadrant = AABB(bbox.get_corner(AABB::quadrant::TR), center);
    _nodes[node.children + 1] = { quadrant, n, IDX_NULL, IDX_NULL, 0 };
    quadrant = AABB(bbox.get_corner(AABB::quadrant::BR), center);
    _nodes[node.children + 2] = { quadrant, n, IDX_NULL, IDX_NULL, 0 };
    quadrant = AABB(bbox.get_corner(AABB::quadrant::BL), center);
    _nodes[node.children + 3] = { quadrant, n, IDX_NULL, IDX_NULL, 0 };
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
        node.children = IDX_NULL;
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

void MoveTree::collect_items(const AABB& bbox, std::vector<id_t>& vec, idx_t n) const {
    const tree_node& node = _nodes[n];
    if (node.is_leaf()) for (idx_t i = node.items; i != IDX_NULL; i = _items[i].next) {
        const item_node& item = _items[i];
        if (bbox.contains(get_position(item.id))) { vec.emplace_back(item.id); }
    } else for (idx_t i = node.children; i < node.children + 4; i++) {
        if (AABB::overlaps(bbox, _nodes[i].bbox)) { collect_items(bbox, vec, i); }
    }
}

bool MoveTree::tree_node::is_leaf() const { return children == IDX_NULL; }
