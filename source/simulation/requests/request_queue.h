#ifndef __REQUEST_QUEUE_H
#define __REQUEST_QUEUE_H

namespace rq {

    template <typename Request>
    class queue {
    public:
        queue() = default;

        /// <summary>
        /// Retrieves the request at the front of the queue.
        /// </summary>
        /// <returns>The request at the front of the queue.</returns>
        Request& front() { return _queue.front(); }

        /// <summary>
        /// Retrieves the request at the front of the queue.
        /// </summary>
        /// <returns>The request at the front of the queue.</returns>
        const Request& front() const { return _queue.front(); }

        /// <summary>
        /// Checks if the queue is empty.
        /// </summary>
        /// <returns>true if the queue is empty, else false.</returns>
        bool empty() const { return _queue.empty(); }

        /// <summary>
        /// Adds a request to the queue.
        /// </summary>
        /// <typeparam name="...Args">The constructor argument types.</typeparam>
        /// <param name="...args">The constructor arguments.</param>
        template <typename... Args>
        void enqueue(Args&&... args) { _queue.emplace(std::forward<Args>(args)...); }

        /// <summary>
        /// Removes the request at the front of the queue.
        /// </summary>
        void dequeue() { _queue.pop(); }

    private:
        std::queue<Request> _queue;
    };

}

#endif
