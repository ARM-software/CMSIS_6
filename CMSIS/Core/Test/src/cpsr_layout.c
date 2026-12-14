// REQUIRES: armv7a || armv7r || armv8r
// RUN: %cc% %ccflags% %ccout% %t.o %s && llvm-objdump --mcpu=%mcpu% -d %t.o | FileCheck --check-prefixes=MASK,LAYOUT %s

#define IRQn_Type int

// Supply the DSP capability when required by the compiler.
#if (defined(__ARM_NEON) || defined(__ARM_FEATURE_DSP)) && !defined(__DSP_PRESENT)
#define __DSP_PRESENT 1U
#endif
#include CORE_HEADER

_Static_assert(sizeof(CPSR_Type) == sizeof(uint32_t), "CPSR must remain 32 bits");
_Static_assert(_Alignof(CPSR_Type) == _Alignof(uint32_t), "CPSR alignment");

// CMSIS mode values include bit 4, which is RES1 in the Armv8 CPSR view.
// MASK-LABEL: <cpsr_mode_mask>:{{$}}
// MASK-NEXT: {{[ \t]}}mov r0, #{{(31|0x1f)[ \t]*$}}
// MASK-NEXT: {{[ \t]}}bx lr{{[ \t]*$}}
uint32_t cpsr_mode_mask(void) {
    return CPSR_M_Msk;
}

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
// LAYOUT-LABEL: <cpsr_layout>:{{$}}
// LAYOUT-NEXT: {{[ \t]}}mov r0, #{{(1|0x1)[ \t]*$}}
// LAYOUT-NEXT: {{[ \t]}}bx lr{{[ \t]*$}}
uint32_t cpsr_layout(void) {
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
#if defined(CPSR_DIT_Msk)
    CHECK_FIELD(DIT, 21U, 1U);
    CHECK_FIELD(PAN, 22U, 1U);
    CHECK_FIELD(SSBS, 23U, 1U);
#endif
#if defined(CPSR_T_Msk)
    CHECK_FIELD(T, 5U, 1U);
    CHECK_FIELD(IT1, 10U, 6U);
    CHECK_FIELD(J, 24U, 1U);
    CHECK_FIELD(IT0, 25U, 2U);
#endif
    return 1U;
}
