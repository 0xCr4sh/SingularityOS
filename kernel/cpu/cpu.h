
/**
 * @file cpu.h
 * @brief CPU feature detection and early processor initialization for SingularityOS.
 *
 * Provides functions to query supported CPU features, cache the detected
 * features, and configure the processor's x87 FPU and SSE state.
 *
 * Feature detection reports hardware capabilities. It does not enable those
 * capabilities or guarantee that the operating system has configured the
 * processor to use them.
 */

#pragma once

#include <kernel/defs.h>

/**
 * @struct cpu_features
 * @brief Stores the CPU features detected by SingularityOS.
 *
 * Each field indicates whether the processor reports support for the
 * corresponding instruction-set extension.
 *
 * These values describe hardware capabilities, not whether the kernel has
 * enabled or initialized the corresponding processor state.
 */
struct cpu_features {
    bool sse;    /**< Streaming SIMD Extensions. */
    bool sse2;   /**< Streaming SIMD Extensions 2. */
    bool sse3;   /**< Streaming SIMD Extensions 3. */
    bool ssse3;  /**< Supplemental Streaming SIMD Extensions 3. */
    bool sse41;  /**< Streaming SIMD Extensions 4.1. */
    bool sse42;  /**< Streaming SIMD Extensions 4.2. */
    bool sse4a;  /**< AMD-specific SSE4a extension. */
};

/**
 * @brief Returns the cached CPU feature information.
 *
 * @return Pointer to the kernel's CPU feature structure.
 *
 * @note The returned pointer refers to internal storage owned by the CPU
 *       subsystem. Call cpu_detect_features() before relying on its values.
 *       The pointer must not be used to modify the cached feature information.
 */
const struct cpu_features* cpu_get_features_struct(void);

/**
 * @brief Detects and caches the supported CPU features.
 *
 * Queries CPUID and updates the internal cpu_features structure.
 * Sets the internal feature-detection status after detection completes.
 *
 * @note This function may be called again to refresh the cached information.
 * @note This function detects hardware support; it does not enable SSE.
 */
void cpu_detect_features(void);

/**
 * @brief Checks whether CPU feature detection has completed.
 *
 * @return true if CPU features have been detected and cached;
 *         otherwise false.
 *
 * @note This indicates that detection has completed, not that
 *       any particular CPU feature is supported or enabled.
 */
bool cpu_features_detected(void);

/**
 * @brief Checks whether the CPU supports SSE.
 * @return true if supported; otherwise false.
 */
bool cpu_has_sse(void);

/**
 * @brief Checks whether the CPU supports SSE2.
 * @return true if supported; otherwise false.
 */
bool cpu_has_sse2(void);

/**
 * @brief Checks whether the CPU supports SSE3.
 * @return true if supported; otherwise false.
 */
bool cpu_has_sse3(void);

/**
 * @brief Checks whether the CPU supports SSSE3.
 * @return true if supported; otherwise false.
 */
bool cpu_has_ssse3(void);

/**
 * @brief Checks whether the CPU supports SSE4.1.
 * @return true if supported; otherwise false.
 */
bool cpu_has_sse41(void);

/**
 * @brief Checks whether the CPU supports SSE4.2.
 * @return true if supported; otherwise false.
 */
bool cpu_has_sse42(void);

/**
 * @brief Checks whether the CPU supports AMD SSE4a.
 *
 * Checks extended CPUID leaf 0x80000001, ECX bit 6.
 *
 * @return true if supported; otherwise false.
 */
bool cpu_has_sse4a(void);

/**
 * @brief Configures CR0 and CR4 for SSE usage.
 *
 * Clears CR0.EM and CR0.TS, sets CR0.MP and CR0.NE, and enables
 * CR4.OSFXSR and CR4.OSXMMEXCPT.
 *
 * @pre The processor must support SSE.
 * @warning This function changes privileged processor registers and must
 *          execute at an appropriate privilege level.
 * @note This function does not initialize the x87 FPU or MXCSR.
 */
void cpu_enable_sse(void);

/**
 * @brief Initializes the CPU state required for basic floating-point/SSE use.
 *
 * Detects CPU features, verifies SSE and SSE2 support, configures the
 * relevant control-register bits, initializes the x87 FPU, and loads
 * the default MXCSR value.
 *
 * @note Intended for early kernel initialization, before task switching
 *       and per-thread floating-point/SSE state management are implemented.
 * @warning Halts the CPU if SSE or SSE2 support is unavailable.
 * @warning Call before executing code that depends on the configured
 *          floating-point/SSE state.
 */
void cpu_init(void);