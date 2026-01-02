#include "state.h"
#include <bitset>

static std::bitset<4> buttons; // size is 4 since SDL button keys starting at 1
static std::bitset<SDL_Scancode::SDL_SCANCODE_COUNT> keys;

void ev::state::update(const SDL_Event& e) {
    switch (e.type) {
        // Mouse button pressed
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            buttons.set(e.button.button, true);
            return;
        // Mouse button lifted
        case SDL_EVENT_MOUSE_BUTTON_UP:
            buttons.set(e.button.button, false);
            return;
        // Key pressed
        case SDL_EVENT_KEY_DOWN:
            keys.set(e.key.scancode, true);
            return;
        // Key lifted
        case SDL_EVENT_KEY_UP:
            keys.set(e.key.scancode, false);
            return;
        // Unhandled event
        default: return;
    }
}

bool ev::state::button_down(uint8 b) { return buttons[b]; }
bool ev::state::key_down(SDL_Scancode k) { return keys[k]; }
