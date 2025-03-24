#ifndef BODY_H
#define BODY_H

class Body {
public:
    // @brief Getter for radius, in km.
    uint64_t radius() const;
    // @brief Setter for radius, in km.
    void set_radius(uint64_t radius);
    // @brief Getter for surface area, in km^2.
    uint64_t surface_area() const;
    // @brief Getter for volume, in km^3.
    uint64_t volume() const;
private:
    // @brief Radius, in km.
    uint64_t m_radius;
    // @brief Surface area, in km^2.
    uint64_t m_surface_area;
    // @brief Volume, in km^3.
    uint64_t m_volume;
};

#endif
