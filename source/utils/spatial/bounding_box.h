#ifndef __BOUNDING_BOX_H
#define __BOUNDING_BOX_H

#include "vec2.h"

/// <summary>
/// Represents a rectangle in a 2d coordinate plane with rightwards-increasing x and
/// upwards-increasing y. This class is meant to be used internally by the database,
/// not for rendering or final graphical display.
/// </summary>
class BoundingBox {
    #define CHECK_REP assert(_tl.x <= _br.x && _tl.y >= _br.y)
public:
    enum corner: uint8_t { TL = 0, TR, BR, BL };
    BoundingBox() = default;

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="pts">The points to fit into the bounding box.
    /// The bounding box will be just large enough to fit all points.
    /// The vector must not be empty.</param>
    BoundingBox(const std::vector<vec2>& pts):
        _tl{ DBL_MAX, -DBL_MAX }, _br{ -DBL_MAX, DBL_MAX } {
        assert(!pts.empty());
        for (const vec2& pt: pts) { expand_to_fit(pt); }
        CHECK_REP;
    }

    /// <summary>
    /// Checks if the bounding box contains a point.
    /// </summary>
    /// <param name="pt">The point to check.</param>
    /// <returns>true if the bounding box contains the point, else false.</returns>
    constexpr bool contains(const vec2& pt) const {
        return x_min() <= pt.x && pt.x <= x_max() &&
               y_min() <= pt.y && pt.y <= y_max();
    }

    /// <summary>
    /// Checks if two bounding boxes overlap.
    /// </summary>
    /// <param name="b1">The first bounding box.</param>
    /// <param name="b2">The second bounding box.</param>
    /// <returns>true if the bounding boxes overlap, else false.</returns>
    constexpr static bool overlaps(const BoundingBox& b1, const BoundingBox& b2) {
        return b1.x_max() >= b2.x_min() && b2.x_max() >= b1.x_min() &&
               b1.y_max() >= b2.y_min() && b2.y_max() >= b1.y_min();
    }

    /// <summary>
    /// Retrieves the center of the bounding box.
    /// </summary>
    /// <returns>The center of the bounding box.</returns>
    constexpr inline vec2 center() const { return { (_tl.x + _br.x) / 2, (_tl.y + _br.y) / 2 }; }

    /// <summary>
    /// Retrieves a corner point of the box.
    /// </summary>
    /// <param name="c">The corner to retrieve.</param>
    /// <returns>The corner point.</returns>
    constexpr inline vec2 get_corner(corner c) const {
        switch (c) {
            case TL: return _tl;
            case TR: return { _br.x, _tl.y };
            case BR: return _br;
            case BL: return { _tl.x, _br.y };
            default: abort();
        }
    }

    /// <summary>
    /// Sets a corner of the box.
    /// </summary>
    /// <param name="c">The corner to set.</param>
    /// <param name="pt">The point to set the corner to.</param>
    constexpr inline void set_corner(corner c, const vec2& pt) {
        switch (c) {
            case TL: _tl = pt; CHECK_REP; break;
            case TR: set_x_max(pt.x); set_y_max(pt.y); break;
            case BR: _br = pt; CHECK_REP; break;
            case BL: set_x_min(pt.x); set_y_min(pt.y); break;
            default: abort();
        }
    }

    /// <summary>
    /// Getter for the width of the bounding box.
    /// </summary>
    /// <returns>The width of the bounding box.</returns>
    constexpr inline double width() const { return _br.x - _tl.x; }

    /// <summary>
    /// Getter for the height of the bounding box.
    /// </summary>
    /// <returns>The height of the bounding box.</returns>
    constexpr inline double height() const { return _tl.y - _br.y; }

    /// <summary>
    /// Retrieves the greatest x-value contained by the box.
    /// </summary>
    /// <returns>The greatest x-value contained by the box.</returns>
    constexpr inline double x_max() const { return _br.x; }

    /// <summary>
    /// Sets the greatest x-value contained by the box.
    /// </summary>
    /// <param name="x_max">The greatest x-value to be contained by the box.</param>
    constexpr inline void set_x_max(double x_max) { _br.x = x_max; CHECK_REP; }

    /// <summary>
    /// Retrieves the smallest x-value contained by the box.
    /// </summary>
    /// <returns>The smallest x-value contained by the box.</returns>
    constexpr inline double x_min() const { return _tl.x; }

    /// <summary>
    /// Sets the smallest x-value to be contained by the box.
    /// </summary>
    /// <param name="x_min">The smallest x-value to be contained by the box.</param>
    constexpr inline void set_x_min(double x_min) { _tl.x = x_min; CHECK_REP; }

    /// <summary>
    /// Retrieves the greatest y-value contained by the box.
    /// </summary>
    /// <returns>The greatest y-value contained by the box.</returns>
    constexpr inline double y_max() const { return _tl.y; }

    /// <summary>
    /// Sets the greatest y-value to be contained by the box.
    /// </summary>
    /// <param name="y_max">The greatest y-value to be contained by the box.</param>
    constexpr inline void set_y_max(double y_max) { _tl.y = y_max; CHECK_REP; }

    /// <summary>
    /// Retrieves the smallest y-value contained by the box.
    /// </summary>
    /// <returns>The smallest y-value contained by the box.</returns>
    constexpr inline double y_min() const { return _br.y; }

    /// <summary>
    /// Sets the smallest y-value to be contained by the box.
    /// </summary>
    /// <param name="y_min">The smallest y-value to be contained by the box.</param>
    constexpr inline void set_y_min(double y_min) { _br.y = y_min; CHECK_REP; }

    /// <summary>
    /// Shifts the bounding box by an x and y offset.
    /// </summary>
    /// <param name="x">The x-offset.</param>
    /// <param name="y">The y-offset.</param>
    constexpr inline void shift(double x, double y) {
        _tl.x += x; _br.x += x;
        _tl.y += y; _br.y += y;
    }

    /// <summary>
    /// Shifts the bounding box by a vector offset.
    /// </summary>
    /// <param name="offset">The vector offset.</param>
    constexpr inline void shift(const vec2& offset) { _tl += offset; _br += offset; }

    /// <summary>
    /// Expands the bounding box to fit a point.
    /// There is no effect if it already fits the point.
    /// </summary>
    /// <param name="pt">The point to expand to.</param>
    constexpr inline void expand_to_fit(const vec2& pt) {
        _tl.x = std::min(pt.x, _tl.x); _br.x = std::max(pt.x, _br.x);
        _tl.y = std::max(pt.y, _tl.y); _br.y = std::min(pt.y, _br.y);
    }

    // Assignment Operators
    constexpr inline BoundingBox& operator=(const BoundingBox& bbox) = default;
    inline BoundingBox& operator*=(double val) { *this = (*this) * val; return *this; }
    inline BoundingBox& operator/=(double val) { *this = (*this) / val; return *this; }

    // Arithmetic Operators
    inline BoundingBox operator*(double val) const {
        assert(val >= 0.0);
        const vec2 c = center();
        vec2 offset = _tl - c;
        offset *= val;
        return BoundingBox({ c + offset, c - offset });
    }
    inline BoundingBox operator/(double val) const {
        assert(val >= 0.0);
        const vec2 c = center();
        vec2 offset = _tl - c;
        offset /= val;
        return BoundingBox({ c + offset, c - offset });
    }

    // Comparison Operators
    constexpr inline bool operator==(const BoundingBox& bbox) const = default;
    constexpr inline bool operator!=(const BoundingBox& bbox) const = default;

private:
    vec2 _tl; // top-left corner
    vec2 _br; // bottom-right corner
};

#endif
