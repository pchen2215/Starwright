#include "calendar.h"

namespace calendar {

    // Time::Time(): _since_epoch(0), _year(EPOCH_YEAR), _month(0), _day(0), _hour(0), _minute(0) { }
    Time::Time(unit t): _since_epoch(0), _year(EPOCH_YEAR), _month(0), _day(0), _hour(0), _minute(0) {
        step(t);
    }

    const Time& Time::step(unit t) {
        /* Update Minute */
        _minute += t;
        if (_minute >= 60) {
            unit overflow = _minute / 60;
            _minute %= 60;
            _hour += overflow;
        }

        /* Update Hour */
        if (_hour >= 24) {
            unit overflow = _hour / 24;
            _hour %= 24;
            _day += overflow;
        }

        /* Update Day, Month, Year */
        while (_day >= DAYS_PER_MONTH[_month]) {
            /* Update Day */
            _day -= DAYS_PER_MONTH[_month];

            /* Update Month */
            if (_month == 0) {
                _month = is_leap_year(_year) ? 2 : 1;
            } else if (_month == 1) {
                _month = 3;
            } else _month++;

            /* Update Year */
            if (_month == MONTHS_PER_YEAR + 1) {
                _month = 0;
                _year++;
            }
        }

        _since_epoch += t;
        return *this;
    }

    unit Time::minutes_since_epoch() const {
        return _since_epoch;
    }

    unit Time::year() const {
        return _year;
    }

    unit Time::month() const {
        if (_month < 2) {
            return _month + 1;
        } else return _month;
    }

    unit Time::day() const {
        return _day + 1;
    }

    unit Time::hour() const {
        return _hour;
    }

    unit Time::minute() const {
        return _minute;
    }

}
