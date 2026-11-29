#pragma once
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Fills a block of memory with a constant byte value.
 *
 * This function sets the first 'n' bytes of the memory area pointed to by 's' 
 * to the specified value 'c' (converted to an unsigned char).
 *
 * @param s     Pointer to the block of memory to fill.
 * @param c     The value to be set. It is passed as an int, but internally 
 *              converted and applied as a single unsigned char per byte.
 * @param n     The number of bytes to fill with the specified value.
 * @return      A pointer to the memory area 's'.
 */
void* memset(void *s, int c, size_t n);

/**
 * @brief Copies a block of memory from a source to a destination.
 *
 * This function copies 'n' bytes from the memory area pointed to by 'src' 
 * directly to the memory area pointed to by 'dest'. 
 * 
 * @warning The memory areas 'dest' and 'src' must not overlap. If they do, 
 *          the behavior is undefined. Use memmove() instead for overlapping regions.
 *
 * @param dest  Pointer to the destination array where the content is to be copied.
 * @param src   Pointer to the source of data to be copied.
 * @param n     The number of bytes to copy.
 * @return      A pointer to the destination memory area 'dest'.
 */
void* memcpy(void *dest, const void *src, size_t n);

/**
 * @brief Fills a block of memory with a constant 32-bit (double word) value.
 *
 * This function sets a block of memory to a specified 32-bit integer value.
 * Unlike standard memset() which works byte-by-byte, this function writes 
 * elements in 4-byte steps.
 *
 * @note Total bytes written will be equal to (count * 4).
 *
 * @param dest  Pointer to the destination memory block to fill.
 * @param val   The 32-bit unsigned integer value to be set.
 * @param count The number of 32-bit double words (dwords) to write.
 * @return      A pointer to the destination memory area 'dest'.
 */
void* memset_dword(void* dest, uint32_t val, size_t count);


/**
 * @brief Copies 'n' bytes from memory area 'src' to memory area 'dest'.
 * 
 * Unlike memcpy(), memmove() guarantees safe operation even if the source 
 * and destination memory regions overlap. It dynamically determines the 
 * safe copying direction (forward or backward) based on pointer placement.
 * 
 * @param dest Pointer to the destination memory block.
 * @param src  Pointer to the source memory block (read-only).
 * @param n    Number of bytes to copy.
 * 
 * @return void* Returns the original 'dest' pointer passed into the function.
 */
void* memmove(void *dest, const void *src, size_t n);