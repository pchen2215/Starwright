#ifndef __CONFIG_H
#define __CONFIG_H

// =======================================================================================
// config STRUCT DEFINITION
// =======================================================================================

struct config {
    // Game settings

    // Controls

    // UI settings
    f32 dpi = 1.0;

    // Video settings
    u16 window_w = 1920;
    u16 window_h = 1080;

    // Equality operator
    constexpr bool operator==(const config&) const = default;

    // Inequality operator
    constexpr bool operator!=(const config&) const = default;
};

// =======================================================================================
#endif
