#pragma once
#include <cstdint>
#include <stdfloat>
#include <float.h>

// ==============================================

using i8 = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;

using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

using f32 = float;
using f64 = double;

// ==============================================

inline constexpr i8 I8_MIN = INT8_MIN;
inline constexpr i16 I16_MIN = INT16_MIN;
inline constexpr i32 I32_MIN = INT32_MIN;
inline constexpr i64 I64_MIN = INT64_MIN;

inline constexpr i8 I8_MAX = INT8_MAX;
inline constexpr i16 I16_MAX = INT16_MAX;
inline constexpr i32 I32_MAX = INT32_MAX;
inline constexpr i64 I64_MAX = INT64_MAX;

inline constexpr u8 U8_MAX = UINT8_MAX;
inline constexpr u16 U16_MAX = UINT16_MAX;
inline constexpr u32 U32_MAX = UINT32_MAX;
inline constexpr u64 U64_MAX = UINT64_MAX;

inline constexpr f32 F32_MIN = FLT_MIN;
inline constexpr f32 F32_MAX = FLT_MAX;
inline constexpr f64 F64_MIN = DBL_MIN;
inline constexpr f64 F64_MAX = DBL_MAX;

// ==============================================
