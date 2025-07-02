#ifndef __INPUT_H
#define __INPUT_H

#include "game/camera/camera.h"
#include "SFML/Graphics.hpp"

namespace input {

    enum class button: uint8 { NONE, LEFT, RIGHT };
    enum class key: uint8 {
        ESC, F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
        GRAVE, NUM1, NUM2, NUM3, NUM4, NUM5, NUM6, NUM7, NUM8, NUM9, NUM0, HYPHEN, EQUALS, BACKSPACE,
        TAB, Q, W, E, R, T, Y, U, I, O, P, LBRACKET, RBRACKET, BSLASH,
        CAPS, A, S, D, F, G, H, J, K, L, SEMICOLON, APOSTROPHE, ENTER,
        SHIFT, Z, X, C, V, B, N, M, COMMA, PERIOD, FSLASH,
        CTRL, ALT, SPACE, PRINT, SCRLK, PAUSE, INS, HOME, PGUP, DEL, END, PGDOWN, UP, LEFT, DOWN, RIGHT
    };

    /// <summary>
    /// Reads an event and handles any necessary input state updates.
    /// </summary>
    /// <param name="event">The event.</param>
    void handle_event(const sf::Event& event);

    /// <summary>
    /// Checks if a mouse button is currently being held down.
    /// </summary>
    /// <param name="b">The button to check.</param>
    /// <returns>true if the button is held down,
    /// else false.</returns>
    bool is_button_held(button b);

    /// <summary>
    /// Retrieves the amount the mouse wheel has been scrolled since
    /// it was last reset.
    /// </summary>
    /// <returns>The amount the mouse wheel has been scrolled since the
    /// last reset.</returns>
    double get_delta_scroll();

    /// <summary>
    /// Resets the mouse wheel delta-scroll value.
    /// Should be called after reading any delta-scroll so that the same
    /// scrolling is not read twice.
    /// </summary>
    void reset_delta_scroll();

    /// <summary>
    /// Checks if an event is a specific key press event.
    /// </summary>
    /// <param name="event">The event to check.</param>
    /// <param name="k">The key to check.</param>
    /// <returns>true if the the key was pressed,
    /// else false.</returns>
    bool is_key_press(const sf::Event& event, key k);

    /// <summary>
    /// Checks if a key is currently being held down.
    /// </summary>
    /// <param name="k">The key to check.</param>
    /// <returns>true if the key is held down,
    /// else false.</returns>
    bool is_key_held(key k);

}

class Input {
public:
    Input() = delete;
    Input(const Camera& camera);

    /// <summary>
    /// Handles an event.
    /// </summary>
    /// <param name="event">The event to handle.</param>
    void handle_event(const sf::Event& event);

    /// <summary>
    /// Retrieves the current cursor location.
    /// </summary>
    /// <returns>The current cursor location.</returns>
    const vec2& mouse_position() const;

    /// <summary>
    /// Retrieves the mouse location when it was last pressed.
    /// </summary>
    /// <returns>A pair whose first item is the mouse position on
    /// screen and second item is the mouse position in the galaxy.</returns>
    const std::pair<vec2, vec2>& mouse_last_pressed() const;

    /// <summary>
    /// Retrieves the mouse location when it was last released.
    /// </summary>
    /// <returns>A pair whose first item is the mouse position on
    /// screen and second item is the mouse position in the galaxy.</returns>
    const std::pair<vec2, vec2>& mouse_last_released() const;

private:
    const Camera& _camera;
    vec2 _position;
    std::pair<vec2, vec2> _last_pressed;
    std::pair<vec2, vec2> _last_released;
};

#endif
