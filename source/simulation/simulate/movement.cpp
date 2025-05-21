#include "movement.h"
#include <thread>
#include <future>

/// <summary>
/// Performs orbital updates on a range of the OrbitTree vector.
/// </summary>
/// <param name="ot">The OrbitTree vector.</param>
/// <param name="begin">The beginning of the range (inclusive).</param>
/// <param name="end">The end of the range (exclusive).</param>
static void orbit_update_async(std::vector<OrbitTree>& ot, size_t begin, size_t end);

void simulate::orbit_update(std::vector<OrbitTree>& ot) {
    constexpr int NUM_THREADS = 16;

    // Allocate worker threads
    std::array<std::future<void>, NUM_THREADS - 1> futures;
    size_t chunk = ot.size() / NUM_THREADS;
    for (int i = 0; i < NUM_THREADS - 1; i++) {
        futures[i] = std::async(std::launch::async, orbit_update_async,
                                std::ref(ot), i * chunk, (i + 1) * chunk);
    }

    // Use main thread to help process
    orbit_update_async(ot, (NUM_THREADS - 1) * chunk, ot.size());

    // Wait for threads to finish
    for (int i = 0; i < NUM_THREADS - 1; i++) {
        futures[i].wait();
    }
}

static void orbit_update_async(std::vector<OrbitTree>& ot, size_t begin, size_t end) {
    for (; begin < end; begin++) {
        ot[begin].process();
    }
}
