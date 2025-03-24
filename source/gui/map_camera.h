#ifndef MAP_CAMERA_H
#define MAP_CAMERA_H

#include <SDL3/SDL.h>
#include "../utils/vec2.h"
#include "../utils/bounding_box.h"
#include "../mapobjects/map_object.h"

class MapCamera {
public:
    /**
     * @brief Default constructor.
     * @param window The window that the camera is associated with.
     * @param position The position of the camera in the galaxy.
     * @param scaling How many AU will be represented by a single pixel.
     */
    MapCamera(SDL_Window* window, const Vec2& position = Vec2(0, 0), long double scaling = 1.0);

    // @brief Updates the state of the camera.
    void update();

    // @brief Getter for position.
    const Vec2& position() const;
    // @brief Setter for position.
    void set_position(const Vec2& position);
    // @brief Shifts the camera position by an offset.
    void shift(const Vec2& offset);
    // @brief Shifts the camera based on cursor position.
    void cursor_shift(const Vec2& cursor_position_old, const Vec2& cursor_position_new);

    // @brief Setter for lockon target.
    void set_lockon(const MapObject* lockon);
    // @brief Getter for lockon target.
    const MapObject* lockon() const;

    // @brief Getter for scaling.
    long double scaling() const;
    // @brief Setter for scaling.
    void set_scaling(long double scaling);
    // @brief Zooms in or out by a given percentage.
    void zoom(float zoom);
    // @brief Zooms based on cursor position.
    void cursor_zoom(float zoom, const Vec2& cursor_position);

    /**
     * @brief Translates galaxy coordinates to screen coordinates.
     * @param coordinates The galaxy coordinates.
     * @returns The screen coordinates.
     */
    Vec2 get_screen_position(const Vec2& coordinates) const;

    /**
     * @brief Translates screen coordinates to galaxy coordinates.
     * @param coordinates The screen coordinates.
     * @returns The galaxy coordinates.
     */
    Vec2 get_galaxy_position(const Vec2& coordinates) const;

    /**
     * @brief Translates galaxy distance to screen distance.
     * @param distance The galaxy distance in AU.
     * @returns The screen distance in pixels.
     */
    double get_screen_distance(double distance) const;

    /**
     * @brief Translates screen distance to galaxy distance.
     * @param distance The screen distance in pixel.
     * @returns The galaxy distance in AU.
     */
    double get_galaxy_distance(double distance) const;

    /**
     * @brief Finds if the given galaxy coordinates lie within camera coverage.
     * @param coordinates The coordinates to test.
     * @returns Whether or not the coordinates lie within camera coverage.
     */
    bool in_view(const Vec2& coordinates) const;
private:
    SDL_Window* const m_window;
    int m_window_x;
    int m_window_y;
    long double m_aspect_ratio;

    Vec2 m_position;
    const MapObject* m_lockon;
    BoundingBox m_bbox;
    long double m_scaling; // how many AU a single pixel represents

    void update_bbox();
};

#endif
