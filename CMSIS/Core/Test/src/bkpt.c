// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s; llvm-objdump --mcpu=%mcpu% -d %T/%basename_t.o | FileCheck --allow-unused-prefixes --check-prefixes %prefixes% %s

#include "cmsis_compiler.h"

#define BKPT_VALUE 0x2A

void bkpt() {
    // CHECK-LABEL: <bkpt>:
    // CHECK: bkpt {{#0x15|#21}}
    __BKPT(0x15);

    // CHECK: bkpt {{#0x2a|#42}}
    __BKPT(BKPT_VALUE);
    // CHECK: {{(bx lr)|(pop {.*pc})}}
}
