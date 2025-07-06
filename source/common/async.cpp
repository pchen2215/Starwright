#include "async.h"

async::Pool async::pool;

async::Pool::Pool(): _running(false), _remaining_jobs(0) { }
async::Pool::~Pool() { terminate(); }

void async::Pool::initialize() {
    _running = true;
    size_t num_workers = std::thread::hardware_concurrency() * 2 / 3;
    _workers.reserve(num_workers);
    for (size_t i = 0; i < num_workers; i++) { _workers.emplace_back(&Pool::work_loop, this); }
}

void async::Pool::terminate() {
    // Kill worker threads
    std::unique_lock<std::mutex> lock(_mtx);
    _running = false;
    _cv_workers.notify_all();
    lock.unlock();
    for (std::thread& worker: _workers) { worker.join(); }

    // Reset to empty pool
    _workers.clear();
    _jobs.clear();
    _remaining_jobs = 0;
}

void async::Pool::queue_job(const std::function<void()>& job) {
    std::lock_guard<std::mutex> lock(_mtx);
    _jobs.emplace_back(job);
    _remaining_jobs++;
    _cv_workers.notify_one();
}

void async::Pool::wait() {
    std::unique_lock<std::mutex> lock(_mtx);
    if (_remaining_jobs != 0) { _cv_pool.wait(lock, [&]{ return _remaining_jobs == 0; }); }
}

void async::Pool::work_loop() {
    std::unique_lock<std::mutex> lock(_mtx);
    while (_running) {
        // Wait until pool is terminated or job is avaliable
        _cv_workers.wait(lock, [&]{ return !_running || !_jobs.empty(); });
        if (!_running) { return; }

        // Get avaliable job
        auto job = _jobs.back();
        _jobs.pop_back();

        // Execute the job
        lock.unlock();
        job();
        lock.lock();

        // Notify pool that job was finished
        _remaining_jobs--;
        _cv_pool.notify_all();
    }
}

size_t async::Pool::num_workers() const { return _workers.size(); }
