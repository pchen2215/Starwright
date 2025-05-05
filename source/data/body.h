#ifndef BODY_H
#define BODY_H

class Body {
public:
    struct Composition {

    };

    // @brief Getter for radius in km.
    double radius() const;
    // @brief Setter for radius in km.
    void set_radius(double radius);
    // @brief Getter for surface area in km^2.
    double surface_area() const;
    // @brief Getter for volume in km^3.
    double volume() const;

    // @brief Forces recalculation of physical properties.
    virtual void update();
private:
    // @brief Material composition
    Composition m_composition;

    // @brief Radius in km.
    double m_radius;
    // @brief Surface area in km^2.
    double m_surface_area;
    // @brief Volume in km^3.
    double m_volume;

    // @brief Mass in kg
    double m_mass;
    void update_mass();
    // @brief Surface gravity in m/s^2
    double m_surface_gravity;
    void update_surface_gravity();
};

#endif
