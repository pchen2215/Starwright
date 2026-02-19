#include "locator.h"
#include "common/constants/async_constants.h"
#include "simulation/packets/move_packet.h"

// =======================================================================================

void sim::util::locator::node::reconstruct(const move_packet& pkt) {
    qtree.clear();
    for (const u64 e: entities) {
        qtree.insert(e, pkt[e].position);
    }
}

// =======================================================================================

void sim::util::locator::update(const move_packet& pkt, ez::thread_pool* const tp) {
    if (_nodes.empty()) { return; }

    // Process on thread pool if one was provided
    if (tp) {
        const u32 c_count = tp->num_workers() * TH_FACTOR_LOCATOR_UPDATE;
        const u32 c_size = _nodes.size() / c_count;
        ez::parallel_for_each(*tp, _nodes, c_size, [&pkt](node& n) {
            n.reconstruct(pkt);
        });

    // Process on single thread if no thread pool was provided
    } else for (node& n: _nodes) {
        n.reconstruct(pkt);
    }
}

// =======================================================================================
