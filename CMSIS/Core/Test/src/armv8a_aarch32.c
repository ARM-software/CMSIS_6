// REQUIRES: armv8a
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s; llvm-objdump --mcpu=%mcpu% -d %T/%basename_t.o | FileCheck --allow-unused-prefixes --check-prefixes %prefixes% %s

#include <stdint.h>

// Supply the DSP capability when required by the compiler.
#if (defined(__ARM_NEON) || defined(__ARM_FEATURE_DSP)) && !defined(__DSP_PRESENT)
#define __DSP_PRESENT 1U
#endif
#include CORE_HEADER

// Armv8-A cores support AArch32 state. The Armv8-A system register helpers
// must use the AArch32 CP15 encodings in that state.

void enable_caches(void) {
    // CHECK-LABEL: <enable_caches>:
    // CHECK: mrc p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    L1C_EnableCaches();
}

void disable_caches(void) {
    // CHECK-LABEL: <disable_caches>:
    // CHECK: mrc p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    L1C_DisableCaches();
}

void invalidate_icache(void) {
    // CHECK-LABEL: <invalidate_icache>:
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c7, c5, #0x0
    L1C_InvalidateICacheAll();
}

void invalidate_dcache(void) {
    // CHECK-LABEL: <invalidate_dcache>:
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c7, c6, #0x2
    L1C_InvalidateDCacheAll();
}

void enable_mmu(void) {
    // CHECK-LABEL: <enable_mmu>:
    // CHECK: mrc p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    MMU_Enable();
}

void disable_mmu(void) {
    // CHECK-LABEL: <disable_mmu>:
    // CHECK: mrc p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c1, c0, #0x0
    MMU_Disable();
}

void invalidate_tlb(void) {
    // CHECK-LABEL: <invalidate_tlb>:
    // CHECK: mcr p15, #0x0, {{r[0-9]+}}, c8, c7, #0x0
    MMU_InvalidateTLB();
}

#if defined(__GIC_PRESENT) && (__GIC_PRESENT == 1U)
void gic_interface_ptr(void) {
    (void)GICInterface;
}
#endif
