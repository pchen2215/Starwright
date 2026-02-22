#include "locate_tree.h"
#include "common/constants/async_constants.h"
#include "common/constants/space_constants.h"
#include "simulation/packages/move_package.h"

// =======================================================================================

void sim::util::locate_tree::node::reconstruct(const move_package& pkg) {
    qtree.clear();
    for (const u64 e: entities) {
        qtree.insert(e, pkg[e].position);
    }
}

// =======================================================================================

void sim::util::locate_tree::init_node(const u64 id, const exl::vec2d pos) {
    assert(!_id_to_node.contains(id));

    // Register ID-node association
    _id_to_node[id] = _nodes.size();

    // Create node
    _nodes.emplace_back();
    const exl::rectd area = { pos.x - SYSTEM_RADIUS, pos.y - SYSTEM_RADIUS,
                             SYSTEM_RADIUS * 2, SYSTEM_RADIUS * 2 };
    _nodes.back().qtree.init(area);
}

// =======================================================================================

void sim::util::locate_tree::update(const move_package& pkg, exl::thread_pool* const tp) {
    if (_nodes.empty()) { return; }

    // Process on thread pool if one was provided
    if (tp) {
        const u32 c_count = tp->num_workers() * TH_FACTOR_LOCATE_TREE_UPDATE;
        const u32 c_size = _nodes.size() / c_count;
        exl::parallel_for_each(*tp, _nodes, c_size, [&pkg](node& n) {
            n.reconstruct(pkg);
        });

    // Process on single thread if no thread pool was provided
    } else for (node& n: _nodes) {
        n.reconstruct(pkg);
    }
}

// =======================================================================================
