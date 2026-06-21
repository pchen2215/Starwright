#ifndef __SYSTEM_EVENT_H
#define __SYSTEM_EVENT_H

#include <functional>
#include <SDL3/SDL.h>

namespace sys::evt {

// ================================================================================================
// class sys::evt::bus CLASS DEFINITION

    class bus {
    public: // ==========================================================================

        using simple_cb = std::function<void(void)>;
        using event_cb = std::function<void(const SDL_Event&)>;

        // ==============================================================================
        // RUNTIME OPERATIONS

        void pub(const SDL_Event& e) {
            for (simple_cb& f: _sub_simple[e.type]) { f(); }
            for (event_cb& f: _sub_event[e.type]) { f(e); }
        }

        void sub(const u32 type, const simple_cb& f) {
            _sub_simple[type].push_back(f);
        }

        void sub(const u32 type, simple_cb&& f) {
            _sub_simple[type].push_back(std::move(f));
        }

        void sub(const u32 type, const event_cb& f) {
            _sub_event[type].push_back(f);
        }

        void sub(const u32 type, event_cb&& f) {
            _sub_event[type].push_back(std::move(f));
        }

        void unsub_all() {
            _sub_simple.clear();
            _sub_event.clear();
        }

    private: // =========================================================================

        std::unordered_map<u32, std::vector<simple_cb>> _sub_simple;
        std::unordered_map<u32, std::vector<event_cb>> _sub_event;

    };

}

#endif
