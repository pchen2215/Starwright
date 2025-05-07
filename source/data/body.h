#ifndef BODY_H
#define BODY_H

#include "utils/name.h"

class Body {
public:
    // @brief Getter for name.
    Name& name();
    // @brief Const getter for name.
    const Name& name() const;
    // @brief Getter for radius, in km.
    double radius() const;
    // @brief Setter for radius, in km.
    void set_radius(double radius);
    // @brief Getter for surface area, in km^2.
    double surface_area() const;
    // @brief Getter for volume, in km^3.
    double volume() const;
protected:
    // @brief Protected default constructor. Body should never be directly instantiated.
    Body(const std::string& name, double radius = 0.0);
private:
    // @brief Name of the body.
    Name m_name;
    // @brief Radius in km.
    double m_radius;
    // @brief Surface area in km^2.
    double m_surface_area;
    // @brief Volume in km^3.
    double m_volume;
};

#endif
