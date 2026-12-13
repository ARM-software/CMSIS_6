// REQUIRES: clang, armv8ar
// RUN: %cc% --target=aarch64-none-elf -mgeneral-regs-only -O2 -I %S/../../Include -c %s -o %t.o && llvm-objdump -d %t.o | FileCheck --allow-unused-prefixes %s

#include "cmsis_compiler.h"

volatile uint32_t v32 = 0x4711u;

void get_fpscr() {
    // CHECK-LABEL: <get_fpscr>:
    // Without FP support __ARM_FP is undefined and the getter must return
    // zero instead of accessing the floating-point registers.
    // CHECK-NOT: FPCR
    volatile uint32_t result = __get_FPSCR();
    // CHECK-NOT: FPSR
}

void set_fpscr() {
    // CHECK-LABEL: <set_fpscr>:
    // CHECK-NOT: FPCR
    __set_FPSCR(v32);
    // CHECK-NOT: FPSR
}
