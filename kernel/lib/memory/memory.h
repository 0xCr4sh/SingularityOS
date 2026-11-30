
/**
 * @file memory.h
 * @brief Declares low-level memory manipulation routines for the kernel.
 *
 * @details Provides fundamental memory operations required by the
 *          kernel without relying on the standard C library.
 *
 *          Includes byte-wise memory initialization, non-overlapping
 *          memory copying, overlapping memory movement, and optimized
 *          32-bit memory initialization.
 *
 *          These routines are intended for use throughout the kernel,
 *          including framebuffer operations, data structure management,
 *          and low-level memory manipulation.
 *
 * @author ridham
 * @date 2026-10-30
 *
 * @note All operations work directly on caller-provided memory regions.
 *
 * @note No dynamic memory allocation is performed.
 *
 * @bug No known bugs.
 */

#pragma once

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Fills a memory region with a specified byte value.
 *
 * @details Writes the first @p n bytes of the memory region pointed
 *          to by @p s with the specified value.
 *
 *          The supplied integer value is converted to unsigned char
 *          before being written to each byte.
 *
 * @param s Pointer to the memory region to initialize.
 * @param c Byte value to write, converted to unsigned char.
 * @param n Number of bytes to initialize.
 *
 * @return Original pointer @p s.
 *
 * @note If @p n is zero, no memory is modified.
 */
void* memset(void *s, int c, size_t n);

/**
 * @brief Copies bytes from one memory region to another.
 *
 * @details Copies exactly @p n bytes from the source memory region
 *          pointed to by @p src into the destination region pointed
 *          to by @p dest.
 *
 *          Copies bytes in forward order without checking for
 *          overlapping memory regions.
 *
 * @param dest Destination memory region.
 * @param src  Source memory region.
 * @param n    Number of bytes to copy.
 *
 * @return Original destination pointer @p dest.
 *
 * @warning The source and destination regions must not overlap.
 *          Overlapping regions result in undefined behavior.
 *          Use memmove() when overlap is possible.
 *
 * @note If @p n is zero, no memory is modified.
 */
void* memcpy(void *dest, const void *src, size_t n);

/**
 * @brief Fills a memory region with a repeated 32-bit value.
 *
 * @details Writes @p count consecutive 32-bit values into the
 *          destination memory region.
 *
 *          Processes eight values per iteration when possible,
 *          followed by any remaining values.
 *
 *          Unlike memset(), this function operates on 32-bit
 *          elements rather than individual bytes.
 *
 * @param dest  Destination memory region.
 * @param val   32-bit value to write.
 * @param count Number of 32-bit elements to initialize.
 *
 * @return Original destination pointer @p dest.
 *
 * @note Total memory written is @p count multiplied by 4 bytes.
 *
 * @warning The destination must be suitably aligned for uint32_t
 *          accesses and large enough to hold all elements.
 */
void* memset_dword(void* dest, uint32_t val, size_t count);

/**
 * @brief Copies bytes between memory regions, supporting overlap.
 *
 * @details Copies @p n bytes from the source region pointed to by
 *          @p src into the destination region pointed to by @p dest.
 *
 *          Determines the appropriate copying direction to prevent
 *          source data from being overwritten during the operation.
 *
 *          Copies forward when the destination precedes the source,
 *          and backward when the destination follows the source.
 *
 * @param dest Destination memory region.
 * @param src  Source memory region.
 * @param n    Number of bytes to copy.
 *
 * @return Original destination pointer @p dest.
 *
 * @note Unlike memcpy(), this function supports overlapping
 *       source and destination memory regions.
 *
 * @note This implementation returns immediately when either pointer
 *       is NULL, when both pointers are identical, or when @p n is zero.
 */
void* memmove(void *dest, const void *src, size_t n);
