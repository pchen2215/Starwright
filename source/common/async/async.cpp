#include "async.h"
#include <thread>
#include <mutex>

namespace async {

    struct priv {
        bool running = false;

        // Synchronization
        std::mutex mtx;
        std::condition_variable cv_pool;
        std::condition_variable cv_worker;

        // Workers
        uint8 num_workers = 0;
        uint8 active_workers = 0;
        std::thread* workers = nullptr;
        void worker_loop();

        // Jobs
        std::vector<std::function<void()>> jobs;
    };

    priv __priv;

}

bool async::initialize() {
    // Create worker threads
    __priv.num_workers = std::thread::hardware_concurrency() * 2 / 3;
    __priv.active_workers = __priv.num_workers;
    __priv.workers = new std::thread[__priv.num_workers];

    // Start worker threads
    __priv.running = true;
    for (uint8 i = 0; i < __priv.num_workers; i++) {
        __priv.workers[i] = std::thread(&priv::worker_loop, &__priv);
    }

    // Return
    return true;
}

void async::terminate() {
    std::unique_lock<std::mutex> lock(__priv.mtx);
    __priv.running = false;
    __priv.cv_worker.notify_all();
    lock.unlock();
    for (uint8 i = 0; i < __priv.num_workers; i++) { __priv.workers[i].join(); }
    delete[] __priv.workers;
}

void async::queue_job(const std::function<void()>& job) {
    std::lock_guard<std::mutex> lock(__priv.mtx);
    __priv.jobs.emplace_back(job);
    __priv.cv_worker.notify_one();
}

void async::wait() {
    #define WAIT_CHECK __priv.active_workers == 0 && __priv.jobs.empty()
    std::unique_lock<std::mutex> lock(__priv.mtx);
    if (__priv.active_workers != 0 || !__priv.jobs.empty()) {
        __priv.cv_pool.wait(lock, [&]{ return WAIT_CHECK; });
    }
}

uint8 async::num_workers() { return __priv.num_workers; }

void async::priv::worker_loop() {
    #define WORKER_LOOP_CHECK !running || !jobs.empty()
    std::unique_lock<std::mutex> lock(mtx);
    while (running) {
        active_workers--;
        cv_pool.notify_one();
        cv_worker.wait(lock, [&]{ return WORKER_LOOP_CHECK; });
        active_workers++;
        if (!running) { return; }
        if (!jobs.empty()) {
            auto job = jobs.back();
            jobs.pop_back();

            // Execute job
            lock.unlock();
            job();
            lock.lock();
        }
    }
}
