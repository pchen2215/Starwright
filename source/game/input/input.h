#ifndef __INPUT_H
#define __INPUT_H

#include "game/camera/map_camera.h"
#include "SFML/Graphics.hpp"

class Input {
public:
    enum class button: uint8 { NONE = 0, LEFT, RIGHT };
    enum class key: uint8 {
        ESC = 0, F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
        GRAVE, NUM1, NUM2, NUM3, NUM4, NUM5, NUM6, NUM7, NUM8, NUM9, NUM0, HYPHEN, EQUALS, BACKSPACE,
        TAB, Q, W, E, R, T, Y, U, I, O, P, LBRACKET, RBRACKET, BSLASH,
        CAPS, A, S, D, F, G, H, J, K, L, SEMICOLON, APOSTROPHE, ENTER,
        SHIFT, Z, X, C, V, B, N, M, COMMA, PERIOD, FSLASH,
        CTRL, ALT, SPACE, PRINT, SCRLK, PAUSE, INS, HOME, PGUP, DEL, END, PGDOWN, UP, LEFT, DOWN, RIGHT
    };

    Input() = delete;
    Input(const MapCamera& camera);

    /// <summary>
    /// Captures changes to input state from an event.
    /// </summary>
    /// <param name="event">The event.</param>
    void capture_state(const sf::Event& event);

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

    /// <summary>
    /// Retrieves the mouse scrolling delta.
    /// </summary>
    /// <returns>The mouse scrolling delta.</returns>
    double delta_scroll() const;

    /// <summary>
    /// Resets the mouse scrolling delta.
    /// This should be called once per frame to avoid reading mouse scrolls
    /// more than once.
    /// </summary>
    void reset_delta_scroll();

    /// <summary>
    /// Checks if a mouse button is pressed.
    /// </summary>
    /// <param name="b">The button to check.</param>
    /// <returns>true if the button is pressed, else false.</returns>
    bool pressed(button b) const;

    /// <summary>
    /// Checks if a key is pressed.
    /// </summary>
    /// <param name="k">The key to check.</param>
    /// <returns>true if the key is pressed, else false.</returns>
    bool pressed(key k) const;

private:
    const MapCamera& _camera;
    vec2 _position;
    std::pair<vec2, vec2> _last_pressed;
    std::pair<vec2, vec2> _last_released;
    double _delta_scroll;
};

#endif
