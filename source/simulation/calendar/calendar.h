#ifndef __CALENDAR_H
#define __CALENDAR_H

#include <string_view>

namespace calendar {

    using unit = uint32_t;
    constexpr inline unit EPOCH_YEAR = 1;

    constexpr inline unit MINUTES_PER_HOUR = 60;
    constexpr inline unit MINUTES_PER_YEAR = 525600;
    constexpr inline unit MINUTES_PER_LEAP_YEAR = 527040;

    constexpr inline unit HOURS_PER_DAY = 24;
    constexpr inline std::array<uint8_t, 13> DAYS_PER_MONTH = {
        31, // Jan
        28, // Feb (non-leap year)
        29, // Feb (leap year)
        31, // Mar
        30, // Apr
        31, // May
        30, // Jun
        31, // Jul
        31, // Aug
        30, // Sep
        31, // Oct
        30, // Nov
        31  // Dec
    };
    constexpr inline unit MONTHS_PER_YEAR = 12;

    constexpr inline std::array<std::string_view, 13> MONTH_TO_STRING = {
        "INVALID MONTH",
        "January",
        "February",
        "March",
        "April",
        "May",
        "June",
        "July",
        "August",
        "September",
        "October",
        "November",
        "December"
    };

    /// <summary>
    /// Class Time respresents a discrete calendar time with minute precision.
    /// It properly accounts for leap years.
    /// </summary>
    class Time {
    public:
        /* Construction */
        Time() = delete;
        Time(const Time& t) = default;
        Time(unit t);

        /// <summary>
        /// Advances the time by specified number of minutes.
        /// </summary>
        /// <param name="t">The number of minutes to step.<param>
        /// <returns>The time after stepping.</returns>
        const Time& step(unit t);

        /// <summary>
        /// Getter for minutes since the epoch (00:00:00 on 01/01/0001)
        /// </summary>
        /// <returns>The number of minutes since the epoch.</returns>
        unit minutes_since_epoch() const;

        /// <summary>
        /// Getter for year.
        /// </summary>
        /// <returns>The year.</returns>
        unit year() const;

        /// <summary>
        /// Getter for month.
        /// </summary>
        /// <returns>The month.</returns>
        unit month() const;

        /// <summary>
        /// Getter for day.
        /// </summary>
        /// <returns>The day.</returns>
        unit day() const;

        /// <summary>
        /// Getter for hour.
        /// </summary>
        /// <returns>The hour.</returns>
        unit hour() const;

        /// <summary>
        /// Getter for minute.
        /// </summary>
        /// <returns>The minute.</returns>
        unit minute() const;

        // Assignment Operators
        Time& operator=(const Time& t) = default;

        // Comparison Operators
        // TODO: implement comparison operators based on mins. since epoch

    private:
        unit _since_epoch; // minutes since epoch
        unit _year;
        unit _month;
        unit _day;
        unit _hour;
        unit _minute;
    };

    const inline Time EPOCH = Time(0);

    /// <summary>
    /// Checks if a given year is a leap year.
    /// </summary>
    /// <param name="y">The year.</param>
    /// <returns>true if y is a leap year, false otherwise.</returns>
    constexpr inline bool is_leap_year(unit y) {
        return (y & 3) == 0 && ((y % 25) != 0 || (y & 15) == 0);
    }

    /// <summary>
    /// Converts a time unit value to the corresponding year.
    /// </summary>
    /// <param name="t">The number of minutes since the epoch (00:00:00 on 01/01/0001)</param>
    /// <returns>The year number.</returns>
    constexpr inline unit to_year(unit t) {
        unit result = EPOCH_YEAR;
        unit since_epoch = 0;
        while (since_epoch <= t) {
            if (is_leap_year(result++)) {
                since_epoch += MINUTES_PER_LEAP_YEAR;
            } else since_epoch += MINUTES_PER_YEAR;
            result++;
        }
        return result;
    }

}

#endif
