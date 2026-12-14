// REQUIRES: armv7a
// RUN: %cc% %ccflags% %ccout% %t.o %s && llvm-objdump --mcpu=%mcpu% -d %t.o | FileCheck %s

#define IRQn_Type int
#include CORE_HEADER

_Static_assert(sizeof(DFSR_Type) == sizeof(uint32_t), "DFSR must remain 32 bits");

// Check both views of each field, including the width of multi-bit fields.
#define CHECK_FIELD(view, field, position, width) do { \
    const uint32_t maximum = (1UL << (width)) - 1UL; \
    const uint32_t mask = maximum << (position); \
    DFSR_Type value = { .w = 0U }; \
    value.view.field = maximum; \
    if (value.w != mask) return 0U; \
    value.w = UINT32_MAX; \
    if (value.view.field != maximum) return 0U; \
} while (0)

// All checks use constant values and must fold to a successful result.
// CHECK-LABEL: <dfsr_layout>:{{$}}
// CHECK-NEXT: {{[ \t]}}mov r0, #{{(1|0x1)[ \t]*$}}
// CHECK-NEXT: {{[ \t]}}bx lr{{[ \t]*$}}
uint32_t dfsr_layout(void) {
    // Short-descriptor format: FS[3:0] and Domain are combined, FS[4] is FS1.
    CHECK_FIELD(s, FS0, 0U, 4U);
    CHECK_FIELD(s, Domain, 4U, 4U);
    CHECK_FIELD(s, LPAE, 9U, 1U);
    CHECK_FIELD(s, FS1, 10U, 1U);
    CHECK_FIELD(s, WnR, 11U, 1U);
    CHECK_FIELD(s, ExT, 12U, 1U);
    CHECK_FIELD(s, CM, 13U, 1U);

    // Long-descriptor format: the status field is six bits wide, so LPAE must
    // start at bit 9 rather than bit 8.
    CHECK_FIELD(l, STATUS, 0U, 6U);
    CHECK_FIELD(l, LPAE, 9U, 1U);
    CHECK_FIELD(l, WnR, 11U, 1U);
    CHECK_FIELD(l, ExT, 12U, 1U);
    CHECK_FIELD(l, CM, 13U, 1U);
    return 1U;
}
