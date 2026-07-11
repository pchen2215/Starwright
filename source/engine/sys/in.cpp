#include "in.h"

// ================================================================================================

struct state {
    mat::vec2f cursor_pos;
    std::array<bool, U8_MAX> mouse;
    std::array<bool, SDL_SCANCODE_COUNT> keyboard;
};

// Global input state
static state __st;

// ================================================================================================

void sys::in::update_state(const SDL_Event& e) {
    switch (e.type) {
        case SDL_EVENT_MOUSE_MOTION: {
            __st.cursor_pos = { e.motion.x, e.motion.y };
            return;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            __st.mouse[e.button.button] = true;
            return;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            __st.mouse[e.button.button] = false;
            return;
        }
        case SDL_EVENT_KEY_DOWN: {
            __st.keyboard[e.key.scancode] = true;
            return;
        }
        case SDL_EVENT_KEY_UP: {
            __st.keyboard[e.key.scancode] = false;
            return;
        }
    }
}

// ================================================================================================

mat::vec2f sys::in::cursor_pos() {
    return __st.cursor_pos;
}

// ================================================================================================

bool sys::in::mouse_down(const u8 b) {
    return __st.mouse[b];
}

// ================================================================================================

bool sys::in::key_down(const SDL_Scancode k) {
    return __st.keyboard[k];
}

// ================================================================================================
