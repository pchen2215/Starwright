#ifndef __SYSTEM_IN_H
#define __SYSTEM_IN_H

#include <SDL3/SDL.h>

namespace sys::in {

// ================================================================================================
// STATE MANAGEMENT

    void update_state(const SDL_Event& e);

// ================================================================================================
// STATE QUERYING

    /// <summary>
    /// Returns the current position of the cursor in global absolute pixels.
    /// </summary>
    /// <returns>The position.</returns>
    mat::vec2f cursor_pos();

    // Checks if the specified mouse button is down
    bool mouse_down(const u8 b);

    // Checks if one of the specified mouse buttons is down
    template <typename... B>
    bool mouse_down_one(const B... b) {
        return (mouse_down(b) || ...);
    }

    // Checks if all of the specified mouse buttons are down
    template <typename... B>
    bool mouse_down_all(const B... b) {
        return (mouse_down(b) && ...);
    }

    // Checks if the specified key is down
    bool key_down(const SDL_Scancode k);

    // Checks if one of the specified keys is down
    template <typename... K>
    bool key_down_one(const K... k) {
        return (key_down(k) || ...);
    }

    // Checks if all of the specified keys are down
    template <typename... K>
    bool key_down_all(const K... k) {
        return (key_down(k) && ...);
    }

}

#endif
