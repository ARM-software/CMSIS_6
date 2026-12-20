// REQUIRES: armv8a, fpu
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s; llvm-objdump --mcpu=%mcpu% -d %T/%basename_t.o | FileCheck --allow-unused-prefixes --check-prefixes %prefixes% %s

#include <stdint.h>

// Supply the DSP capability when required by the compiler.
#if (defined(__ARM_NEON) || defined(__ARM_FEATURE_DSP)) && !defined(__DSP_PRESENT)
#define __DSP_PRESENT 1U
#endif
#include CORE_HEADER

// Armv8-A FPU access is controlled through CPACR/FPEXC in AArch32 state.
void enable_fpu(void) {
    // CHECK-LABEL: <enable_fpu>:
    // CHECK: mrc p15, #0x0, {{r[0-9]+}}, c1, c0, #0x2
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c1, c0, #0x2
    __FPU_Enable();
}
