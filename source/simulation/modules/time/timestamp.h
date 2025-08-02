#ifndef __TIMESTAMP_H
#define __TIMESTAMP_H

// Same-directory headers
#include "include.h"

class Timestamp {
public:
    constexpr Timestamp(): _units(0), _year(1), _month(0), _day(0), _hour(0), _minute(0) { }
    constexpr Timestamp(const Timestamp& t) = default;
    constexpr Timestamp(time_unit t): Timestamp() { step(t); }
    
    /// <summary>
    /// Advances the time by specified number of minutes.
    /// </summary>
    /// <param name="t">The number of minutes to step.<param>
    /// <returns>The moment after stepping.</returns>
    constexpr const Timestamp& step(time_unit t) {
        time_unit overflow = 0;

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
        _units += t;
        return *this;
    }
        
    /// <summary>
    /// Getter for minutes since the epoch (00:00:00 on 01/01/0001)
    /// </summary>
    /// <returns>The number of minutes since the epoch.</returns>
    constexpr time_unit units() const { return _units; }

    /// <summary>
    /// Getter for year.
    /// </summary>
    /// <returns>The year.</returns>
    constexpr time_unit year() const { return _year; }

    /// <summary>
    /// Getter for month.
    /// </summary>
    /// <returns>The month.</returns>
    constexpr time_unit month() const { return _month < 2 ? _month + 1 : _month; }

    /// <summary>
    /// Getter for day.
    /// </summary>
    /// <returns>The day.</returns>
    constexpr time_unit day() const { return _day + 1; }

    /// <summary>
    /// Getter for hour.
    /// </summary>
    /// <returns>The hour.</returns>
    constexpr time_unit hour() const { return _hour; }

    /// <summary>
    /// Getter for minute.
    /// </summary>
    /// <returns>The minute.</returns>
    constexpr time_unit minute() const { return _minute; }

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
    time_unit _units;
    time_unit _year;
    time_unit _month;
    time_unit _day;
    time_unit _hour;
    time_unit _minute;
};

#endif
