#ifndef __CAMERA_H
#define __CAMERA_H

#include "common/math/aabb.h"
#include "game/game_window.h"

class Camera {
public:
    Camera() = delete;
    Camera(const GameWindow& window);

    /// <summary>
    /// Translates a logical point on screen to the corresponding
    /// point in the galaxy.
    /// </summary>
    /// <param name="pt">The logical point on screen to translate.</param>
    /// <returns>The corresponding point in the galaxy.</returns>
    vec2 screen_to_galaxy(const vec2& pt) const;

    /// <summary>
    /// Translates a point in the galaxy to the corresponding
    /// logical point on screen.
    /// </summary>
    /// <param name="pt">The point in the galaxy to translate.</param>
    /// <returns>The corresponding logical point on screen.</returns>
    vec2 galaxy_to_screen(const vec2& pt) const;

    /// <summary>
    /// Retrieves the camera's bounding box in the galaxy.
    /// </summary>
    /// <returns>The camera's bounding box in the galaxy.</returns>
    const AABB& bounding_box() const;

    /// <summary>
    /// Setter for the camera's bounding box in the galaxy. If the new bounding
    /// box does not conform to the screen's aspect ratio, the lesser of the
    /// bounding width or height will be increased until the aspect ratios match.
    /// The zoom level of the camera will be adjusted accordingly.
    /// </summary>
    /// <param name="bbox">The bounding box to set to.</param>
    void set_bounding_box(const AABB& bbox);

    /// <summary>
    /// Retrieves the center of the camera in the galaxy.
    /// </summary>
    /// <returns>The center point of the camera in the galaxy.</returns>
    vec2 center() const;

    /// <summary>
    /// Setter for the camera's center point in the galaxy.
    /// The zoom level of the camera will be preserved.
    /// </summary>
    /// <param name="pt">The center point of the camera in the galaxy.</param>
    void set_center(const vec2& pt);

    /// <summary>
    /// Shifts the camera through the galaxy by an x and y offset.
    /// </summary>
    /// <param name="x">The x-offset.</param>
    /// <param name="y">The y-offset.</param>
    void shift(double x, double y);

    /// <summary>
    /// Shifts the camera through the galaxy by an offset.
    /// </summary>
    /// <param name="offset">The offset.</param>
    void shift(const vec2& offset);

    /// <summary>
    /// Retrieves the current zoom level of the camera.
    /// </summary>
    /// <returns>The zoom level of the camera in AU per
    /// logical pixel</returns>
    float zoom() const;

    /// <summary>
    /// Setter for the camera's zoom level. The camera's bounding box
    /// in the galaxy will be adjusted accordingly.
    /// </summary>
    /// <param name="zoom_level">The new zoom level.</param>
    void set_zoom(float zoom);

    /// <summary>
    /// Zooms the camera in or out by a given percentage. The camera's
    /// bounding box in the galaxy will be adjusted accordingly.
    /// </summary>
    /// <param name="z">The percentage to zoom in or out by.</param>
    void zoom(float z);

    /// <summary>
    /// Zooms the camera in or out by a given percentage while preserving
    /// the relation between screen and galaxy position of a given point.
    /// In order words, it guarantees that screen_to_galaxy(pt) is the same
    /// point before and after the zoom.
    /// </summary>
    /// <param name="z">The percentage to zoom in or out by.</param>
    /// <param name="pt">The logical point on screen to preserve.</param>
    void zoom_preserve_point(float z, const vec2& pt);

private:
    const GameWindow& _window;
    AABB _bbox;
    float _zoom;

    /// <summary>
    /// Rebuilds the bounding box with current screen dimensions and zoom level.
    /// The center of the bounding box will remain the same.
    /// </summary>
    void rebuild_bbox();
};

#endif
