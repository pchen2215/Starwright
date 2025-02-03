#ifndef TIME_H
#define TIME_H

class Time {
public:
	inline Time(int minutes = 0):
		m_minutes(minutes) { }

	int minutes() const
		{ return m_minutes; }

	bool operator==(const Time& other) const
		{ return this->m_minutes == other.m_minutes; }
	Time operator+(const Time& other) const
		{ return Time(this->m_minutes + other.m_minutes); }
	Time operator-(const Time& other) const
		{ return Time(this->m_minutes - other.m_minutes); }
	Time& operator++()
		{ m_minutes++; return *this; }
	Time& operator--()
		{ m_minutes--; return *this; }
private:
	int m_minutes;
};

#endif
