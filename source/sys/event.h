#ifndef __SYSTEM_EVENT_H
#define __SYSTEM_EVENT_H

#include <functional>
#include <SDL3/SDL.h>

namespace sys::evt {

// ================================================================================================
// class sys::evt::bus CLASS DEFINITION

    class bus {
    public: // ==========================================================================

        using fn_simple = std::function<void(void)>;
        using fn_event = std::function<void(const SDL_Event&)>;

        // ==============================================================================
        // RUNTIME OPERATIONS

        void pub(const SDL_Event& e) {
            for (fn_simple& f: _sub_simple[e.type]) { f(); }
            for (fn_event& f: _sub_event[e.type]) { f(e); }
        }

        void sub(const u32 type, const fn_simple& f) {
            _sub_simple[type].push_back(f);
        }

        void sub(const u32 type, fn_simple&& f) {
            _sub_simple[type].push_back(std::move(f));
        }

        void sub(const u32 type, const fn_event& f) {
            _sub_event[type].push_back(f);
        }

        void sub(const u32 type, fn_event&& f) {
            _sub_event[type].push_back(std::move(f));
        }

        void unsub_all() {
            _sub_simple.clear();
            _sub_event.clear();
        }

    private: // =========================================================================

        std::unordered_map<u32, std::vector<fn_simple>> _sub_simple;
        std::unordered_map<u32, std::vector<fn_event>> _sub_event;

    };

}

#endif
