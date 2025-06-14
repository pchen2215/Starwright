#ifndef __INPUT_KEYBOARD_H
#define __INPUT_KEYBOARD_H

#include <SDL3/SDL.h>

namespace input {

    class Keyboard {
    public:
        Keyboard() = default;

        /// <summary>
        /// Checks if a key is presed.
        /// </summary>
        /// <param name="k">The key to check.</param>
        /// <returns>true if the key is pressed, else false.</returns>
        bool pressed(SDL_Keycode k) const;

        /// <summary>
        /// Checks if all keys in an arbitrary group of keys are pressed.
        /// </summary>
        /// <param name="k">The keys to check.</param>
        /// <returns>true if all the keys are pressed, else false.</returns>
        bool pressed(const std::vector<SDL_Keycode>& k) const;

        /// <summary>
        /// Captures the current keyboard state from an SDL event.
        /// </summary>
        /// <param name="e">The SDL event.</param>
        void capture_state(const SDL_Event& e);

    private:
        std::unordered_set<SDL_Keycode> _pressed;
    };

}

#endif
