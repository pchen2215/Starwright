#ifndef __COLOR_H
#define __COLOR_H

namespace color {

    struct rgba {
        uint8_t r = 0;
        uint8_t g = 0;
        uint8_t b = 0;
        uint8_t a = 0;

        // Comparison operators
        inline bool operator==(const rgba& other) const = default;
        inline bool operator!=(const rgba& other) const = default;
    };

    constexpr rgba RED = { 255, 0, 0, 255 };
    constexpr rgba GREEN = { 0, 255, 0, 255 };
    constexpr rgba BLUE = { 0, 0, 255, 255 };
    constexpr rgba WHITE = { 255, 255, 255, 255 };
    constexpr rgba BLACK = { 0, 0, 0, 255 };
    constexpr rgba TRANSPARENT = { 0, 0, 0, 0 };

}

#endif
