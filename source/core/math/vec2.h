#pragma once
#include <cmath>

namespace mat {

// ================================================================================================
// vec2 STRUCT DEFINITION

    template <typename T>
    struct vec2 {
        T x = 0;
        T y = 0;
    };

    using vec2f = vec2<f32>;
    using vec2d = vec2<f64>;

// ================================================================================================
// ASSIGNMENT OPERATORS

    // Vector addition assignment operator
    template <typename T>
    constexpr vec2<T>& operator+=(vec2<T>& a, const vec2<T>& b) {
        a.x += b.x;
        a.y += b.y;
        return a;
    }

    // Vector subtraction assignment operator
    template <typename T>
    constexpr vec2<T>& operator-=(vec2<T>& a, const vec2<T>& b) {
        a.x -= b.x;
        a.y -= b.y;
        return a;
    }

    // Scalar multiplication assignment operator
    template <typename T, typename U>
    constexpr vec2<T>& operator*=(vec2<T>& v, U k) {
        v.x *= k;
        v.y *= k;
        return v;
    }

    // Scalar division assignment operator
    template <typename T, typename U>
    constexpr vec2<T>& operator/=(vec2<T>& v, U k) {
        v.x /= k;
        v.y /= k;
        return v;
    }

// ================================================================================================
// ARITHMETIC OPERATORS

    // Vector addition operator
    template <typename T>
    constexpr vec2<T> operator+(vec2<T> a, const vec2<T>& b) {
        return a += b;
    }

    // Vector subtraction operator
    template <typename T>
    constexpr vec2<T> operator-(vec2<T> a, const vec2<T>& b) {
        return a -= b;
    }

    // Scalar multiplication operator
    template <typename T, typename U>
    constexpr vec2<T> operator*(vec2<T> v, U k) {
        return v *= k;
    }

    // Scalar multiplication operator
    template <typename T, typename U>
    constexpr vec2<T> operator*(U k, vec2<T> v) {
        return v *= k;
    }

    // Scalar division operator
    template <typename T, typename U>
    constexpr vec2<T> operator/(vec2<T> v, U k) {
        return v /= k;
    }
    
    // Negation operator
    template <typename T>
    constexpr vec2<T> operator-(const vec2<T>& v) {
        return { -v.x, -v.y };
    }

// ================================================================================================
// COMPARISON OPERATORS

    // Equality operator
    template <typename T>
    constexpr bool operator==(const vec2<T>& a, const vec2<T>& b) {
        return a.x == b.x && a.y == b.y;
    }

    // Inequality operator
    template <typename T>
    constexpr bool operator!=(const vec2<T>& a, const vec2<T>& b) {
        return !(a == b);
    }

// ================================================================================================
// VECTOR MATH FUNCTIONS

    /// <summary>
    /// Computes the magnitude of the vector.
    /// </summary>
    /// <param name="v">The vector.</param>
    /// <returns>The magnitude of the vector.</returns>
    template <typename T>
    T magnitude(const vec2<T>& v) {
        return std::sqrt(magnitude2(v));
    }

    /// <summary>
    /// Computes the magnitude squared of the vector.
    /// </summary>
    /// <param name="v">The vector.</param>
    /// <returns>The magnitude squared of the vector.</returns>
    template <typename T>
    constexpr T magnitude2(const vec2<T>& v) {
        return dot(v, v);
    }

    /// <summary>
    /// Computes a unit vector in the direction of the vector.
    /// </summary>
    /// <param name="v">The vector.</param>
    /// <returns>A unit vector in the direction of the vector.</returns>
    template <typename T>
    vec2<T> normalize(const vec2<T>& v) {
        return v / magnitude(v);
    }

    /// <summary>
    /// Computes the dot product of two vectors.
    /// </summary>
    /// <param name="a">The first vector.</param>
    /// <param name="b">The second vector.</param>
    /// <returns>The dot product.</returns>
    template <typename T>
    constexpr T dot(const vec2<T>& a, const vec2<T>& b) {
        return a.x * b.x + a.y * b.y;
    }

    /// <summary>
    /// Computes the cross product of two vectors.
    /// </summary>
    /// <param name="a">The first vector.</param>
    /// <param name="b">The second vector.</param>
    /// <returns>The cross product.</returns>
    template <typename T>
    constexpr T cross(const vec2<T>& a, const vec2<T>& b) {
        return a.x * b.y - a.y * b.x;
    }

    /// <summary>
    /// Computes the distance between two vectors.
    /// </summary>
    /// <param name="a">The first vector.</param>
    /// <param name="b">The second vector.</param>
    /// <returns>The distance.</returns>
    template <typename T>
    T distance(const vec2<T>& a, const vec2<T>& b) {
        return magnitude(a - b);
    }

    /// <summary>
    /// Computes the distance squared between two vectors.
    /// </summary>
    /// <param name="a">The first vector.</param>
    /// <param name="b">The second vector.</param>
    /// <returns>The distance squared.</returns>
    template <typename T>
    constexpr T distance2(const vec2<T>& a, const vec2<T>& b) {
        return magnitude2(a - b);
    }

// ================================================================================================
// UTILITY FUNCTIONS

    /// <summary>
    /// Casts a vec2 of one type to another.
    /// </summary>
    /// <param name="v">The vector.</param>
    /// <returns>The casted vector.</returns>
    template <typename T, typename U>
    constexpr vec2<T> vec2_cast(const vec2<U>& v) {
        return { (T)v.x, (T)v.y };
    }

}

// ================================================================================================
