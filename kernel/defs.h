
/**
 * @file defs.h
 * @brief Defines fundamental types and macros used throughout the kernel.
 *
 * @details Provides basic definitions that are not supplied by the
 *          standard library in the kernel's freestanding environment.
 *
 *          Defines a boolean type with true and false values, along
 *          with null pointer constants for representing invalid or
 *          uninitialized pointer values.
 *
 * @author ridham
 * @date 2026-10-29
 *
 * @note Intended for use throughout the kernel.
 *
 * @warning Avoid including this header alongside other definitions
 *          of bool, true, false, or nullptr that could cause conflicts.
 *
 * @bug No known bugs.
 */

#pragma once

#include <stdint.h>

/**
 * @brief Represents a boolean value.
 *
 * Provides two possible values:
 * - false: Represents a false or disabled state.
 * - true: Represents a true or enabled state.
 *
 * Uses int as its underlying type.
 */
typedef enum bool : uint8_t
{
    false = 0,
    true = 1
} bool;

/**
 * @brief Represents a null pointer.
 *
 * Can be used to explicitly initialize or assign a pointer
 * to an invalid or empty state.
 */
#define nullptr ((void *)0)

/**
 * @brief Alternative null pointer macro.
 *
 * Equivalent to nullptr. Provided as an additional naming
 * convention for representing null pointers.
 */
#define null ((void *)0)
