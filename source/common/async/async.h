#ifndef __ASYNC_H
#define __ASYNC_H

#include <functional>

using uint8 = uint8_t;

namespace async {

    /// <summary>
    /// Initializes the async system.
    /// </summary>
    /// <returns>true if the async system was initialized successfully,
    /// else false.</returns>
    bool initialize();

    /// <summary>
    /// Terminates the async system.
    /// The system will finish executing and active processes and then
    /// free all managed resources.
    /// </summary>
    void terminate();

    /// <summary>
    /// Queues a job to be executed asynchronously by the async system.
    /// </summary>
    /// <param name="job">The job to execute.</param>
    void queue_job(const std::function<void()>& job);

    /// <summary>
    /// Waits until all jobs in the async system have been executed.
    /// </summary>
    void wait();

    /// <summary>
    /// Retrieves the number of worker threads.
    /// </summary>
    /// <returns>The number of worker threads.</returns>
    uint8 num_workers();

}

#endif
