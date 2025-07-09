#ifndef __ASYNC_H
#define __ASYNC_H

// External headers
#include <functional>

namespace async {

    /// <summary>
    /// Initializes the async system.
    /// </summary>
    void initialize();

    /// <summary>
    /// Terminates the async system.
    /// The thread pool will finish all currently running jobs and
    /// then free all managed threads/resources.
    /// </summary>
    void terminate();

    /// <summary>
    /// Queues a job to be executed by the async system.
    /// </summary>
    /// <param name="job">The job to execute.</param>
    void queue_job(const std::function<void()>& job);

    /// <summary>
    /// Sleeps the current thread until all jobs in the async
    /// system have been completed.
    /// </summary>
    void wait();

    /// <summary>
    /// Retrieves the number of worker threads in the aync system.
    /// </summary>
    /// <returns>The number of worker threads.</returns>
    size_t worker_count();

}

#endif
