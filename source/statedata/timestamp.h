#ifndef __STATEDATA_TIMESTAMP_H
#define __STATEDATA_TIMESTAMP_H

namespace sd {

    constexpr std::array<uint8, 13> DAYS_PER_MONTH = {
        /* Jan */ 31, /* Feb (non-leap year) */ 28, /* Feb (leap year) */ 29,
        /* Mar */ 31, /* Apr */ 30, /* May */ 31, /* Jun */ 30, /* Jul */ 31,
        /* Aug */ 31, /* Sep */ 30, /* Oct */ 31, /* Nov */ 30, /* Dec */ 31
    };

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
    constexpr bool is_leap_year(uint64 year) {
        return (year & 3) == 0 && ((year % 25) != 0 || (year & 15) == 0);
    }

    class Timestamp {
    public:
        using unit_t = uint64;
        constexpr Timestamp(): _units(0), _year(1), _month(0), _day(0), _hour(0), _minute(0) { }
        constexpr Timestamp(const Timestamp& t) = default;
        constexpr Timestamp(unit_t t): Timestamp() { step(t); }
    
        /// <summary>
        /// Advances the timestamp by the specified number of minutes.
        /// </summary>
        /// <param name="t">The number of minutes to step.<param>
        /// <returns>The moment after stepping.</returns>
        constexpr const Timestamp& step(unit_t t) {
            unit_t overflow = 0;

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
                if (_month == 13) {
                    _month = 0;
                    _year++;
                }
            }

            // Return
            _units += t;
            return *this;
        }
        
        /// <summary>
        /// Getter for minutes since the epoch (00:00:00 on 01/01/0001)
        /// </summary>
        /// <returns>The number of minutes since the epoch.</returns>
        constexpr unit_t units() const { return _units; }

        /// <summary>
        /// Getter for year.
        /// </summary>
        /// <returns>The year.</returns>
        constexpr unit_t year() const { return _year; }

        /// <summary>
        /// Getter for month.
        /// </summary>
        /// <returns>The month.</returns>
        constexpr unit_t month() const { return _month < 2 ? _month + 1 : _month; }

        /// <summary>
        /// Getter for day.
        /// </summary>
        /// <returns>The day.</returns>
        constexpr unit_t day() const { return _day + 1; }

        /// <summary>
        /// Getter for hour.
        /// </summary>
        /// <returns>The hour.</returns>
        constexpr unit_t hour() const { return _hour; }

        /// <summary>
        /// Getter for minute.
        /// </summary>
        /// <returns>The minute.</returns>
        constexpr unit_t minute() const { return _minute; }

        // Assignment operator
        constexpr Timestamp& operator=(const Timestamp& t) = default;

        // Comparison operators
        constexpr bool operator==(const Timestamp& other) const { return _units == other._units; }
        constexpr bool operator!=(const Timestamp& other) const = default;
        constexpr bool operator<(const Timestamp& other) const { return _units < other._units; }
        constexpr bool operator<=(const Timestamp& other) const = default;
        constexpr bool operator>(const Timestamp& other) const { return _units > other._units; }
        constexpr bool operator>=(const Timestamp& other) const = default;

    private:
        unit_t _units;
        unit_t _year;
        unit_t _month;
        unit_t _day;
        unit_t _hour;
        unit_t _minute;
    };

}

#endif
