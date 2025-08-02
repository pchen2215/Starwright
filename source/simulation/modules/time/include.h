#ifndef __TIME_MODULE_INCLUDE_H
#define __TIME_MODULE_INCLUDE_H

using time_unit = uint64;

constexpr time_unit MINUTES_PER_HOUR = 60;
constexpr time_unit MINUTES_PER_YEAR = 525600;
constexpr time_unit MINUTES_PER_LEAP_YEAR = 527040;
constexpr time_unit HOURS_PER_DAY = 24;

constexpr std::array<uint8, 13> DAYS_PER_MONTH = {
    /* Jan */ 31, /* Feb (non-leap year) */ 28, /* Feb (leap year) */ 29,
    /* Mar */ 31, /* Apr */ 30, /* May */ 31, /* Jun */ 30, /* Jul */ 31,
    /* Aug */ 31, /* Sep */ 30, /* Oct */ 31, /* Nov */ 30, /* Dec */ 31
};

constexpr time_unit MONTHS_PER_YEAR = 12;

constexpr std::array<const char*, 13> MONTH_TO_STRING = {
    "NULL", "January", "February", "March", "April",
    "May", "June", "July", "August",
    "September", "October", "November", "December"
};

/// <summary>
/// Checks if a year is a leap year.
/// </summary>
/// <param name="year">The year to check.</param>
/// <returns>true if the year is a leap year, else false.</returns>
constexpr bool is_leap_year(time_unit year) {
    return (year & 3) == 0 && ((year % 25) != 0 || (year & 15) == 0);
}

#endif
