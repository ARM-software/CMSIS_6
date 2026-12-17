// REQUIRES: armv8a
// RUN: %cc% %ccflags% %ccout% %t.o %s && llvm-objdump --mcpu=%mcpu% -d %t.o | FileCheck --check-prefixes=LAYOUT %s

#include <stdint.h>

// Supply the DSP capability when required by the compiler.
#if (defined(__ARM_NEON) || defined(__ARM_FEATURE_DSP)) && !defined(__DSP_PRESENT)
#define __DSP_PRESENT 1U
#endif
#include CORE_HEADER

// The AArch32 CPSR mode field is five bits wide. Bit 4 is RES1 and is part
// of every CPSR_M_* mode value, so the mask must include it.
_Static_assert(CPSR_M_Msk == (0x1FUL << CPSR_M_Pos), "CPSR_M_Msk must cover bits 0..4");
_Static_assert((CPSR_M_USR & CPSR_M_Msk) == CPSR_M_USR, "CPSR_M_USR must fit in CPSR_M_Msk");
_Static_assert((CPSR_M_HYP & CPSR_M_Msk) == CPSR_M_HYP, "CPSR_M_HYP must fit in CPSR_M_Msk");
_Static_assert((CPSR_M_SYS & CPSR_M_Msk) == CPSR_M_SYS, "CPSR_M_SYS must fit in CPSR_M_Msk");

// The register abstraction must stay a single 32-bit word.
_Static_assert(sizeof(CPSR_Type) == sizeof(uint32_t), "CPSR_Type must remain 32 bits");

// Check both views of each field, including the width of multi-bit fields.
#define CHECK_FIELD(field, position, width) do { \
    const uint32_t maximum = (1UL << (width)) - 1UL; \
    const uint32_t mask = maximum << (position); \
    CPSR_Type value = { .w = 0U }; \
    value.b.field = maximum; \
    if (value.w != mask) return 0U; \
    value.w = UINT32_MAX; \
    if (value.b.field != maximum) return 0U; \
} while (0)

// All checks use constant values and must fold to a successful result.
// In particular this verifies that writing CPSR_M_SYS to b.M preserves all
// five mode bits and that b.F remains at bit 6.
// LAYOUT-LABEL: <cpsr_armv8a_layout>:{{$}}
// LAYOUT-NEXT: {{[ \t]}}mov r0, #{{(1|0x1)[ \t]*$}}
// LAYOUT-NEXT: {{[ \t]}}bx lr{{[ \t]*$}}
uint32_t cpsr_armv8a_layout(void) {
    // Explicitly verify the full five-bit mode field and that the adjacent F
    // field remains at bit 6 without disturbing the mode bits.
    CPSR_Type cpsr = { .w = 0U };
    cpsr.b.M = CPSR_M_SYS;
    if (cpsr.w != CPSR_M_SYS) return 0U;
    cpsr.b.F = 1U;
    if (cpsr.w != (CPSR_M_SYS | (1UL << 6))) return 0U;
    cpsr.b.F = 0U;
    if (cpsr.w != CPSR_M_SYS || cpsr.b.F != 0U) return 0U;

    CHECK_FIELD(M, 0U, 5U);
    CHECK_FIELD(F, 6U, 1U);
    CHECK_FIELD(I, 7U, 1U);
    CHECK_FIELD(A, 8U, 1U);
    CHECK_FIELD(E, 9U, 1U);
    CHECK_FIELD(GE, 16U, 4U);
    CHECK_FIELD(Q, 27U, 1U);
    CHECK_FIELD(V, 28U, 1U);
    CHECK_FIELD(C, 29U, 1U);
    CHECK_FIELD(Z, 30U, 1U);
    CHECK_FIELD(N, 31U, 1U);
    CHECK_FIELD(DIT, 21U, 1U);
    CHECK_FIELD(PAN, 22U, 1U);
    CHECK_FIELD(SSBS, 23U, 1U);
    return 1U;
}
