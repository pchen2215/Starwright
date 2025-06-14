#include "cursor.h"

input::Cursor::Cursor(): _pressed(false), _button(button::NONE), _scroll(scrolld::NONE) { }
const vec2& input::Cursor::position() const { return _position; }
bool input::Cursor::pressed() const { return _pressed; }
input::Cursor::button input::Cursor::last_button() const { return _button; }
const std::pair<vec2, vec2>& input::Cursor::last_pressed() const { return _last_pressed; }
const std::pair<vec2, vec2>& input::Cursor::last_lifted() const { return _last_lifted; }
input::scrolld input::Cursor::scroll() const { return _scroll; }
void input::Cursor::reset_scroll() { _scroll = scrolld::NONE; }

void input::Cursor::capture_state(const SDL_Event& e, const MapCamera& c) {
    if (e.type == SDL_EVENT_MOUSE_WHEEL) {
        _scroll = e.wheel.y > 0 ? scrolld::UP : scrolld::DOWN;
        return;
    } else switch (e.type) {
        case SDL_EVENT_MOUSE_MOTION:
            _position = { e.motion.x, e.motion.y };
            return;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            _pressed = true;
            _last_pressed = { _position, c.screen_to_galaxy(_position) };
            switch (e.button.button) {
                case SDL_BUTTON_LEFT: _button = button::LEFT; return;
                case SDL_BUTTON_RIGHT: _button = button::RIGHT; return;
                default: return;
            }
        case SDL_EVENT_MOUSE_BUTTON_UP:
            _pressed = false;
            _last_lifted = { _position, c.screen_to_galaxy(_position) };
            _button = button::NONE;
            return;
        default: return;
    }
}
