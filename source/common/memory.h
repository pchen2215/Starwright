#ifndef __MEMORY_H
#define __MEMORY_H

#include <memory>
#include <new>

// ================================================================================================
// MEMORY ALLOCATION AND DEALLOCATION

/// <summary>
/// Allocates a contiguous block of uninitialized memory of sufficient byte length to
/// store the specified number of elements of type T. The allocated block will respect
/// any alignment requirements of type T as specified by alignas(). The allocated
/// block should only be freed by calling tyfree().
/// </summary>
/// <param name="size">The number of elements.</param>
/// <returns>A pointer to the block, or nullptr if the allocation failed.</returns>
template <typename T>
constexpr T* tyalloc(u64 size) noexcept {
    size *= sizeof(T);
    return (T*)::operator new(size, std::align_val_t(alignof(T)), std::nothrow);
}

/// <summary>
/// Frees a block of memory allocated by tyalloc(). The pointer must have a static
/// type exactly equal to the type that was returned upon allocation.
/// </summary>
/// <param name="block">A pointer to the allocated block.</param>
template <typename T>
constexpr void tyfree(T* const block) noexcept {
    ::operator delete(block, std::align_val_t(alignof(T)));
}

/// <summary>
/// Frees a block of memory of specific size allocated by tyalloc(). The pointer
/// must have a static type exactly equal to the type that was returned upon
/// allocation. The specified size must be exactly equal to the size that was
/// requested when the block was allocated.
/// </summary>
/// <param name="block">A pointer to the allocated block.</param>
/// <param name="size">The size of the allocated block.</param>
template <typename T>
constexpr void tyfree(T* const block, u64 size) noexcept {
    size *= sizeof(T);
    ::operator delete(block, size, std::align_val_t(alignof(T)));
}

// ================================================================================================
// UTILITY FUNCTIONS

/// <summary>
/// Performs a bit-for-bit copy of items on one block of memory to another block. This
/// function is identical to calling std::memcpy(dst, src, size * sizeof(T)).
/// </summary>
/// <param name="dst">The destination block.</param>
/// <param name="src">The source block.</param>
/// <param name="size">How many items to copy.</param>
template <typename T>
constexpr void tycopy(T* const dst, const T* const src, u64 size) noexcept {
    size *= sizeof(T);
    std::memcpy(dst, src, size);
}

#endif
