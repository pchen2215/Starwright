#ifndef __COLOR_H
#define __COLOR_H

namespace color {

    struct rgba {
        uint8 r = 0;
        uint8 g = 0;
        uint8 b = 0;
        uint8 a = 0;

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

    constexpr rgba TEXT_WHITE = { 215, 215, 215, 255 };
    constexpr rgba BODY_GRAY = { 30, 30, 30, 255 };

}

#endif
