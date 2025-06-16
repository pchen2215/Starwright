#include "cursor.h"

input::Cursor::Cursor(): _pressed(false), _button(button::NONE), _scroll(scrolld::NONE) { }
const vec2& input::Cursor::position() const { return _position; }
bool input::Cursor::pressed() const { return _pressed; }
input::Cursor::button input::Cursor::last_button() const { return _button; }
const std::pair<vec2, vec2>& input::Cursor::last_pressed() const { return _last_pressed; }
const std::pair<vec2, vec2>& input::Cursor::last_lifted() const { return _last_lifted; }
input::scrolld input::Cursor::scroll() const { return _scroll; }
void input::Cursor::reset_scroll() { _scroll = scrolld::NONE; }

// TODO: find out how much of this actually needs to be kept internally
// if all/some of this data can just be accessed easily thru SFML calls
// the wrapper class can be simplified/eliminated
void input::Cursor::capture_state(const sf::Event& e, const MapCamera& c) {
    if (const auto* wheel = e.getIf<sf::Event::MouseWheelScrolled>()) {
        _scroll = wheel->delta > 0 ? scrolld::UP : scrolld::DOWN;
        return;
    }

    if (const auto* motion = e.getIf<sf::Event::MouseMoved>()) {
        _position = { (double)motion->position.x, (double)motion->position.y };
        return;
    }

    if (const auto* button = e.getIf<sf::Event::MouseButtonPressed>()) {
        _pressed = true;
        _last_pressed = { _position, c.screen_to_galaxy(_position) };
        switch (button->button) {
            case sf::Mouse::Button::Left: _button = button::LEFT; return;
            case sf::Mouse::Button::Right: _button = button::RIGHT; return;
            default: return;
        }
    }

    if (const auto* button = e.getIf<sf::Event::MouseButtonReleased>()) {
        _pressed = false;
        _last_lifted = { _position, c.screen_to_galaxy(_position) };
        _button = button::NONE;
        return;
    }
}
