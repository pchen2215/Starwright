#pragma once

namespace mat {

// ================================================================================================
// mat::ellip STRUCT DEFINITION

    template <typename T>
    struct ellip {
        vec2<T> c;
        T rx = 0;
        T ry = 0;
        T rot = 0;
    };

    using ellipf = ellip<f32>;
    using ellipd = ellip<f64>;

// ================================================================================================
// ELLIPSE FUNCTIONS

    template <typename T>
    vec2<T> at_parametric(ellip<T> e, f64 t) {
        const T x = e.rx * std::cos(t);
        const T y = e.ry * std::sin(t);

        const T rcos = std::cos(e.rot);
        const T rsin = std::sin(e.rot);

        return {
            e.c.x + (x * rcos) - (y * rsin),
            e.c.y + (x * rsin) + (y * rcos)
        };
    }

    template <typename T>
    vec2<T> at_polar(ellip<T> e, f64 angle) {
        angle -= e.rot;
        const f64 t = std::atan2(e.rx * std::sin(angle), e.ry * std::cos(angle));
        return at_parametric(e, t);
    }

// ================================================================================================
// UTILITY FUNCTIONS

    template <typename T, typename U>
    constexpr ellip<T> ellip_cast(ellip<U> e) {
        return {
            .c = vec2_cast<T>(e.c),
            .rx = (T)e.rx,
            .ry = (T)e.ry,
            .rot = (T)e.rot
        };
    }

}

// ================================================================================================
