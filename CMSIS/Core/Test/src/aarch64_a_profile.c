// REQUIRES: clang, armv8ar
// RUN: %cc% --target=aarch64-none-elf -O2 -I %S/../../Include -c %s -o %t.o && llvm-objdump -d %t.o | FileCheck --check-prefix=OBJ %s
// RUN: %cc% --target=aarch64-none-elf -O2 -D__ARMCC_VERSION=6100100 -I %S/../../Include -c %s -o %t.o && llvm-objdump -d %t.o | FileCheck --check-prefix=OBJ %s
// RUN: %cc% --target=aarch64-none-elf -O2 -U__clang__ -I %S/../../Include -c %s -o %t.o && llvm-objdump -d %t.o | FileCheck --check-prefix=OBJ %s
// RUN: %cc% --target=aarch64-none-elf -E -I %S/../../Include %s | FileCheck --check-prefix=PP %s
// RUN: %cc% --target=aarch64-none-elf -E -D__ARMCC_VERSION=6100100 -I %S/../../Include %s | FileCheck --check-prefix=PP %s
// RUN: %cc% --target=aarch64-none-elf -E -U__clang__ -I %S/../../Include %s | FileCheck --check-prefix=PP %s

// The three compile/preprocess variants above select the Clang (default),
// Arm Compiler (__ARMCC_VERSION) and GCC (no __clang__) Core(A) headers.
extern int aarch64_a_profile_start;
#include <stdint.h>
#include "cmsis_compiler.h"
extern int aarch64_a_profile_end;

volatile uintptr_t address = 0x1234567890ABCDEFULL;

// The AArch64 stack pointer is 64 bits wide and must not be truncated.
_Static_assert(sizeof(__get_SP()) == sizeof(uintptr_t), "__get_SP() must return a pointer-width value");
_Static_assert(_Generic(&__set_SP, void (*)(uintptr_t): 1, default: 0), "__set_SP() must take a pointer-width value");

// CP15 accessors do not exist in AArch64 state.
#if defined(__get_CP) || defined(__set_CP) || defined(__get_CP64) || defined(__set_CP64)
#error "CP15 accessors must not be available in AArch64 builds"
#endif

uintptr_t get_sp(void) {
    // OBJ-LABEL: <get_sp>:
    // OBJ: mov x{{[0-9]+}}, sp
    // OBJ: ret
    return __get_SP();
}

void set_sp(void) {
    // OBJ-LABEL: <set_sp>:
    // OBJ: mov sp, x{{[0-9]+}}
    // OBJ: ret
    __set_SP(address);
}

uint32_t disable_irq_get_state(void) {
    // OBJ-LABEL: <disable_irq_get_state>:
    // OBJ: mrs x{{[0-9]+}}, DAIF
    // OBJ: msr {{DAIFSet|daifset}}, #{{(0x)?2}}
    // OBJ: ret
    return __disable_irq();
}

// AArch32-only register access functions must not be declared in AArch64 builds.
// PP: aarch64_a_profile_start
// PP-NOT: __get_CPSR
// PP-NOT: __set_CPSR
// PP-NOT: __get_mode
// PP-NOT: __set_mode
// PP-NOT: __get_SP_usr
// PP-NOT: __set_SP_usr
// PP-NOT: __get_FPEXC
// PP-NOT: __set_FPEXC
// PP-NOT: __STRBT
// PP-NOT: __STRHT
// PP-NOT: __STRT{{[^A-Za-z0-9_]}}
// PP: aarch64_a_profile_end
