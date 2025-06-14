#ifndef __INPUT_CURSOR_H
#define __INPUT_CURSOR_H

#include "game/camera/map_camera.h"
#include "utils/spatial/vec2.h"
#include <SDL3/SDL.h>

namespace input {

    enum scrolld: uint8_t { NONE = 0, UP, DOWN };

    class Cursor {
    public:
        enum button: uint8_t { NONE = 0, LEFT, RIGHT };
        Cursor();

        /// <summary>
        /// Retrieves the current position of the cursor.
        /// </summary>
        /// <returns>The current screen position of the cursor.</returns>
        const vec2& position() const;

        /// <summary>
        /// Checks if the cursor is pressed.
        /// </summary>
        /// <returns>true if the cursor is pressed, else false.</returns>
        bool pressed() const;

        /// <summary>
        /// Retrieves the last cursor button to be pressed.
        /// </summary>
        /// <returns>The last cursor button to be pressed.</returns>
        button last_button() const;

        /// <summary>
        /// Retrieves the position where the cursor was last pressed.
        /// </summary>
        /// <returns>The position where the cursor was last pressed.
        /// The first item is the position on screen. The second item is the
        /// position in galaxy space.</returns>
        const std::pair<vec2, vec2>& last_pressed() const;

        /// <summary>
        /// Retrieves the position where the cursor was last lifted.
        /// </summary>
        /// <returns>The position where the cursor was last lifted.
        /// The first item is the position on screen. The second item is the
        /// position in galaxy space.</returns>
        const std::pair<vec2, vec2>& last_lifted() const;

        /// <summary>
        /// Retrieves the last scroll direction.
        /// </summary>
        /// <returns>The last scroll direction.</returns>
        scrolld scroll() const;

        /// <summary>
        /// Resets the cursor scroll state to default.
        /// Should be called every frame after processing the state.
        /// </summary>
        void reset_scroll();

        /// <summary>
        /// Captures the current cursor state from an SDL event.
        /// </summary>
        /// <param name="e">The SDL event.</param>
        /// <param name="e">The map camera at time of event.</param>
        void capture_state(const SDL_Event& e, const MapCamera& c);

    private:
        vec2 _position;
        std::pair<vec2, vec2> _last_pressed;
        std::pair<vec2, vec2> _last_lifted;
        bool _pressed;
        button _button;
        scrolld _scroll;
    };

}

#endif
