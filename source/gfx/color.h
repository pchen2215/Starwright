#ifndef __GFX_COLOR_H
#define __GFX_COLOR_H

namespace gfx {

    struct rgba {
        u8 r = 0;
        u8 g = 0;
        u8 b = 0;
        u8 a = 0;

        constexpr bool operator==(const rgba& other) const = default;
        constexpr bool operator!=(const rgba& other) const = default;
    };

}

#endif
