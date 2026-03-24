#ifndef __CONFIG_H
#define __CONFIG_H

namespace config {

// =======================================================================================
// data STRUCT DEFINITION
// =======================================================================================

    struct data {
        // Game settings

        // Controls

        // UI settings
        f32 dpi = 1.0;

        // Video settings
        u8 fps = 60;

        // Equality operator
        constexpr bool operator==(const data&) const = default;

        // Inequality operator
        constexpr bool operator!=(const data&) const = default;
    };

}

// =======================================================================================
#endif
