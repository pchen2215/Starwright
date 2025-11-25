#ifndef __AABB_H
#define __AABB_H

// Lower-level headers
#include "vec2.h"

// Defines
#define CHECK_REP assert(_tl.x <= _br.x && _tl.y >= _br.y)

/// <summary>
/// AABB (axis-aligned bounding box) represents a rectangle in a 2d coordinate plane
/// with rightwards-increasing x and upwards-increasing y. This class is meant to be
/// used internally by the database, not for rendering or final graphical display.
/// </summary>
class AABB {
public:
    using quadrant = uint8;
    static constexpr quadrant TL = 0;
    static constexpr quadrant TR = 1;
    static constexpr quadrant BR = 2;
    static constexpr quadrant BL = 3;

    // Default constructor
    constexpr AABB() = default;

    // Value constructor
    template <typename... Pts>
    constexpr AABB(const Pts&... pts):
        _tl{ DBL_MAX, -DBL_MAX }, _br{ -DBL_MAX, DBL_MAX } {
        for (const vec2& pt: { pts... }) { expand_to_fit(pt); }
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
    static constexpr bool overlaps(const AABB& b1, const AABB& b2) {
        return b1.x_max() >= b2.x_min() && b2.x_max() >= b1.x_min() &&
               b1.y_max() >= b2.y_min() && b2.y_max() >= b1.y_min();
    }

    /// <summary>
    /// Retrieves the center of the bounding box.
    /// </summary>
    /// <returns>The center of the bounding box.</returns>
    constexpr vec2 center() const { return { (_tl.x + _br.x) / 2, (_tl.y + _br.y) / 2 }; }

    /// <summary>
    /// Retrieves a corner point of the box.
    /// </summary>
    /// <param name="c">The corner to retrieve.</param>
    /// <returns>The corner point.</returns>
    constexpr vec2 get_corner(quadrant c) const {
        switch (c) {
            case TL: return _tl;
            case TR: return { _br.x, _tl.y };
            case BR: return _br;
            case BL: return { _tl.x, _br.y };
            default: CRASH;
        }
    }

    /// <summary>
    /// Sets a corner of the box.
    /// </summary>
    /// <param name="c">The corner to set.</param>
    /// <param name="pt">The point to set the corner to.</param>
    constexpr void set_corner(quadrant c, const vec2& pt) {
        switch (c) {
            case TL: _tl = pt; CHECK_REP; break;
            case TR: set_x_max(pt.x); set_y_max(pt.y); break;
            case BR: _br = pt; CHECK_REP; break;
            case BL: set_x_min(pt.x); set_y_min(pt.y); break;
            default: CRASH;
        }
    }

    /// <summary>
    /// Getter for the width of the bounding box.
    /// </summary>
    /// <returns>The width of the bounding box.</returns>
    constexpr double width() const { return _br.x - _tl.x; }

    /// <summary>
    /// Getter for the height of the bounding box.
    /// </summary>
    /// <returns>The height of the bounding box.</returns>
    constexpr double height() const { return _tl.y - _br.y; }

    /// <summary>
    /// Retrieves the greatest x-value contained by the box.
    /// </summary>
    /// <returns>The greatest x-value contained by the box.</returns>
    constexpr double x_max() const { return _br.x; }

    /// <summary>
    /// Sets the greatest x-value contained by the box.
    /// </summary>
    /// <param name="x_max">The greatest x-value to be contained by the box.</param>
    constexpr void set_x_max(double x_max) { _br.x = x_max; CHECK_REP; }

    /// <summary>
    /// Retrieves the smallest x-value contained by the box.
    /// </summary>
    /// <returns>The smallest x-value contained by the box.</returns>
    constexpr double x_min() const { return _tl.x; }

    /// <summary>
    /// Sets the smallest x-value to be contained by the box.
    /// </summary>
    /// <param name="x_min">The smallest x-value to be contained by the box.</param>
    constexpr void set_x_min(double x_min) { _tl.x = x_min; CHECK_REP; }

    /// <summary>
    /// Retrieves the greatest y-value contained by the box.
    /// </summary>
    /// <returns>The greatest y-value contained by the box.</returns>
    constexpr double y_max() const { return _tl.y; }

    /// <summary>
    /// Sets the greatest y-value to be contained by the box.
    /// </summary>
    /// <param name="y_max">The greatest y-value to be contained by the box.</param>
    constexpr void set_y_max(double y_max) { _tl.y = y_max; CHECK_REP; }

    /// <summary>
    /// Retrieves the smallest y-value contained by the box.
    /// </summary>
    /// <returns>The smallest y-value contained by the box.</returns>
    constexpr double y_min() const { return _br.y; }

    /// <summary>
    /// Sets the smallest y-value to be contained by the box.
    /// </summary>
    /// <param name="y_min">The smallest y-value to be contained by the box.</param>
    constexpr void set_y_min(double y_min) { _br.y = y_min; CHECK_REP; }

    /// <summary>
    /// Shifts the bounding box by an x and y offset.
    /// </summary>
    /// <param name="x">The x-offset.</param>
    /// <param name="y">The y-offset.</param>
    constexpr void shift(double x, double y) {
        _tl.x += x; _br.x += x;
        _tl.y += y; _br.y += y;
    }

    /// <summary>
    /// Shifts the bounding box by a vector offset.
    /// </summary>
    /// <param name="offset">The vector offset.</param>
    constexpr void shift(const vec2& offset) { _tl += offset; _br += offset; }

    /// <summary>
    /// Expands the bounding box to fit a point.
    /// There is no effect if it already fits the point.
    /// </summary>
    /// <param name="pt">The point to expand to.</param>
    constexpr void expand_to_fit(const vec2& pt) {
        _tl.x = std::min(pt.x, _tl.x); _br.x = std::max(pt.x, _br.x);
        _tl.y = std::max(pt.y, _tl.y); _br.y = std::min(pt.y, _br.y);
    }

    // Assignment Operators
    constexpr AABB& operator=(const AABB& other) = default;
    constexpr AABB& operator*=(double val) { *this = (*this) * val; return *this; }
    constexpr AABB& operator/=(double val) { *this = (*this) / val; return *this; }

    // Arithmetic Operators
    constexpr AABB operator*(double val) const {
        assert(val >= 0.0);
        const vec2 c = center();
        vec2 offset = _tl - c;
        offset *= val;
        return AABB(c + offset, c - offset);
    }
    constexpr AABB operator/(double val) const {
        assert(val >= 0.0);
        const vec2 c = center();
        vec2 offset = _tl - c;
        offset /= val;
        return AABB(c + offset, c - offset);
    }

    // Comparison Operators
    constexpr bool operator==(const AABB& other) const = default;
    constexpr bool operator!=(const AABB& other) const = default;

private:
    vec2 _tl; // top-left corner
    vec2 _br; // bottom-right corner
};

// Clear defines
#undef CHECK_REP

#endif
