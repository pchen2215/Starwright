#ifndef __MAP_CAMERA_H
#define __MAP_CAMERA_H

// Other-directory headers
#include "common/math/aabb.h"

class MapCamera {
public:
    MapCamera();

    /// <summary>
    /// Converts a point on screen in logical pixels to the corresponding
    /// map coordinates through the camera view.
    /// </summary>
    /// <param name="pt">The screen point in logical pixels.</param>
    /// <returns>The map coordinates in AU</returns>
    vec2 to_map(const vec2& pt) const;

    /// <summary>
    /// Converts map coordinates to the corresponding point on screen
    /// in logical pixels through the camera view.
    /// </summary>
    /// <param name="pt">The map coordinates in AU.</param>
    /// <returns>The point on screen in logical pixels.</returns>
    vec2 to_screen(const vec2& pt) const;

    /// <summary>
    /// Retrieves the bounds of the camera view of the map.
    /// </summary>
    /// <returns>The bounds of the camera.</returns>
    const AABB& bounds() const;

    /// <summary>
    /// Sets the bounds of the camera view of the map.
    /// </summary>
    /// <param name="bounds">The bounds of the camera.</param>
    void set_bounds(const AABB& bounds);

    /// <summary>
    /// Sets the center of the camera to the provided map coordinates.
    /// The current zoom level will be preserved.
    /// </summary>
    /// <param name="pt">The map coordinates to center the camera on.</param>
    void set_center(const vec2& pt);

    /// <summary>
    /// Shifts the camera through the map.
    /// </summary>
    /// <param name="x">The x-value of the shift.</param>
    /// <param name="y">The y-value of the shift.</param>
    void shift(double x, double y);

    /// <summary>
    /// Shifts the camera through the map.
    /// </summary>
    /// <param name="val">The value of the shift.</param>
    void shift(const vec2& val);

    /// <summary>
    /// Retrieves the zoom level of the camera in AU per pixel.
    /// </summary>
    /// <returns>The zoom level in AU per pixel.</returns>
    float zoom() const;

    /// <summary>
    /// Sets the zoom level. The camera bounds will be adjusted
    /// while preserving the center point on the map.
    /// </summary>
    /// <param name="zoom">The new zoom level.</param>
    void set_zoom(float z);

    /// <summary>
    /// Zooms the camera by a certain percentage. The camera bounds
    /// will be adjusted while preserving the center point on the map.
    /// </summary>
    /// <param name="z">The percentage to zoom.</param>
    void zoom_in(float z);

    /// <summary>
    /// Zooms the camera by a certain percentage. The camera bounds
    /// will be adjusted while preserving the provided point on the map,
    /// i.e. the return value of to_map(pt) is preserved before and
    /// after the zoom.
    /// </summary>
    /// <param name="z">The percentage to zoom.</param>
    /// <param name="pt">The point on screen to preserve.</param>
    void zoom_into(float z, const vec2& pt);

    /// <summary>
    /// Sets the screen properties used by the camera for point/coordinate
    /// translation.
    /// </summary>
    /// <param name="w">The screen width of the camera in logical pixels.</param>
    /// <param name="h">The screen height of the camera in logical pixels.</param>
    void set_screen_properties(uint16 w, uint16 h);

private:
    AABB _bbox;
    float _zoom;

    // Screen properties
    uint16 _w_screen;
    uint16 _h_screen;

    /// <summary>
    /// Reconstructs the bounding box with the current screen
    /// dimensions and zoom level.
    /// </summary>
    void rebuild_bounds();
};

#endif
