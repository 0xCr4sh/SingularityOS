/**
 * @file memory.c
 * @brief Implements low-level memory manipulation routines for the kernel.
 *
 * @details Provides implementations of fundamental memory operations
 *          without relying on the standard C library.
 *
 *          Implements byte-wise memory initialization through memset(),
 *          non-overlapping memory copying through memcpy(), and
 *          overlap-safe memory movement through memmove().
 *
 *          Also provides memset_dword(), which initializes memory
 *          using repeated 32-bit values and processes multiple
 *          elements per iteration.
 *
 *          These routines operate directly on memory addresses and
 *          are used throughout the kernel for framebuffer operations,
 *          memory initialization, and data movement.
 *
 * @author ridham
 * @date 2026-10-30
 *
 * @note The implementation performs no dynamic memory allocation.
 *
 * @note These routines are intended for a freestanding kernel
 *       environment without standard library dependencies.
 *
 * @warning Callers are responsible for providing valid memory
 *          regions with sufficient capacity and appropriate alignment.
 *
 * @bug No known bugs.
 */

#include "memory.h"

void* memset(void *s, int c, size_t n)
{
    // Cast to unsigned char pointer to safely write raw byte values
    unsigned char* p = (unsigned char*) s;
    unsigned char v = (unsigned char) c;
    
    // Loop through and assign the byte value
    while (n--)
    {
        *p++ = v;
    }

    // Returning original starting point
    return s;
}

void *memcpy(void *dest, const void *src, size_t n) 
{
    // Cast the void pointers to char pointers to step byte-by-byte
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;

    // Loop through and copy each byte
    while (n--) {
        *d++ = *s++;
    }

    // Returning the original destination pointer
    return dest;
}

void* memset_dword(void* dest, uint32_t val, size_t count)
{
    uint32_t *p = (uint32_t *)dest;
    
    // Unroll the loop to write 8 pixels (32 bytes) at a time.
    // This maximizes memory bus saturation on custom/bare-metal environments.
    while (count >= 8)
    {
        p[0] = val;
        p[1] = val;
        p[2] = val;
        p[3] = val;
        p[4] = val;
        p[5] = val;
        p[6] = val;
        p[7] = val;
        p += 8;
        count -= 8;
    }

    // Clean up any remaining pixels (less than 8)
    while (count--)
    {
        *p++ = val;
    }

    return dest;
}


void* memmove(void *dest, const void *src, size_t n)
{
    /* Safe early exits for null pointers, identical regions, or zero size */
    if (!dest || !src || dest == src || n == 0)
    {
        return dest;
    }

    unsigned char* d = (unsigned char*)dest;
    unsigned char* s = (unsigned char*)src;

    /* Case 1: Overlap where dest is before src (or no overlap). Copy forward. */
    if ((uintptr_t)d < (uintptr_t)s) {
        while(n--) {
            *d++ = *s++;
        }
    }
    /* Case 2: Overlap where dest is after src. Copy backward. */
    else {
        d += n;
        s += n;

        while (n--) {
            *(--d) = *(--s);
        }
    }


    return dest;
}



int memcmp(const void* ptr1, const void* ptr2, size_t num)
{
    const uint8_t* p1 = (const uint8_t*)ptr1;
    const uint8_t* p2 = (const uint8_t*)ptr2;

    for (size_t i = 0; i < num; i++) {
        if (p1[i] < p2[i]) return -1;
        if (p1[i] > p2[i]) return  1;
    }

    return 0;
}
