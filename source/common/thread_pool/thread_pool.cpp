#include "thread_pool.h"

thread_pool::priv thread_pool::_priv;

void thread_pool::initialize() {
    _priv.running = true;
    size_t num_workers = worker_count();
    _priv.workers.reserve(num_workers);
    for (size_t i = 0; i < num_workers; i++) {
        _priv.workers.emplace_back(&thread_pool::work_loop);
    }
}

void thread_pool::terminate() {
    // Kill worker threads
    std::unique_lock<std::mutex> lock(_priv.mtx);
    _priv.running = false;
    _priv.cv_workers.notify_all();
    lock.unlock();
    for (std::thread& worker: _priv.workers) { worker.join(); }

    // Reset to empty pool
    _priv.workers.clear();
    _priv.jobs.clear();
    _priv.remaining_jobs = 0;
}

void thread_pool::wait() {
    std::unique_lock<std::mutex> lock(_priv.mtx);
    if (_priv.remaining_jobs != 0) {
        auto condition = [&priv = _priv] { return priv.remaining_jobs == 0; };
        _priv.cv_pool.wait(lock, condition);
    }
}

size_t thread_pool::worker_count() { return std::thread::hardware_concurrency(); }

void thread_pool::work_loop() {
    std::unique_lock<std::mutex> lock(_priv.mtx);
    while (_priv.running) {
        // Wait until pool is terminated or job is avaliable
        auto condition = [&priv = _priv]() { return !priv.running || !priv.jobs.empty(); };
        _priv.cv_workers.wait(lock, condition);
        if (!_priv.running) { return; }

        // Get avaliable job
        assert(!_priv.jobs.empty());
        std::function<void()> job = std::move(_priv.jobs.back());
        _priv.jobs.pop_back();

        // Execute the job
        lock.unlock();
        job();
        lock.lock();

        // Notify pool that job was finished
        _priv.remaining_jobs--;
        _priv.cv_pool.notify_all();
    }
}
