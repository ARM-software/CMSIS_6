// REQUIRES: clang, armv8ar
// RUN: %cc% --target=aarch64-none-elf -O2 -I %S/../../Include -c %s -o %t.o && llvm-objdump -d %t.o | FileCheck --allow-unused-prefixes %s

#include "cmsis_compiler.h"

volatile uint32_t v32 = 0x4711u;

void get_fpscr() {
    // CHECK-LABEL: <get_fpscr>:
    // AArch64 has no FPSCR, so both FPCR and FPSR are read.
    // CHECK-DAG: mrs {{x[0-9]+}}, FPCR
    // CHECK-DAG: mrs {{x[0-9]+}}, FPSR
    volatile uint32_t result = __get_FPSCR();
    // CHECK: ret
}

void set_fpscr() {
    // CHECK-LABEL: <set_fpscr>:
    // CHECK-DAG: msr FPCR, {{x[0-9]+}}
    // CHECK-DAG: msr FPSR, {{x[0-9]+}}
    __set_FPSCR(v32);
    // CHECK: ret
}
