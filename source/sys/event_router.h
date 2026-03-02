#ifndef __SYSTEM_EVENT_ROUTER_H
#define __SYSTEM_EVENT_ROUTER_H

// =======================================================================================

#include <functional>
#include <SDL3/SDL.h>

namespace sys::evt {

// =======================================================================================
// router CLASS DEFINITION
// =======================================================================================

    class router {
    public: // ===================================================================
        // PUBLIC MEMBER TYPES

        // Subscriber functions with no parameters
        using void_function_t = std::function<void(void)>;

        // Subscriber functions with the event as sole parameter 
        using event_function_t = std::function<void(const SDL_Event&)>;

        // =======================================================================
        // EVENT DISPATCHING

        /// <summary>
        /// Dispatches an event to all subscribers.
        /// </summary>
        /// <param name="e">The event.</param>
        void dispatch(const SDL_Event& e) {
            for (void_function_t& f: _sub_v[e.type]) { f(); }
            for (event_function_t& f: _sub_e[e.type]) { f(e); }
        }

        // =======================================================================
        // EVENT SUBSCRIPTION

        /// <summary>
        /// Clears all subscribers from the router.
        /// </summary>
        void unsubscribe_all() {
            _sub_v.clear();
            _sub_e.clear();
        }

        /// <summary>
        /// Subscribes a function to recieve all events of the specified type.
        /// </summary>
        /// <param name="t">The event type.</param>
        /// <param name="f">The function.</param>
        void subscribe(const u32 t, const void_function_t& f) {
            _sub_v[t].push_back(f);
        }

        /// <summary>
        /// Subscribes a function to recieve all events of the specified type.
        /// </summary>
        /// <param name="t">The event type.</param>
        /// <param name="f">The function.</param>
        void subscribe(const u32 t, void_function_t&& f) {
            _sub_v[t].push_back(std::move(f));
        }

        /// <summary>
        /// Subscribes a function to recieve all events of the specified type.
        /// </summary>
        /// <param name="t">The event type.</param>
        /// <param name="f">The function.</param>
        void subscribe(const u32 t, const event_function_t& f) {
            _sub_e[t].push_back(f);
        }

        /// <summary>
        /// Subscribes a function to recieve all events of the specified type.
        /// </summary>
        /// <param name="t">The event type.</param>
        /// <param name="f">The function.</param>
        void subscribe(const u32 t, event_function_t&& f) {
            _sub_e[t].push_back(std::move(f));
        }

    private: // ==================================================================
        // UNDERLYING MAPS

        std::unordered_map<u32, std::vector<void_function_t>> _sub_v;
        std::unordered_map<u32, std::vector<event_function_t>> _sub_e;

    };

}

// =======================================================================================
#endif
