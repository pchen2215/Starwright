#ifndef TIME_H
#define TIME_H

class Time {
public:
    inline Time(int minutes = 0):
        m_minutes(minutes) { }

    inline int minutes() const {
        return m_minutes;
    }

    inline bool operator==(const Time& other) const {
        return m_minutes == other.m_minutes;
    }
    inline Time operator+(const Time& other) const {
        return Time(m_minutes + other.m_minutes);
    }
    inline Time operator-(const Time& other) const {
        return Time(m_minutes - other.m_minutes);
    }
    inline Time& operator++() {
        m_minutes++;
        return *this;
    }
    inline Time& operator--() {
        m_minutes--;
        return *this;
    }
private:
    int m_minutes;
};

#endif
