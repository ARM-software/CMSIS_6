// REQUIRES: armv7a
// RUN: %cc% %ccflags% -x c++ %ccout% %t.o %s

#include "a-profile/irq_ctrl.h"

// Redeclarations with C linkage must agree with the public header.
extern "C" int32_t IRQ_Initialize(void);
extern "C" int32_t IRQ_SetHandler(IRQn_ID_t irqn, IRQHandler_t handler);
extern "C" uint32_t IRQ_GetPriorityGroupBits(void);
