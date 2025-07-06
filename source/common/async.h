#ifndef __ASYNC_H
#define __ASYNC_H

#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>

namespace async {

    class Pool {
    public:
        Pool();
        ~Pool();

        /// <summary>
        /// Initializes the thread pool.
        /// </summary>
        void initialize();

        /// <summary>
        /// Terminates the thread pool.
        /// The thread pool will finish all currently running jobs and
        /// then free all managed threads/resources.
        /// </summary>
        void terminate();

        /// <summary>
        /// Queues a job to be executed by the thread pool.
        /// </summary>
        /// <param name="job">The job to execute.</param>
        void queue_job(const std::function<void()>& job);

        /// <summary>
        /// Sleeps the current thread until all jobs in the thread
        /// pool have been completed.
        /// </summary>
        void wait();

        /// <summary>
        /// Retrieves the number of worker threads managed by the pool.
        /// </summary>
        /// <returns>The number of worker threads.</returns>
        size_t num_workers() const;

    private:
        // Workers
        std::vector<std::thread> _workers;
        void work_loop();

        // Jobs
        std::vector<std::function<void()>> _jobs;
        size_t _remaining_jobs;

        // Synchronization
        bool _running;
        std::mutex _mtx;
        std::condition_variable _cv_pool;
        std::condition_variable _cv_workers;
    };

    extern Pool pool;

}

#endif
