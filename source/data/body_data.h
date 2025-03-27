#ifndef BODY_DATA_H
#define BODY_DATA_H

class BodyData {
public:
    // @brief Getter for radius, in km.
    double radius() const;
    // @brief Setter for radius, in km.
    void set_radius(double radius);
    // @brief Getter for surface area, in km^2.
    double surface_area() const;
    // @brief Getter for volume, in km^3.
    double volume() const;
private:
    // @brief Radius in km.
    double m_radius;
    // @brief Surface area in km^2.
    double m_surface_area;
    // @brief Volume in km^3.
    double m_volume;
};

#endif
