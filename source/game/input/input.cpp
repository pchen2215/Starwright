#include "input.h"

Input::Input(const MapCamera& camera): _camera(camera), _delta_scroll(0.0) { }

void Input::capture_state(const sf::Event& event) {
    if (const auto* e = event.getIf<sf::Event::MouseMoved>()) {
        _position = { (double)e->position.x, (double)e->position.y };
    } else if (event.is<sf::Event::MouseButtonPressed>()) {
        _last_pressed.first = _position;
        _last_pressed.second = _camera.screen_to_galaxy(_position);
    } else if (event.is<sf::Event::MouseButtonReleased>()) {
        _last_released.first = _position;
        _last_released.second = _camera.screen_to_galaxy(_position);
    } else if (const auto* e = event.getIf<sf::Event::MouseWheelScrolled>()) {
        _delta_scroll += e->delta;
    }
}

const vec2& Input::mouse_position() const { return _position; }
const std::pair<vec2, vec2>& Input::mouse_last_pressed() const { return _last_pressed; }
const std::pair<vec2, vec2>& Input::mouse_last_released() const { return _last_released; }
double Input::delta_scroll() const { return _delta_scroll; }
void Input::reset_delta_scroll() { _delta_scroll = 0.0; }

bool Input::pressed(button b) const {
    using namespace sf::Mouse;
    switch (b) {
        case button::NONE: return !pressed(button::RIGHT) && !pressed(button::LEFT);
        case button::LEFT: return isButtonPressed(Button::Left);
        case button::RIGHT: return isButtonPressed(Button::Right);
        default: abort();
    }
}

bool Input::pressed(key k) const {
    using namespace sf::Keyboard;
    switch (k) {
        case key::ESC: return isKeyPressed(Scancode::Escape);
        case key::F1: return isKeyPressed(Scancode::F1);
        case key::F2: return isKeyPressed(Scancode::F2);
        case key::F3: return isKeyPressed(Scancode::F3);
        case key::F4: return isKeyPressed(Scancode::F4);
        case key::F5: return isKeyPressed(Scancode::F5);
        case key::F6: return isKeyPressed(Scancode::F6);
        case key::F7: return isKeyPressed(Scancode::F7);
        case key::F8: return isKeyPressed(Scancode::F8);
        case key::F9: return isKeyPressed(Scancode::F9);
        case key::F10: return isKeyPressed(Scancode::F10);
        case key::F11: return isKeyPressed(Scancode::F11);
        case key::F12: return isKeyPressed(Scancode::F12);
        case key::GRAVE: return isKeyPressed(Scancode::Grave);
        case key::NUM1: return isKeyPressed(Scancode::Num1);
        case key::NUM2: return isKeyPressed(Scancode::Num2);
        case key::NUM3: return isKeyPressed(Scancode::Num3);
        case key::NUM4: return isKeyPressed(Scancode::Num4);
        case key::NUM5: return isKeyPressed(Scancode::Num5);
        case key::NUM6: return isKeyPressed(Scancode::Num6);
        case key::NUM7: return isKeyPressed(Scancode::Num7);
        case key::NUM8: return isKeyPressed(Scancode::Num8);
        case key::NUM9: return isKeyPressed(Scancode::Num9);
        case key::NUM0: return isKeyPressed(Scancode::Num0);
        case key::HYPHEN: return isKeyPressed(Scancode::Hyphen);
        case key::EQUALS: return isKeyPressed(Scancode::Equal);
        case key::BACKSPACE: return isKeyPressed(Scancode::Backspace);
        case key::TAB: return isKeyPressed(Scancode::Tab);
        case key::Q: return isKeyPressed(Scancode::Q);
        case key::W: return isKeyPressed(Scancode::W);
        case key::E: return isKeyPressed(Scancode::E);
        case key::R: return isKeyPressed(Scancode::R);
        case key::T: return isKeyPressed(Scancode::T);
        case key::Y: return isKeyPressed(Scancode::Y);
        case key::U: return isKeyPressed(Scancode::U);
        case key::I: return isKeyPressed(Scancode::I);
        case key::O: return isKeyPressed(Scancode::O);
        case key::P: return isKeyPressed(Scancode::P);
        case key::LBRACKET: return isKeyPressed(Scancode::LBracket);
        case key::RBRACKET: return isKeyPressed(Scancode::RBracket);
        case key::BSLASH: return isKeyPressed(Scancode::Backslash);
        case key::CAPS: return isKeyPressed(Scancode::CapsLock);
        case key::A: return isKeyPressed(Scancode::A);
        case key::S: return isKeyPressed(Scancode::S);
        case key::D: return isKeyPressed(Scancode::D);
        case key::F: return isKeyPressed(Scancode::F);
        case key::G: return isKeyPressed(Scancode::G);
        case key::H: return isKeyPressed(Scancode::H);
        case key::J: return isKeyPressed(Scancode::J);
        case key::K: return isKeyPressed(Scancode::K);
        case key::L: return isKeyPressed(Scancode::L);
        case key::SEMICOLON: return isKeyPressed(Scancode::Semicolon);
        case key::APOSTROPHE: return isKeyPressed(Scancode::Apostrophe);
        case key::ENTER: return isKeyPressed(Scancode::Enter);
        case key::SHIFT: return isKeyPressed(Scancode::LShift) || isKeyPressed(Scancode::RShift);
        case key::Z: return isKeyPressed(Scancode::Z);
        case key::X: return isKeyPressed(Scancode::X);
        case key::C: return isKeyPressed(Scancode::C);
        case key::V: return isKeyPressed(Scancode::V);
        case key::B: return isKeyPressed(Scancode::B);
        case key::N: return isKeyPressed(Scancode::N);
        case key::M: return isKeyPressed(Scancode::M);
        case key::COMMA: return isKeyPressed(Scancode::Comma);
        case key::PERIOD: return isKeyPressed(Scancode::Period);
        case key::FSLASH: return isKeyPressed(Scancode::Slash);
        case key::CTRL: return isKeyPressed(Scancode::LControl) || isKeyPressed(Scancode::RControl);
        case key::ALT: return isKeyPressed(Scancode::LAlt) || isKeyPressed(Scancode::RAlt);
        case key::SPACE: return isKeyPressed(Scancode::Space);
        case key::PRINT: return isKeyPressed(Scancode::PrintScreen);
        case key::SCRLK: return isKeyPressed(Scancode::ScrollLock);
        case key::PAUSE: return isKeyPressed(Scancode::Pause);
        case key::INS: return isKeyPressed(Scancode::Insert);
        case key::HOME: return isKeyPressed(Scancode::Home);
        case key::PGUP: return isKeyPressed(Scancode::PageUp);
        case key::DEL: return isKeyPressed(Scancode::Delete);
        case key::END: return isKeyPressed(Scancode::End);
        case key::PGDOWN: return isKeyPressed(Scancode::PageDown);
        case key::UP: return isKeyPressed(Scancode::Up);
        case key::LEFT: return isKeyPressed(Scancode::Left);
        case key::DOWN: return isKeyPressed(Scancode::Down);
        case key::RIGHT: return isKeyPressed(Scancode::Right);
        default: abort();
    }
}
