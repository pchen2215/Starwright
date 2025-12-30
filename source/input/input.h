#ifndef __INPUT_H
#define __INPUT_H

// External headers
#include <SDL3/SDL.h>

namespace input {

    /// <summary>
    /// Processes an event into the input system.
    /// </summary>
    /// <param name="e">The event.</param>
    void process(const SDL_Event& e);

    /// <summary>
    /// Checks if a mouse button is down.
    /// </summary>
    /// <param name="b">THe button to check.</param>
    /// <returns>true if the mouse button is currently
    /// held down, else false.</returns>
    bool button_down(uint8 b);

    /// <summary>
    /// Checks whether a given key is down.
    /// </summary>
    /// <param name="k">The key to check.</param>
    /// <returns>true if the key is currently held down,
    /// else false.</returns>
    bool key_down(SDL_Scancode k);

}

#endif
