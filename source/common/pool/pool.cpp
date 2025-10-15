#include "pool.h"
#include <condition_variable>
#include <thread>

class Pool {
public:
    Pool(): _running(false), _remaining_jobs(0) { }
    ~Pool() { terminate(); }

    /// <summary>
    /// Initializes the thread pool.
    /// </summary>
    void initialize() {
        _running = true;
        size_t num_workers = pool::worker_count();
        _workers.reserve(num_workers);
        for (size_t i = 0; i < num_workers; i++) {
            _workers.emplace_back(&Pool::work_loop, this);
        }
    }

    /// <summary>
    /// Terminates the thread pool.
    /// The thread pool will finish all currently running jobs and
    /// then free all managed threads/resources.
    /// </summary>
    void terminate() {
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

    /// <summary>
    /// Queues a job to be executed by the thread pool.
    /// </summary>
    /// <param name="job">The job to execute.</param>
    void queue_job(const std::function<void()>& job) {
        std::lock_guard<std::mutex> lock(_mtx);
        _jobs.emplace_back(job);
        _remaining_jobs++;
        _cv_workers.notify_one();
    }

    /// <summary>
    /// Sleeps the current thread until all jobs in the thread
    /// pool have been completed.
    /// </summary>
    void wait() {
        std::unique_lock<std::mutex> lock(_mtx);
        if (_remaining_jobs != 0) {
            auto condition = [this]() { return _remaining_jobs == 0; };
            _cv_pool.wait(lock, condition);
        }
    }

private:
    // Workers
    std::vector<std::thread> _workers;
    void work_loop() {
        std::unique_lock<std::mutex> lock(_mtx);
        while (_running) {
            // Wait until pool is terminated or job is avaliable
            auto condition = [this]() { return !_running || !_jobs.empty(); };
            _cv_workers.wait(lock, condition);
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

    // Jobs
    std::vector<std::function<void()>> _jobs;
    size_t _remaining_jobs;

    // Synchronization
    bool _running;
    std::mutex _mtx;
    std::condition_variable _cv_pool;
    std::condition_variable _cv_workers;
};

static Pool POOL;
void pool::initialize() { POOL.initialize(); }
void pool::terminate() { POOL.terminate(); }
void pool::queue_job(const std::function<void()>& job) { POOL.queue_job(job); }
void pool::wait() { POOL.wait(); }
size_t pool::worker_count() { return std::thread::hardware_concurrency(); }
