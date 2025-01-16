#ifndef TIME_H
#define TIME_H

class Time {
public:
	inline Time(int minutes = 0):
		minutes_(minutes) { }

	int minutes() const { return minutes_; }

	bool operator==(const Time& other) { return this->minute_ == other.minute_; }
	Time& operator+(const Time& other) { this->minute_ += other.minute_; return *this; }
	Time& operator-(const Time& other) { this->minute_ -= other.minute_; return *this; }
	Time& operator++() { minute_++; return *this; }
	Time& operator--() { minute_--; return *this; }
private:
	int minutes_;
};

#endif