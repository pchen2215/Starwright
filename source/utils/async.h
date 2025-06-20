#ifndef __ASYNC_H
#define __ASYNC_H

#include <functional>
#include <future>
#include <thread>

namespace async {

    namespace priv {

        inline int16 __num_workers = 0;
        inline std::future<void>* __workers = nullptr;

        template <typename T, typename F>
        inline void vector_operation(std::vector<T>& vec, F func, size_t begin, size_t end) {
            for (; begin < end; begin++) { func(vec[begin]); }
        }

    }

    /// <summary>
    /// Initializes the async system.
    /// </summary>
    /// <returns>true if the async system was initialized successfully,
    /// else false.</returns>
    inline bool initialize() {
        priv::__num_workers = std::thread::hardware_concurrency() - 1;
        priv::__workers = new std::future<void>[priv::__num_workers];
        return true;
    }

    /// <summary>
    /// Deinitializes the async system.
    /// </summary>
    inline void deinitialize() { delete[] priv::__workers; priv::__workers = nullptr; }

    /// <summary>
    /// Asynchronously calls a function on all elements in a vector.
    /// </summary>
    /// <typeparam name="T">The vector type.</typeparam>
    /// <typeparam name="F">The function type.</typeparam>
    /// <param name="vec">The vector.</param>
    /// <param name="func">The function.</param>
    template <typename T, typename F>
    inline void vector_operation(std::vector<T>& vec, F func) {
        size_t chunk = vec.size() / priv::__num_workers;
        for (int16 i = 0; i < priv::__num_workers; i++) {
            priv::__workers[i] = std::async(std::launch::async, priv::vector_operation<T, F>,
                                            std::ref(vec), func, i * chunk, (i + 1) * chunk);
        }
        priv::vector_operation(vec, func, (priv::__num_workers) * chunk, vec.size());
        for (int16 i = 0; i < priv::__num_workers; i++) { priv::__workers[i].wait(); }
    }

}

#endif
