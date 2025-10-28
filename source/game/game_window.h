#ifndef __GAME_WINDOW_H
#define __GAME_WINDOW_H

// Other-directory headers
#include "common/math/vec2.h"

// External headers
#include <SFML/Graphics.hpp>

class GameWindow {
public:
    GameWindow();

    /// <summary>
    /// Initializes and creates the game window.
    /// </summary>
    /// <param name="title">The title of the window.</param>
    /// <param name="width">The actual width of the window.</param>
    /// <param name="height">The actual height of the window.</param>
    /// <param name="dpi">The DPI scaling factor of the window.</param>
    /// <param name="fps">The FPS limit of the window.</param>
    void initialize(const std::string& title, uint32 width, uint32 height,
                    float dpi, uint32 fps);

    /// <summary>
    /// Displays the window.
    /// </summary>
    void display();

    /// <summary>
    /// Closes the game window.
    /// </summary>
    void close();

    /// <summary>
    /// Retrieves the underlying sf::RenderWindow.
    /// </summary>
    /// <returns>The underlying sf::RenderWindow.</returns>
    sf::RenderWindow& base();

    /// <summary>
    /// Retrieves the underlying sf::RenderWindow.
    /// </summary>
    /// <returns>The underlying sf::RenderWindow.</returns>
    const sf::RenderWindow& base() const;

    /// <summary>
    /// Retrieves the actual width of the window in pixels.
    /// </summary>
    /// <returns>The actual width of the window in pixels.</returns>
    uint32 width_actual() const;

    /// <summary>
    /// Retrieves the logical width of the window in pixels.
    /// </summary>
    /// <returns>The logical width of the window in pixels.</returns>
    uint32 width_logical() const;

    /// <summary>
    /// Retrieves the actual height of the window in pixels.
    /// </summary>
    /// <returns>The actual height of the window in pixels.</returns>
    uint32 height_actual() const;

    /// <summary>
    /// Retrieves the logical height of the window in pixels.
    /// </summary>
    /// <returns>The logical height of the window in pixels.</returns>
    uint32 height_logical() const;

    /// <summary>
    /// Sets the dimensions of the window.
    /// </summary>
    /// <param name="width">The new actual width of the window.</param>
    /// <param name="height">The new actual height of the window.</param>
    void set_dimensions(uint32 width, uint32 height);

    /// <summary>
    /// Retrieves the DPI scaling factor of the window.
    /// </summary>
    /// <returns>The DPI scaling factor of the window.</returns>
    float dpi() const;

    /// <summary>
    /// Sets the DPI scaling factor of the window.
    /// </summary>
    /// <param name="dpi">The new DPI scaling factor of the window.</param>
    void set_dpi(float dpi);

    /// <summary>
    /// Retrieves the FPS limit of the window.
    /// </summary>
    /// <returns>The FPS limit of the window.</returns>
    int fps() const;

    /// <summary>
    /// Sets the FPS limit of the window.
    /// </summary>
    /// <param name="fps">The new FPS limit of the window.</param>
    void set_fps(int fps);

    /// <summary>
    /// Converts a logical pixel value to the actual pixel value.
    /// </summary>
    /// <param name="logical">The logical pixel value.</param>
    /// <returns>The actual pixel value.</returns>
    template <typename T>
    T to_actual(const T& logical) const { return logical * _dpi; }

    /// <summary>
    /// Converts an actual pixel value to the logical pixel value.
    /// </summary>
    /// <param name="actual">The actual pixel value.</param>
    /// <returns>The logical pixel value.</returns>
    template <typename T>
    T to_logical(const T& actual) const { return actual / _dpi; }

private:
    sf::RenderWindow _window;
    float _dpi;
    int _fps;
};

#endif
