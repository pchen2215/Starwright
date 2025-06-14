#include "keyboard.h"

bool input::Keyboard::pressed(SDL_Keycode k) const { return _pressed.contains(k); }

bool input::Keyboard::pressed(const std::vector<SDL_Keycode>& k) const {
	for (const SDL_Keycode& key: k) if (!_pressed.contains(key)) { return false; }
	return true;
}

void input::Keyboard::capture_state(const SDL_Event& e) {
	switch (e.type) {
		case SDL_EVENT_KEY_DOWN: _pressed.insert(e.key.key); return;
		case SDL_EVENT_KEY_UP: _pressed.erase(e.key.key); return;
		default: return;
	}
}
