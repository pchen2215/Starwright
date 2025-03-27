#ifndef UNITS_H
#define UNITS_H

namespace units {

    constexpr inline double km_to_au(double km) {
        return km / 149597870.7;
    }
    constexpr inline double km_to_ly(double km) {
        return km / 9460730472580.8;
    }

    constexpr inline double au_to_km(double au) {
        return au * 149597870.7;
    }
    constexpr inline double au_to_ly(double au) {
        return au / 63241.077;
    }

    constexpr inline double ly_to_km(double ly) {
        return ly * 9460730472580.8;
    }
    constexpr inline double ly_to_au(double ly) {
        return ly * 63241.077;
    }

}

#endif
