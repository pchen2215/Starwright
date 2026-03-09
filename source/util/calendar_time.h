#ifndef __UTIL_CALENDAR_TIME_H
#define __UTIL_CALENDAR_TIME_H

// =======================================================================================
// CALENDAR CONSTANTS
// =======================================================================================

inline constexpr i32 MONTHS_IN_YEAR = 12;
inline constexpr i32 DAYS_IN_YEAR = 365;
inline constexpr i32 HOURS_IN_YEAR = 365 * 24;
inline constexpr i32 MINUTES_IN_YEAR = 365 * 24 * 60;

inline constexpr i32 DAYS_IN_MONTH[] = {
    -1,  // NULL month
    31 /* Jan */, 28 /* Feb */, 31 /* Mar */, 30 /* Apr */,
    31 /* May */, 30 /* Jun */, 31 /* Jul */, 31 /* Aug */,
    30 /* Sep */, 31 /* Oct */, 30 /* Nov */, 31 /* Dec */
};
inline constexpr i32 HOURS_IN_MONTH[] = {
    -1,  // NULL month
    31 * 24 /* Jan */, 28 * 24 /* Feb */, 31 * 24 /* Mar */, 30 * 24 /* Apr */,
    31 * 24 /* May */, 30 * 24 /* Jun */, 31 * 24 /* Jul */, 31 * 24 /* Aug */,
    30 * 24 /* Sep */, 31 * 24 /* Oct */, 30 * 24 /* Nov */, 31 * 24 /* Dec */
};
inline constexpr i32 MINUTES_IN_MONTH[] = {
    -1,  // NULL month
    31 * 1440 /* Jan */, 28 * 1440 /* Feb */, 31 * 1440 /* Mar */, 30 * 1440 /* Apr */,
    31 * 1440 /* May */, 30 * 1440 /* Jun */, 31 * 1440 /* Jul */, 31 * 1440 /* Aug */,
    30 * 1440 /* Sep */, 31 * 1440 /* Oct */, 30 * 1440 /* Nov */, 31 * 1440 /* Dec */
};

inline constexpr i32 HOURS_IN_DAY = 24;
inline constexpr i32 MINUTES_IN_DAY = 24 * 60;

inline constexpr i32 MINUTES_IN_HOUR = 60;

namespace util {

// =======================================================================================
// timestamp STRUCT DEFINITION
// =======================================================================================

    // Holds data uniquely identifying a specific calendar minute
    struct timestamp {
        u32 y = 1;
        u8 m = 1;
        u8 d = 1;
        u8 hr = 0;
        u8 min = 0;
    };

// =======================================================================================
// UTILITY FUNCTIONS
// =======================================================================================

    /// <summary>
    /// Converts a tick value to the equivalent timestamp.
    /// </summary>
    /// <param name="t">The tick value in minutes since the epoch.</param>
    /// <returns>The timestamp.</returns>
    constexpr timestamp to_timestamp(u64 t) {
        timestamp ts;

        // Extract years
        ts.y += t / MINUTES_IN_YEAR;
        t %= MINUTES_IN_YEAR;

        // Extract months
        for (i32 i = 1; i <= 12; i++) {
            if (t < MINUTES_IN_MONTH[i]) {
                break;
            }
            ts.m++;
            t -= MINUTES_IN_MONTH[i];
        }

        // Extract days/hours/minutes
        ts.d += t / MINUTES_IN_DAY;
        t %= MINUTES_IN_DAY;
        ts.hr = t / MINUTES_IN_HOUR;
        t %= MINUTES_IN_HOUR;
        ts.min = t;
        return ts;
    }

    /// <summary>
    /// Converts a timetamp to the equivalent tick value.
    /// </summary>
    /// <param name="ts">The timestamp.</param>
    /// <returns>The tick value in minutes since the epoch.</returns>
    constexpr u64 to_ticks(const timestamp ts) {
        u64 sum = (ts.y - 1) * MINUTES_IN_YEAR;
        for (i32 i = 1; i < ts.m; i++) {
            sum += MINUTES_IN_MONTH[i];
        }
        sum += (ts.d - 1) * MINUTES_IN_DAY;
        sum += ts.hr * MINUTES_IN_HOUR;
        sum += ts.min;
        return sum;
    }

    /// <summary>
    /// Converts a month from int to string representation. The provided int must be in
    /// the range [1, 12].
    /// </summary>
    /// <param name="m">The in int representation.</param>
    /// <returns>The string name of the month.</returns>
    constexpr const char* month_to_string(const u8 m) {
        static constexpr std::array<const char*, 12> strings = {
            "January", "February", "March", "April",
            "May", "June", "July", "August",
            "October", "September", "November", "December"
        };
        return strings[m - 1];
    }

}

// =======================================================================================
#endif
