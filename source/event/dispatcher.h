#ifndef __EVENT_DISPATCHER_H
#define __EVENT_DISPATCHER_H

// External headers
#include <functional>
#include <SDL3/SDL.h>

namespace ev {

    class Dispatcher {
        using vfunc_t = std::function<void(void)>;
        using efunc_t = std::function<void(const SDL_Event&)>;
    public:
        Dispatcher() = default;
        Dispatcher(const Dispatcher&) = delete;
        Dispatcher(Dispatcher&&) = delete;

        /// <summary>
        /// Processes an event.
        /// </summary>
        /// <param name="e">The event.</param>
        void process(const SDL_Event& e);

        /// <summary>
        /// Subscribes a function to events of the given type. The subscribed
        /// function will be called once by the dispatcher each time an event of
        /// the provided type is encountered.
        /// </summary>
        /// <param name="type">The SDL_Event type to subscribe to.</param>
        /// <param name="func">The function to subscribe.</param>
        void subscribe(uint32 type, vfunc_t func);

        /// <summary>
        /// Subscribes a function to events of the given type. The subscribed
        /// function will be called once by the dispatcher each time an event of
        /// the provided type is encountered.
        /// </summary>
        /// <param name="type">The SDL_Event type to subscribe to.</param>
        /// <param name="func">The function to subscribe.</param>
        void subscribe(uint32 type, efunc_t func);

        // Delete assignment operators
        Dispatcher& operator=(const Dispatcher&) = delete;
        Dispatcher&& operator=(Dispatcher&&) = delete;

    private:
        std::unordered_map<uint32, std::vector<vfunc_t>> _vsubs;
        std::unordered_map<uint32, std::vector<efunc_t>> _esubs;
    };

}

#endif
