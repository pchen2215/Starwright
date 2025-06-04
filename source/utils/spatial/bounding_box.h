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
    enum corner { TL, TR, BR, BL };
    BoundingBox() = default;

    /// <summary>
    /// Value constructor.
    /// </summary>
    /// <param name="tl">The top-left corner.</param>
    /// <param name="br">The bottom-right corner.</param>
    BoundingBox(const vec2& tl, const vec2& br): _tl(tl), _br(br) { CHECK_REP; }

    /// <summary>
    /// Checks if the bounding box contains a point.
    /// </summary>
    /// <param name="pt">The point to check.</param>
    /// <returns>true if the bounding box contains the point, else false.</returns>
    bool contains(const vec2& pt) const {
        return _tl.x <= pt.x && pt.x <= _br.x &&
               _br.y <= pt.y && pt.y <= _tl.y;
    }

    /// <summary>
    /// Checks if two bounding boxes overlap.
    /// </summary>
    /// <param name="b1">The first bounding box.</param>
    /// <param name="b2">The second bounding box.</param>
    /// <returns>True if the bounding boxes overlap, else false.</returns>
    static bool overlaps(const BoundingBox& b1, const BoundingBox& b2) {
        return b1._br.x >= b2._tl.x && b2._br.x >= b1._tl.x &&
               b1._tl.y >= b2._br.y && b2._tl.y >= b1._br.y;
    }

    /// <summary>
    /// Retrieves the corners of the bounding box.
    /// </summary>
    /// <returns>The corners of the bounding box, in clockwise order
    /// from the top-left corner.</returns>
    inline std::array<vec2, 4> corners() const {
        return { _tl, (*this)[TR], _br, (*this)[BL] };
    }

    /// <summary>
    /// Sets the top-left corner of the box.
    /// </summary>
    /// <param name="tl">The new top-left corner.</param>
    inline void set_tl(const vec2& tl) { _tl = tl; CHECK_REP; }

    /// <summary>
    /// Sets the top-right corner of the box.
    /// </summary>
    /// <param name="tr">The new top-right corner.</param>
    inline void set_tr(const vec2& tr) { set_x_max(tr.x); set_y_max(tr.y); }

    /// <summary>
    /// Sets the bottom-right corner of the box.
    /// </summary>
    /// <param name="br">The new bottom-right corner.</param>
    inline void set_br(const vec2& br) { _br = br; CHECK_REP; }

    /// <summary>
    /// Sets the bottom-left corner of the box.
    /// </summary>
    /// <param name="bl">The new bottom-left corner.</param>
    inline void set_bl(const vec2& bl) { set_x_min(bl.x); set_y_min(bl.y); }

    /// <summary>
    /// Retrieves the greatest x-value contained by the box.
    /// </summary>
    /// <returns>The greatest x-value contained by the box.</returns>
    inline double x_max() const { return _br.x; }

    /// <summary>
    /// Sets the greatest x-value contained by the box.
    /// </summary>
    /// <param name="x_max">The greatest x-value to be contained by the box.</param>
    inline void set_x_max(double x_max) { _br.x = x_max; CHECK_REP; }

    /// <summary>
    /// Retrieves the smallest x-value contained by the box.
    /// </summary>
    /// <returns>The smallest x-value contained by the box.</returns>
    inline double x_min() const { return _tl.x; }

    /// <summary>
    /// Sets the smallest x-value to be contained by the box.
    /// </summary>
    /// <param name="x_min">The smallest x-value to be contained by the box.</param>
    inline void set_x_min(double x_min) { _tl.x = x_min; CHECK_REP; }

    /// <summary>
    /// Retrieves the greatest y-value contained by the box.
    /// </summary>
    /// <returns>The greatest y-value contained by the box.</returns>
    inline double y_max() const { return _tl.y; }

    /// <summary>
    /// Sets the greatest y-value to be contained by the box.
    /// </summary>
    /// <param name="y_max">The greatest y-value to be contained by the box.</param>
    inline void set_y_max(double y_max) { _tl.y = y_max; CHECK_REP; }

    /// <summary>
    /// Retrieves the smallest y-value contained by the box.
    /// </summary>
    /// <returns>The smallest y-value contained by the box.</returns>
    inline double y_min() const { return _br.y; }

    /// <summary>
    /// Sets the smallest y-value to be contained by the box.
    /// </summary>
    /// <param name="y_min">The smallest y-value to be contained by the box.</param>
    inline void set_y_min(double y_min) { _br.y = y_min; CHECK_REP; }

    /// <summary>
    /// Shifts the bounding box by an x and y offset.
    /// </summary>
    /// <param name="x">The x-offset.</param>
    /// <param name="y">The y-offset.</param>
    inline void shift(double x, double y) {
        _tl.x += x; _br.x += x;
        _tl.y += y; _br.y += y;
    }

    // Subscript Operator
    vec2 operator[](corner c) const {
        switch (c) {
            case TL: return _tl;
            case TR: return { _br.x, _tl.y };
            case BR: return _br;
            case BL: return { _tl.x, _br.y };
            default: abort();
        }
    }

private:
    vec2 _tl; // top-left corner
    vec2 _br; // bottom-right corner
};

#endif
