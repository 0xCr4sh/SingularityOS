
/**
 * @file cpu.c
 * @brief CPU feature detection and early floating-point/SSE initialization.
 *
 * Uses the CPUID instruction to detect supported SSE extensions, caches
 * the detected features, and configures the processor for basic x87 FPU
 * and SSE operation.
 *
 * Feature detection and processor initialization are separate operations:
 * detecting a feature does not automatically enable or initialize it.
 */

#include <stdint.h>
#include "cpu.h"


/**
 * @brief Cached CPU feature information.
 *
 * Populated by cpu_detect_features() and accessed through
 * cpu_get_features_struct().
 */
static struct cpu_features features;

/**
 * @brief Indicates whether CPU feature detection has completed.
 *
 * Set to true after cpu_detect_features() populates the feature cache.
 */
static bool features_detected = false;


/**
 * @brief Executes CPUID with the specified leaf and subleaf.
 *
 * Supplies the requested CPUID leaf in EAX and subleaf in ECX.
 * Stores the resulting register values in the provided output pointers.
 *
 * @param leaf CPUID function number.
 * @param subleaf CPUID subfunction number.
 * @param eax Receives the resulting EAX value.
 * @param ebx Receives the resulting EBX value.
 * @param ecx Receives the resulting ECX value.
 * @param edx Receives the resulting EDX value.
 *
 * @note This is an internal helper and is not exposed through cpu.h.
 */
static void cpu_cpuid(
    uint32_t leaf,
    uint32_t subleaf,
    uint32_t *eax,
    uint32_t *ebx,
    uint32_t *ecx,
    uint32_t *edx
)
{
    uint32_t a = leaf;
    uint32_t b;
    uint32_t c = subleaf;
    uint32_t d;

    asm volatile(
        "cpuid"
        : "+a"(a), "=b"(b), "+c"(c), "=d"(d)
    );

    *eax = a;
    *ebx = b;
    *ecx = c;
    *edx = d;
}

/**
 * @brief Gets the maximum supported basic CPUID leaf.
 *
 * Executes CPUID with leaf 0, which reports the highest supported
 * basic CPUID leaf in EAX.
 *
 * @return Maximum supported basic CPUID leaf.
 */
static uint32_t cpu_max_basic_leaf(void)
{
    uint32_t eax, ebx, ecx, edx;

    cpu_cpuid(0, 0, &eax, &ebx, &ecx, &edx);

    return eax;
}

/**
 * @brief Gets the maximum supported extended CPUID leaf.
 *
 * Executes CPUID with leaf 0x80000000, which reports the highest
 * supported extended CPUID leaf in EAX.
 *
 * @return Maximum supported extended CPUID leaf.
 */
static uint32_t cpu_max_extended_leaf(void)
{
    uint32_t eax, ebx, ecx, edx;

    cpu_cpuid(0x80000000U, 0, &eax, &ebx, &ecx, &edx);

    return eax;
}

/**
 * @brief Reads the feature flags from basic CPUID leaf 1.
 *
 * Checks whether basic leaf 1 is supported before executing it.
 * On success, returns the feature flags reported in ECX and EDX.
 *
 * @param ecx Receives the ECX feature flags.
 * @param edx Receives the EDX feature flags.
 * @return true if leaf 1 is supported and the flags were retrieved;
 *         otherwise false.
 *
 * @note The output pointers must be valid.
 */
static bool cpu_get_basic_features(uint32_t *ecx, uint32_t *edx)
{
    uint32_t eax, ebx, c, d;

    if (cpu_max_basic_leaf() < 1)
        return 0;

    cpu_cpuid(1, 0, &eax, &ebx, &c, &d);

    *ecx = c;
    *edx = d;

    return 1;
}

/**
 * @brief Checks whether the CPU supports SSE.
 *
 * Checks CPUID leaf 1, EDX bit 25.
 *
 * @return true if SSE is supported; otherwise false.
 */
bool cpu_has_sse(void)
{
    uint32_t ecx, edx;

    return cpu_get_basic_features(&ecx, &edx)
        && (edx & (1U << 25)) != 0;
}

/**
 * @brief Checks whether the CPU supports SSE2.
 *
 * Checks CPUID leaf 1, EDX bit 26.
 *
 * @return true if SSE2 is supported; otherwise false.
 */
bool cpu_has_sse2(void)
{
    uint32_t ecx, edx;

    return cpu_get_basic_features(&ecx, &edx)
        && (edx & (1U << 26)) != 0;
}

/**
 * @brief Checks whether the CPU supports SSE3.
 *
 * Checks CPUID leaf 1, ECX bit 0.
 *
 * @return true if SSE3 is supported; otherwise false.
 */
bool cpu_has_sse3(void)
{
    uint32_t ecx, edx;

    return cpu_get_basic_features(&ecx, &edx)
        && (ecx & (1U << 0)) != 0;
}

/**
 * @brief Checks whether the CPU supports SSSE3.
 *
 * Checks CPUID leaf 1, ECX bit 9.
 *
 * @return true if SSSE3 is supported; otherwise false.
 */
bool cpu_has_ssse3(void)
{
    uint32_t ecx, edx;

    return cpu_get_basic_features(&ecx, &edx)
        && (ecx & (1U << 9)) != 0;
}

/**
 * @brief Checks whether the CPU supports SSE4.1.
 *
 * Checks CPUID leaf 1, ECX bit 19.
 *
 * @return true if SSE4.1 is supported; otherwise false.
 */
bool cpu_has_sse41(void)
{
    uint32_t ecx, edx;

    return cpu_get_basic_features(&ecx, &edx)
        && (ecx & (1U << 19)) != 0;
}

/**
 * @brief Checks whether the CPU supports SSE4.2.
 *
 * Checks CPUID leaf 1, ECX bit 20.
 *
 * @return true if SSE4.2 is supported; otherwise false.
 */
bool cpu_has_sse42(void)
{
    uint32_t ecx, edx;

    return cpu_get_basic_features(&ecx, &edx)
        && (ecx & (1U << 20)) != 0;
}

/**
 * @brief Checks whether the CPU supports AMD SSE4a.
 *
 * Checks extended CPUID leaf 0x80000001, ECX bit 6.
 *
 * @return true if SSE4a is supported; otherwise false.
 */
bool cpu_has_sse4a(void)
{
    uint32_t eax, ebx, ecx, edx;

    if (cpu_max_extended_leaf() < 0x80000001U)
        return 0;

    cpu_cpuid(0x80000001U, 0, &eax, &ebx, &ecx, &edx);

    return (ecx & (1U << 6)) != 0;
}

/**
 * @brief Configures processor control registers for SSE operation.
 *
 * Updates CR0 to clear EM and TS and set MP and NE. Updates CR4 to
 * enable OSFXSR and OSXMMEXCPT.
 *
 * @pre The processor must support SSE.
 * @warning Requires execution at a privilege level that permits
 *          modifying CR0 and CR4.
 * @note This function configures processor control state but does not
 *       initialize the x87 FPU or load MXCSR.
 */
void cpu_enable_sse(void)
{
    uint64_t cr0;
    uint64_t cr4;

    /* Read CR0. */
    asm volatile("mov %%cr0, %0" : "=r"(cr0));

    /* Configure floating-point/SSE support. */
    cr0 &= ~(1ULL << 2);  /* Clear EM. */
    cr0 &= ~(1ULL << 3);  /* Clear TS. */
    cr0 |=  (1ULL << 1);  /* Set MP. */
    cr0 |=  (1ULL << 5);  /* Set NE. */

    /* Write CR0 back. */
    asm volatile(
        "mov %0, %%cr0"
        :
        : "r"(cr0)
        : "memory"
    );

    /* Read CR4. */
    asm volatile("mov %%cr4, %0" : "=r"(cr4));

    cr4 |= (1ULL << 9);   /* OSFXSR. */
    cr4 |= (1ULL << 10);  /* OSXMMEXCPT. */

    /* Write CR4 back. */
    asm volatile(
        "mov %0, %%cr4"
        :
        : "r"(cr4)
        : "memory"
    );
}

/**
 * @brief Initializes the CPU's basic floating-point and SSE state.
 *
 * Detects CPU features and verifies that SSE and SSE2 are supported.
 * Configures CR0 and CR4, initializes the x87 FPU with FNINIT, and
 * loads the default MXCSR value of 0x1F80.
 *
 * The default MXCSR value masks SIMD floating-point exceptions and
 * selects round-to-nearest mode.
 *
 * @note Intended for early kernel initialization, before task switching
 *       and per-thread floating-point/SSE state management are implemented.
 * @warning Halts the current logical CPU if SSE or SSE2 is unavailable.
 * @warning Must execute before using floating-point/SSE instructions that
 *          depend on the state configured by this function.
 */
void cpu_init(void)
{
    cpu_detect_features();

    if (!features.sse || !features.sse2)
    {
        for (;;)
            __asm__ volatile("cli\n\thlt");
    }

    cpu_enable_sse();

    /* Initialize the x87 floating-point unit. */
    asm volatile("fninit");

    /* MXCSR default: all SIMD exceptions masked, round-to-nearest. */
    const uint32_t initial_mxcsr = 0x1F80;

    asm volatile(
        "ldmxcsr %0"
        :
        : "m"(initial_mxcsr)
        : "memory"
    );
}

/**
 * @brief Returns the cached CPU feature information.
 *
 * @return Pointer to the internal CPU feature structure.
 *
 * @note Call cpu_detect_features() before relying on the returned values.
 * @note The returned pointer is const-qualified so callers cannot modify
 *       the feature structure through this pointer.
 */
const struct cpu_features* cpu_get_features_struct(void)
{
    return &features;
}

/**
 * @brief Detects and caches the supported CPU features.
 *
 * Queries the individual feature-detection functions and stores their
 * results in the internal cpu_features structure. Marks detection as
 * complete after all feature fields have been populated.
 *
 * @note Detecting support does not enable the corresponding CPU features.
 * @note Calling this function again refreshes the cached values.
 */
void cpu_detect_features(void)
{
    features.sse   = cpu_has_sse();
    features.sse2  = cpu_has_sse2();
    features.sse3  = cpu_has_sse3();
    features.ssse3 = cpu_has_ssse3();
    features.sse41 = cpu_has_sse41();
    features.sse42 = cpu_has_sse42();
    features.sse4a = cpu_has_sse4a();

    features_detected = true;
}

/**
 * @brief Checks whether CPU feature detection has completed.
 *
 * @return true if CPU features have been detected and cached;
 *         otherwise false.
 *
 * @note This reports completion of feature detection, not whether a
 *       particular feature is supported or enabled.
 */
bool cpu_features_detected(void)
{
    return features_detected;
}