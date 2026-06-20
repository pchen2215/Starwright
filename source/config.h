#ifndef __CONFIG_H
#define __CONFIG_H

namespace config {

// ================================================================================================
// config::data STRUCT DEFINITION

    struct data {
        // Game settings

        // Controls

        // UI settings
        f32 dpi = 1.0;

        // Video settings

        constexpr bool operator==(const data&) const = default;
        constexpr bool operator!=(const data&) const = default;
    };

}

#endif
