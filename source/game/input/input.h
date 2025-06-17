#ifndef __INPUT_H
#define __INPUT_H

#include "cursor.h"
#include "game/camera/map_camera.h"
#include "SFML/Graphics.hpp"

namespace input {
    
    enum class button: uint8 { NONE = 0, LEFT, RIGHT };
    enum class key: uint8 {
        ESC = 0, F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
        GRAVE, NUM1, NUM2, NUM3, NUM4, NUM5, NUM6, NUM7, NUM8, NUM9, NUM0, HYPHEN, EQUALS, BACKSPACE,
        TAB, Q, W, E, R, T, Y, U, I, O, P, LBRACKET, RBRACKET, BSLASH,
        CAPS, A, S, D, F, G, H, J, K, L, SEMICOLON, APOSTROPHE, ENTER,
        SHIFT, Z, X, C, V, B, N, M, COMMA, PERIOD, FSLASH,
        CTRL, ALT, SPACE, PRINT, SCRLK, PAUSE, INS, HOME, PGUP, DEL, END, PGDOWN, UP, LEFT, DOWN, RIGHT
    };

    struct state {
        Cursor cursor;
    };

    /// <summary>
    /// Checks if a mouse button is pressed.
    /// </summary>
    /// <param name="b">The button to check.</param>
    /// <returns>true if the button is pressed, else false.</returns>
    bool pressed(button b);

    /// <summary>
    /// Checks if a key is pressed.
    /// </summary>
    /// <param name="k">The key to check.</param>
    /// <returns>true if the key is pressed, else false.</returns>
    bool pressed(key k);

}

#endif
