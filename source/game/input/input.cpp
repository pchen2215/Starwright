#include "input.h"

namespace input {
    namespace priv {

        // References
        const sf::RenderWindow* __window;
        const Camera* __camera;

        // Cursor
        vec2 __mouse_down;
        vec2 __mouse_down_map;
        vec2 __mouse_up;
        vec2 __mouse_up_map;
        void handle_cursor_click(const sf::Event& event);

        // Scrolling
        double __delta_scroll = 0;
        void handle_delta_scroll(const sf::Event& event);

    }
}

void input::initialize(const sf::RenderWindow& window, const Camera& camera) {
    priv::__window = &window;
    priv::__camera = &camera;
}

void input::handle_event(const sf::Event& event) {
    priv::handle_cursor_click(event);
    priv::handle_delta_scroll(event);
}

vec2 input::get_mouse_position() {
    auto cursor = sf::Mouse::getPosition(*priv::__window);
    return vec2(cursor.x, cursor.y);
}

const vec2& input::get_mouse_down() { return priv::__mouse_down; }
const vec2& input::get_mouse_down_map() { return priv::__mouse_down_map; }
const vec2& input::get_mouse_up() { return priv::__mouse_up; }
const vec2& input::get_mouse_up_map() { return priv::__mouse_up_map; }

bool input::is_button_held(button b) {
    using namespace sf::Mouse;
    bool left = isButtonPressed(Button::Left);
    bool right = isButtonPressed(Button::Right);
    switch (b) {
        case button::NONE: return !left && !right;
        case button::LEFT: return left;
        case button::RIGHT: return right;
        default: abort();
    }
}

double input::get_delta_scroll() { return priv::__delta_scroll; }
void input::reset_delta_scroll() { priv::__delta_scroll = 0; }

bool input::is_key_press(const sf::Event& event, key k) {
    using namespace sf::Keyboard;
    const auto* e = event.getIf<sf::Event::KeyPressed>();
    if (e == nullptr) return false;
    Scancode sc = e->scancode;
    switch (k) {
        case key::ESC: return sc == Scancode::Escape;
        case key::F1: return sc == Scancode::F1;
        case key::F2: return sc == Scancode::F2;
        case key::F3: return sc == Scancode::F3;
        case key::F4: return sc == Scancode::F4;
        case key::F5: return sc == Scancode::F5;
        case key::F6: return sc == Scancode::F6;
        case key::F7: return sc == Scancode::F7;
        case key::F8: return sc == Scancode::F8;
        case key::F9: return sc == Scancode::F9;
        case key::F10: return sc == Scancode::F10;
        case key::F11: return sc == Scancode::F11;
        case key::F12: return sc == Scancode::F12;
        case key::GRAVE: return sc == Scancode::Grave;
        case key::NUM1: return sc == Scancode::Num1;
        case key::NUM2: return sc == Scancode::Num2;
        case key::NUM3: return sc == Scancode::Num3;
        case key::NUM4: return sc == Scancode::Num4;
        case key::NUM5: return sc == Scancode::Num5;
        case key::NUM6: return sc == Scancode::Num6;
        case key::NUM7: return sc == Scancode::Num7;
        case key::NUM8: return sc == Scancode::Num8;
        case key::NUM9: return sc == Scancode::Num9;
        case key::NUM0: return sc == Scancode::Num0;
        case key::HYPHEN: return sc == Scancode::Hyphen;
        case key::EQUALS: return sc == Scancode::Equal;
        case key::BACKSPACE: return sc == Scancode::Backspace;
        case key::TAB: return sc == Scancode::Tab;
        case key::Q: return sc == Scancode::Q;
        case key::W: return sc == Scancode::W;
        case key::E: return sc == Scancode::E;
        case key::R: return sc == Scancode::R;
        case key::T: return sc == Scancode::T;
        case key::Y: return sc == Scancode::Y;
        case key::U: return sc == Scancode::U;
        case key::I: return sc == Scancode::I;
        case key::O: return sc == Scancode::O;
        case key::P: return sc == Scancode::P;
        case key::LBRACKET: return sc == Scancode::LBracket;
        case key::RBRACKET: return sc == Scancode::RBracket;
        case key::BSLASH: return sc == Scancode::Backslash;
        case key::CAPS: return sc == Scancode::CapsLock;
        case key::A: return sc == Scancode::A;
        case key::S: return sc == Scancode::S;
        case key::D: return sc == Scancode::D;
        case key::F: return sc == Scancode::F;
        case key::G: return sc == Scancode::G;
        case key::H: return sc == Scancode::H;
        case key::J: return sc == Scancode::J;
        case key::K: return sc == Scancode::K;
        case key::L: return sc == Scancode::L;
        case key::SEMICOLON: return sc == Scancode::Semicolon;
        case key::APOSTROPHE: return sc == Scancode::Apostrophe;
        case key::ENTER: return sc == Scancode::Enter;
        case key::SHIFT: return sc == Scancode::LShift || sc == Scancode::RShift;
        case key::Z: return sc == Scancode::Z;
        case key::X: return sc == Scancode::X;
        case key::C: return sc == Scancode::C;
        case key::V: return sc == Scancode::V;
        case key::B: return sc == Scancode::B;
        case key::N: return sc == Scancode::N;
        case key::M: return sc == Scancode::M;
        case key::COMMA: return sc == Scancode::Comma;
        case key::PERIOD: return sc == Scancode::Period;
        case key::FSLASH: return sc == Scancode::Slash;
        case key::CTRL: return sc == Scancode::LControl || sc == Scancode::RControl;
        case key::ALT: return sc == Scancode::LAlt || sc == Scancode::RAlt;
        case key::SPACE: return sc == Scancode::Space;
        case key::PRINT: return sc == Scancode::PrintScreen;
        case key::SCRLK: return sc == Scancode::ScrollLock;
        case key::PAUSE: return sc == Scancode::Pause;
        case key::INS: return sc == Scancode::Insert;
        case key::HOME: return sc == Scancode::Home;
        case key::PGUP: return sc == Scancode::PageUp;
        case key::DEL: return sc == Scancode::Delete;
        case key::END: return sc == Scancode::End;
        case key::PGDOWN: return sc == Scancode::PageDown;
        case key::UP: return sc == Scancode::Up;
        case key::LEFT: return sc == Scancode::Left;
        case key::DOWN: return sc == Scancode::Down;
        case key::RIGHT: return sc == Scancode::Right;
        default: abort();
    }
}

bool input::is_key_held(key k) {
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

void input::priv::handle_cursor_click(const sf::Event& event) {
    vec2 position = get_mouse_position();
    vec2 map_position = __camera->screen_to_galaxy(position);
    if (event.is<sf::Event::MouseButtonPressed>()) {
        priv::__mouse_down = position;
        priv::__mouse_down_map = map_position;
    } else if (event.is<sf::Event::MouseButtonReleased>()) {
        priv::__mouse_up = position;
        priv::__mouse_up_map = map_position;
    }
}

void input::priv::handle_delta_scroll(const sf::Event& event) {
    const auto* e = event.getIf<sf::Event::MouseWheelScrolled>();
    if (e != nullptr) { __delta_scroll += e->delta; }
}
