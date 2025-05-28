#include "move.h"
#include <future>

void MoveSystem::initialize() {
    while (_move_trees.size() != 6000) { _move_trees.emplace_back(); }
}

void MoveSystem::run() {
    constexpr int NUM_THREADS = 16;

    // Process MoveTree movement
    std::array<std::future<void>, NUM_THREADS - 1> futures;
    size_t chunk = _move_trees.size() / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS - 1; i++) {
        futures[i] = std::async(std::launch::async, &MoveSystem::process_move_trees,
                                this, i * chunk, (i + 1) * chunk);
    }
    process_move_trees((NUM_THREADS - 1) * chunk, _move_trees.size());
    for (const std::future<void>& future: futures) { future.wait(); }

    // Process FTL movement
    // TODO: implement FTL movement
}

void MoveSystem::process_move_trees(size_t begin, size_t end) {
    for (; begin < end; begin++) { _move_trees[begin].process(); }
}
