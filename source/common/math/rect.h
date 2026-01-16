#ifndef __RECT_H
#define __RECT_H

// Lower-level headers
#include "math.h"
#include "vec2.h"

/// <summary>
/// rect represents an axis-aligned rectangle defined by the x
/// and y values of a corner and the width and height of the rectangle.
/// The canonical corner of reference used for rectangle operations is
/// the bottom-left corner.
/// </summary>
struct rect {
    using corner = uint8;
    static constexpr corner TL = 0;
    static constexpr corner TR = 1;
    static constexpr corner BR = 2;
    static constexpr corner BL = 3;

    double x = 0;
    double y = 0;
    double w = 0;
    double h = 0;

    constexpr rect() = default;

    constexpr rect(vec2 pt1, vec2 pt2) {
        x = std::min(pt1.x, pt2.x);
        y = std::min(pt1.y, pt2.y);
        w = std::max(pt1.x, pt2.x) - x;
        h = std::max(pt1.y, pt2.y) - y;
    }

    template <typename T, typename U, typename V, typename W>
    constexpr rect(T x, U y, V w, W h): x(x), y(y), w(w), h(h) {
        static_assert(std::is_arithmetic<T>::value, "vec2 type must be numeric");
        static_assert(std::is_arithmetic<U>::value, "vec2 type must be numeric");
        static_assert(std::is_arithmetic<V>::value, "vec2 type must be numeric");
        static_assert(std::is_arithmetic<W>::value, "vec2 type must be numeric");
    }

    /// <summary>
    /// Checks if the rect is normal.
    /// The rect must be normal for all rect operations to work properly.
    /// </summary>
    /// <returns>true if the rect is normal, else false.</returns>
    constexpr bool normal() const { return w >= 0 && h >= 0; }

    /// <summary>
    /// Creates an equivalent rect with positive width and height values.
    /// </summary>
    /// <returns>The normalized rect.</returns>
    constexpr rect normalize() const {
        rect normalized = { x, y, w, h };
        if (w < 0) { normalized.x += w; normalized.w = -w; }
        if (h < 0) { normalized.y += h; normalized.h = -h; }
        return normalized;
    }

    /// <summary>
    /// Shifts the rect.
    /// </summary>
    /// <param name="x">The x-value of the offset.</param>
    /// <param name="y">The y-value of the offset.</param>
    constexpr void shift(double x, double y) {
        this->x += x;
        this->y += y;
    }

    /// <summary>
    /// Shifts the rect.
    /// </summary>
    /// <param name="offset">The offset.</param>
    constexpr void shift(vec2 offset) { shift(offset.x, offset.y); }

    /// <summary>
    /// Calculates the area of the rect.
    /// </summary>
    /// <returns>The area of the rect.</returns>
    constexpr double area() const {
        assert(normal());
        return w * h;
    }

    /// <summary>
    /// Calculates the perimeter of the rect.
    /// </summary>
    /// <returns>The perimeter of the rect.</returns>
    constexpr double perimeter() const {
        assert(normal());
        return 2 * (w + h);
    }

    /// <summary>
    /// Checks if the rect contains a given point.
    /// </summary>
    /// <param name="pt">The point.</param>
    /// <returns>true if the point lies within the rect, else false.</returns>
    constexpr bool contains(vec2 pt) const {
        assert(normal());
        return x <= pt.x && pt.x <= x + w && y <= pt.y && pt.y <= y + h;
    }

    /// <summary>
    /// Checks if two rects overlap.
    /// </summary>
    /// <param name="r1">The first rect.</param>
    /// <param name="r2">The second rect.</param>
    /// <returns>true if the rects overlap, else false.</returns>
    static constexpr bool overlaps(rect r1, rect r2) {
        assert(r1.normal() && r2.normal());
        return r1.x + r1.w >= r2.x && r2.x + r2.w >= r1.x &&
               r1.y + r1.h >= r2.y && r2.y + r2.h >= r1.y;
    }

    /// <summary>
    /// Gets the center point of the rect as a vec2.
    /// </summary>
    /// <returns>The center point.</returns>
    constexpr vec2 get_center() const {
        assert(normal());
        return { x + w / 2, y + h / 2 };
    }

    /// <summary>
    /// Gets a corner point of the rect as a vec2.
    /// </summary>
    /// <param name="c">Which corner to get.</param>
    /// <returns>The corner point.</returns>
    constexpr vec2 get_corner(corner c) const {
        assert(normal());
        switch (c) {
            case TL: return { x, y + h };
            case TR: return { x + w, y + h };
            case BR: return { x + w, y };
            case BL: return { x, y };
            default: util::abort("Unrecognized corner");
        }
    }
};

#endif
