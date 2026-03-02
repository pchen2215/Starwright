#include "in.h"
#include <bitset>

// =======================================================================================

struct state {
    std::bitset<exl::U8_MAX> mouse;
    std::bitset<SDL_SCANCODE_COUNT> keyboard;
};

static state st;

// =======================================================================================

void sys::in::update_state(const SDL_Event& e) {
    switch (e.type) {
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        st.mouse.set(e.button.button, true);
        return;
    case SDL_EVENT_MOUSE_BUTTON_UP:
        st.mouse.set(e.button.button, false);
        return;
    case SDL_EVENT_KEY_DOWN:
        st.keyboard.set(e.key.scancode, true);
        return;
    case SDL_EVENT_KEY_UP:
        st.keyboard.set(e.key.scancode, false);
        return;
    }
}

// =======================================================================================

bool sys::in::mouse_down(const u8 b) {
    return st.mouse[b];
}

// =======================================================================================

bool sys::in::key_down(const SDL_Scancode k) {
    return st.keyboard[k];
}

// =======================================================================================
