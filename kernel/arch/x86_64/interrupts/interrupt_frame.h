
/**
 * @file interrupt_frame.h
 * @brief Defines the CPU register state saved during interrupt handling.
 *
 * @details Provides the interrupt_frame structure, which represents
 *          the register context saved on the kernel stack when an
 *          interrupt or exception occurs.
 *
 *          The structure combines general-purpose registers saved
 *          by the interrupt assembly stubs, the interrupt vector and
 *          error code, and the CPU-provided interrupt return frame.
 *
 *          This allows C interrupt handlers to inspect the interrupted
 *          execution context and, if necessary, modify the saved state.
 *
 * @author ridham
 * @date 2026-11-2
 *
 * @note The field ordering must exactly match the push/pop sequence
 *       implemented in the architecture-specific interrupt stubs.
 *
 * @note The CPU-provided portion of the frame contains RIP, CS, and
 *       RFLAGS. RSP and SS are additionally pushed by the CPU when
 *       an interrupt causes a privilege-level transition.
 *
 * @bug No known bugs.
 */

#pragma once

#include <stdint.h>

/**
 * @brief Represents the register state saved by an interrupt stub.
 *
 * @details Contains the interrupted CPU context in stack order.
 *
 *          The general-purpose registers are saved by the assembly
 *          interrupt stubs. The interrupt vector and error code are
 *          also placed on the stack by the stubs before the
 *          CPU-provided interrupt return frame.
 *
 *          The final fields represent the CPU-saved execution state
 *          required when returning from an interrupt using IRETQ.
 *
 * @warning The structure layout must remain synchronized with the
 *          corresponding assembly implementation.
 */
struct interrupt_frame
{
    /** @name General-purpose registers
     *  Registers saved by the interrupt assembly stub.
     *  @{
     */
    uint64_t r15; /**< R15 general-purpose register. */
    uint64_t r14; /**< R14 general-purpose register. */
    uint64_t r13; /**< R13 general-purpose register. */
    uint64_t r12; /**< R12 general-purpose register. */
    uint64_t r11; /**< R11 general-purpose register. */
    uint64_t r10; /**< R10 general-purpose register. */
    uint64_t r9;  /**< R9 general-purpose register. */
    uint64_t r8;  /**< R8 general-purpose register. */

    uint64_t rsi; /**< Source Index register. */
    uint64_t rdi; /**< Destination Index register. */
    uint64_t rbp; /**< Base Pointer register. */
    uint64_t rdx; /**< Data register. */
    uint64_t rcx; /**< Counter register. */
    uint64_t rbx; /**< Base register. */
    uint64_t rax; /**< Accumulator register. */
    /** @} */

    /** @name Interrupt information
     *  Values pushed by the interrupt assembly stub.
     *  @{
     */
    uint64_t vector;     /**< Interrupt or exception vector number. */
    uint64_t error_code; /**< CPU error code, or dummy zero if none. */
    /** @} */

    /** @name CPU interrupt return frame
     *  Values pushed automatically by the CPU.
     *  @{
     */
    uint64_t rip;    /**< Instruction address to resume execution at. */
    uint64_t cs;     /**< Code segment selector at the time of interruption. */
    uint64_t rflags; /**< CPU flags register at the time of interruption. */
    /** @} */
};
