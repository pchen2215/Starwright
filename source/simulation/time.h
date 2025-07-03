#ifndef __SIMULATION_TIME_H
#define __SIMULATION_TIME_H

namespace simulation { namespace time {

    using unit = uint64;

    constexpr unit MINUTES_PER_HOUR = 60;
    constexpr unit MINUTES_PER_YEAR = 525600;
    constexpr unit MINUTES_PER_LEAP_YEAR = 527040;
    constexpr unit HOURS_PER_DAY = 24;

    constexpr std::array<uint8, 13> DAYS_PER_MONTH = {
        /* Jan */ 31, /* Feb (non-leap year) */ 28, /* Feb (leap year) */ 29,
        /* Mar */ 31, /* Apr */ 30, /* May */ 31, /* Jun */ 30, /* Jul */ 31,
        /* Aug */ 31, /* Sep */ 30, /* Oct */ 31, /* Nov */ 30, /* Dec */ 31
    };

    constexpr unit MONTHS_PER_YEAR = 12;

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
    constexpr bool is_leap_year(unit year) {
        return (year & 3) == 0 && ((year % 25) != 0 || (year & 15) == 0);
    }

    class Moment {
    public:
        constexpr Moment(): _sum(0), _year(1), _month(0), _day(0), _hour(0), _minute(0) { }
        constexpr Moment(const Moment& t) = default;
        constexpr Moment(unit t): Moment() { step(t); }

        /// <summary>
        /// Advances the time by specified number of minutes.
        /// </summary>
        /// <param name="t">The number of minutes to step.<param>
        /// <returns>The moment after stepping.</returns>
        constexpr const Moment& step(unit t) {
            unit overflow = 0;

            // Carry minutes into hours
            _minute += t;
            if (_minute >= 60) {
                overflow = _minute / 60;
                _minute %= 60;
                _hour += overflow;
            }

            // Carry hours into days
            if (_hour >= 24) {
                overflow = _hour / 24;
                _hour %= 24;
                _day += overflow;
            }

            // Carry days into months and years
            while (_day >= DAYS_PER_MONTH[_month]) {
                _day -= DAYS_PER_MONTH[_month];

                // Update month
                if (_month == 0) {
                    _month = is_leap_year(_year) ? 2 : 1;
                } else if (_month == 1) {
                    _month = 3;
                } else _month++;

                // Update year
                if (_month == MONTHS_PER_YEAR + 1) {
                    _month = 0;
                    _year++;
                }
            }

            // Return
            _sum += t;
            return *this;
        }

        /// <summary>
        /// Getter for minutes since the epoch (00:00:00 on 01/01/0001)
        /// </summary>
        /// <returns>The number of minutes since the epoch.</returns>
        constexpr unit minutes_since_epoch() const { return _sum; }

        /// <summary>
        /// Getter for year.
        /// </summary>
        /// <returns>The year.</returns>
        constexpr unit year() const { return _year; }

        /// <summary>
        /// Getter for month.
        /// </summary>
        /// <returns>The month.</returns>
        constexpr unit month() const { return _month < 2 ? _month + 1 : _month; }

        /// <summary>
        /// Getter for day.
        /// </summary>
        /// <returns>The day.</returns>
        constexpr unit day() const { return _day + 1; }

        /// <summary>
        /// Getter for hour.
        /// </summary>
        /// <returns>The hour.</returns>
        constexpr unit hour() const { return _hour; }

        /// <summary>
        /// Getter for minute.
        /// </summary>
        /// <returns>The minute.</returns>
        constexpr unit minute() const { return _minute; }

        // Assignment operator
        constexpr Moment& operator=(const Moment& t) = default;

        // Comparison operators
        constexpr bool operator==(const Moment& other) const { return _sum == other._sum; }
        constexpr bool operator!=(const Moment& other) const = default;
        constexpr bool operator<(const Moment& other) const { return _sum < other._sum; }
        constexpr bool operator<=(const Moment& other) const = default;
        constexpr bool operator>(const Moment& other) const { return _sum > other._sum; }
        constexpr bool operator>=(const Moment& other) const = default;

    private:
        unit _sum; // minutes since epoch
        unit _year;
        unit _month;
        unit _day;
        unit _hour;
        unit _minute;
    };

}}

#endif
