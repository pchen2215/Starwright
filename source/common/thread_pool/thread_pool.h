#ifndef __THREAD_POOL_H
#define __THREAD_POOL_H

// External headers
#include <condition_variable>
#include <functional>
#include <thread>

class thread_pool {
public:
    thread_pool() = delete;

    /// <summary>
    /// Initializes the thread pool.
    /// </summary>
    static void initialize();

    /// <summary>
    /// Terminates the thread pool.
    /// The thread pool will finish all currently running jobs and
    /// then free all managed threads/resources.
    /// </summary>
    static void terminate();

    /// <summary>
    /// Queues a job to be executed by the thread pool.
    /// </summary>
    /// <param name="func">The function to execute.</param>
    /// <param name="...args">The arguments for the function.</param>
    template <typename Func, typename... Args>
    static void queue_job(Func&& func, Args&&... args) {
        std::lock_guard<std::mutex> lock(_priv.mtx);
        auto job = [func = std::forward<Func>(func),
                    ...args = std::forward<Args>(args)]() mutable {
            std::invoke(std::move(func), std::move(args)...);
        };
        _priv.jobs.emplace_back(std::move(job));
        _priv.remaining_jobs++;
        _priv.cv_workers.notify_one();
    }

    /// <summary>
    /// Sleeps the current thread until all jobs in the thread
    /// pool have been completed.
    /// </summary>
    static void wait();

    /// <summary>
    /// Retrieves the number of worker threads in the thread pool.
    /// </summary>
    /// <returns>The number of worker threads.</returns>
    static size_t worker_count();

private:
    struct priv {
        // Workers
        std::vector<std::thread> workers;

        // Jobs
        std::vector<std::function<void()>> jobs;
        size_t remaining_jobs = 0;

        // Synchronization
        bool running = false;
        std::mutex mtx;
        std::condition_variable cv_pool;
        std::condition_variable cv_workers;
    };
    static priv _priv;

    static void work_loop();
};

#endif
