#ifndef __RECT_H
#define __RECT_H

#include <algorithm>
#include <array>

namespace mat {

// ================================================================================================
// rect CLASS DEFINITION

    /// <summary>
    /// mat::rect represents an axis-aligned, positive-y-up rectangle in Cartesian space.
    /// </summary>
    template <typename T>
    class rect {
    public: // ===============================================================================
        // CONSTRUCTORS

        // Default ctor
        rect():
            _x(0), _y(0), _w(0), _h(0) { }

        // Value ctor. Assumes (x, y) to be the bottom-left corner of the rectangle.
        rect(const T x, const T y, const T w, const T h):
            _x(x), _y(y), _w(w), _h(h) {
            normalize();
        }

        // Value ctor. Constructs a rectangle from two of its corner points.
        rect(const vec2<T> a, const vec2<T> b):
            _x(std::min(a.x, b.x)), _y(std::min(a.y, b.y)), _w(std::max(a.x, b.x) - _x),
            _h(std::max(a.y, b.y) - _y) { }

        // Default copy ctor
        rect(const rect&) = default;

        // ===================================================================================
        // PROPERTIES

        T width() const {
            assert(is_normal());
            return _w;
        }

        T height() const {
            assert(is_normal());
            return _h;
        }

        // Returns the x-value of the left side
        T left() const {
            assert(is_normal());
            return _x;
        }

        // Returns the x-value of the right side
        T right() const {
            assert(is_normal());
            return _x + _w;
        }

        // Returns the y-value of the top side
        T top() const {
            assert(is_normal());
            return _y + _h;
        }

        // Returns the y-value of the bottom side
        T bot() const {
            assert(is_normal());
            return _y;
        }

        // Returns the top-left corner
        vec2<T> tl() const {
            return { left(), top() };
        }

        // Returns the top-right corner
        vec2<T> tr() const {
            return { right(), top() };
        }

        // Returns the bottom-right corner
        vec2<T> br() const {
            return { right(), bot() };
        }

        // Returns the bottom-left corner
        vec2<T> bl() const {
            return { left(), bot() };
        }

        // Returns the area
        T area() const {
            assert(is_normal());
            return _w * _h;
        }

        // Returns the perimeter
        T perimeter() const {
            assert(is_normal());
            return (2 * _w) + (2 * _h);
        }

        // ===================================================================================
        // OPERATIONS

        // Returns the center point
        vec2<T> center() const {
            assert(is_normal());
            return { _x + (_w / 2), _y + (_h / 2) };
        }

        // Splits the rect into its four quarters. Returns an array of the quarters ordered
        // clockwise from the top-left quarter.
        std::array<rect, 4> split4() const {
            const vec2<T> c = center();

            std::array<rect, 4> result;
            result[0] = rect(c, tl());
            result[1] = rect(c, tr());
            result[2] = rect(c, br());
            result[3] = rect(c, bl());
            return result;
        }

        // Checks if the rect contains a point. Returns true for points lying on the edge.
        bool contains(const vec2<T> pt) const {
            return left() <= pt.x && pt.x <= right() && bot() <= pt.y && pt.y <= top();
        }

        // Checks if the rect contains another rect. Returns false if any part of the other
        // rect lies outside.
        bool contains(const rect r) const {
            return left() <= r.left() && right() <= r.right()
                && bot() <= r.bot() && top() <= r.top();
        }

        // Casts to a rect of a different type
        template<typename U>
        rect<U> cast() const {
            return rect<U>((U)_x, (U)_y, (U)_w, (U)_h);
        }

        // ===================================================================================
        // MODIFIERS

        // Moves the rectangle along the axes
        void shift(T dx, T dy) {
            _x += dx;
            _y += dy;
        }

    private: // ==============================================================================
        // PRIVATE MEMBERS

        T _x;
        T _y;
        T _w;
        T _h;

        // Enforces non-negative width/height value
        void normalize() {
            if (_w < 0) {
                _x += _w;
                _w = -_w;
            }
            if (_h < 0) {
                _y += _h;
                _h = -_h;
            }
        }

        // Checks if the width and height are non-negative
        bool is_normal() const {
            return !(_w < 0 || _h < 0);
        }

    };

    using rectf = rect<f32>;
    using rectd = rect<f64>;

// ================================================================================================
// UTILITY FUNCTIONS

    // Checks if two rects intersect
    template <typename T>
    constexpr bool intersects(const rect<T>& r1, const rect<T>& r2) {
        return r1.left() <= r2.right() && r2.left() <= r1.right()
            && r1.bot() <= r2.top() && r2.bot() <= r1.top();
    }

}

#endif
