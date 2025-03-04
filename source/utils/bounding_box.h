#ifndef BOUNDING_BOX_H
#define BOUNDING_BOX_H

#include "vec2.h"

class BoundingBox {
    class MapCamera;
public:
    /**
     * @brief Default constructor.
     *
     * Creates a bounding box that cannot contain anything.
     */
    BoundingBox():
        m_tl(1, -1), m_br(-1, 1) { }

    /**
     * @brief Constructor.
     * @param top_left The top-left cprner of the bounding box.
     * @param bottom_right The bottom-right corner of the bounding box.
     */
    BoundingBox(const Vec2& top_left, const Vec2& bottom_right):
        m_tl(top_left), m_br(bottom_right) {
        // Confirm that the top-left corner is up and left of the bottom-right corner
        assert(top_left.x <= bottom_right.x && top_left.y >= bottom_right.y);
    }

    /**
     * @brief Checks if a given point is located within the bounding box.
     * @param pt The point to check.
     * @returns True if the point is within the bounding box, false otherwise.
     */
    inline bool contains(const Vec2& pt) const {
        return m_tl.x <= pt.x && m_tl.y >= pt.y
            && m_br.x >= pt.x && m_br.y <= pt.y;
    }

    // @brief Getter for top-left corner.
    inline const Vec2& top_left() const {
        return m_tl;
    }
    // @brief Setter for top-left corner.
    inline void set_top_left(const Vec2& top_left) {
        m_tl = top_left;
    }
    // @brief Getter for bottom-right corner.
    inline const Vec2& bottom_right() const {
        return m_br;
    }
    // @brief Setter for bottom-right corner.
    void set_bottom_right(const Vec2& bottom_right) {
        m_br = bottom_right;
    }

    // @brief Getter for width
    long double width() const {
        return fabs(m_tl.x - m_br.x);
    }
    // @brief Getter for height
    long double height() const {
        return fabs(m_tl.y - m_br.y);
    }
private:
    Vec2 m_tl;
    Vec2 m_br;
};

#endif
