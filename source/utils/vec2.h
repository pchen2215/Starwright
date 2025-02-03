#ifndef VEC2_H
#define VEC2_H

struct Vec2 {
	long double x;
	long double y;

	inline Vec2(long double x = 0.0, long double y = 0.0):
		x(x), y(y) { }

	inline long double distance_to(const Vec2& other) const
		{ return sqrt(pow(other.x - this->x, 2) + pow(other.y - this->y, 2)); }

	inline std::string to_string() const
		{ return std::to_string(x) + ", " + std::to_string(y); }

	inline bool operator==(const Vec2& other) const
		{ return this->x == other.x && this->y == other.y; }
	inline bool operator!=(const Vec2& other) const 
		{ return this->x != other.x || this->y != other.y; }

	inline Vec2 operator+(const Vec2& other) const
		{ return Vec2(this->x + other.x, this->y + other.y); }
	inline Vec2& operator=(const Vec2& other)
		{ this->x = other.x; this->y = other.y; return *this; }
};

#endif