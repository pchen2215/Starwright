#ifndef __SYSTEM_IN_H
#define __SYSTEM_IN_H

// =======================================================================================

#include <SDL3/SDL.h>

namespace sys::in {

// =======================================================================================
// STATE MANAGEMENT
// =======================================================================================

    /// <summary>
    /// Processes an event into the input state system.
    /// </summary>
    /// <param name="e">The event.</param>
    void update_state(const SDL_Event& e);

// =======================================================================================
// STATE QUERYING
// =======================================================================================

    /// <summary>
    /// Returns the current position of the cursor in global absolute pixels.
    /// </summary>
    /// <returns>The position.</returns>
    mat::vec2f cursor_pos();

    /// <summary>
    /// Checks if a mouse button is down.
    /// </summary>
    /// <param name="b">The button to check.</param>
    /// <returns>true if the mouse button is currently
    /// held down, else false.</returns>
    bool mouse_down(const u8 b);

    /// <summary>
    /// Checks whether one of the specified mouse buttons are down.
    /// </summary>
    /// <param name="...b">The buttons.</param>
    /// <returns>true if at least one of b is down, else false.</returns>
    template <typename... B>
    bool mouse_down_one(const B... b) {
        return (mouse_down(b) || ...);
    }

    /// <summary>
    /// Checks whether all of the specified keys are down.
    /// </summary>
    /// <param name="...b">The buttons.</param>
    /// <returns>true if all of b are down, else false.</returns>
    template <typename... B>
    bool mouse_down_all(const B... b) {
        return (mouse_down(b) && ...);
    }

    /// <summary>
    /// Checks whether a given key is down.
    /// </summary>
    /// <param name="k">The key to check.</param>
    /// <returns>true if the key is currently held down,
    /// else false.</returns>
    bool key_down(const SDL_Scancode k);

    /// <summary>
    /// Checks whether one of the specified keys are down.
    /// </summary>
    /// <param name="...k">The keys.</param>
    /// <returns>true if at least one of k is down, else false.</returns>
    template <typename... K>
    bool key_down_one(const K... k) {
        return (key_down(k) || ...);
    }

    /// <summary>
    /// Checks whether all of the specified keys are down.
    /// </summary>
    /// <param name="...k">The keys.</param>
    /// <returns>true if all of k are down, else false.</returns>
    template <typename... K>
    bool key_down_all(const K... k) {
        return (key_down(k) && ...);
    }

}

// =======================================================================================
#endif
