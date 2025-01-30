#ifndef TIME_H
#define TIME_H

class Time {
public:
	inline Time(int minutes = 0):
		minutes_(minutes) { }

	int minutes() const { return minutes_; }

	bool operator==(const Time& other) { return this->minutes_ == other.minutes_; }
	Time& operator+(const Time& other) { this->minutes_ += other.minutes_; return *this; }
	Time& operator-(const Time& other) { this->minutes_ -= other.minutes_; return *this; }
	Time& operator++() { minutes_++; return *this; }
	Time& operator--() { minutes_--; return *this; }
private:
	int minutes_;
};

#endif
