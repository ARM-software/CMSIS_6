// SPDX-License-Identifier: Apache-2.0
// Native register model. Select a single GCC device for the host check.
// REQUIRES: gcc, cortex-a9, !fpu
// RUN: cc -std=c11 -I%S/../../Include/a-profile -I%S/../../Source -fshort-enums %s -o %t.short && %t.short
// RUN: cc -std=c11 -I%S/../../Include/a-profile -I%S/../../Source -fno-short-enums %s -o %t.long && %t.long
// RUN: cc -std=c11 -I%S/../../Include/a-profile -I%S/../../Source -fno-short-enums -DIRQ_GIC_LINE_COUNT=1024 %s -o %t.max && %t.max

// Exercise the split acknowledge/EOI API independently of IRQ_Handler.
#include <stdio.h>
#include <stdint.h>

typedef enum { SGI0_IRQn = 0, Last_IRQn = 127 } IRQn_Type;

#define __GIC_PRESENT 1U
#define __STATIC_INLINE static inline
#define __WEAK
#define __DSB() ((void)0)
#define __IOM volatile
#define __IM  volatile
#define __OM  volatile
#define RESERVED(n, type) type reserved##n;

static inline void *dist_base(void);
static inline void *cpu_base(void);
#define GIC_DISTRIBUTOR_BASE dist_base()
#define GIC_INTERFACE_BASE   cpu_base()

#define CMSIS_device_header "gicv2.h"
#include "irq_ctrl_gic.c"

static inline void *dist_base(void) {
  static GICDistributor_Type dist;
  return &dist;
}

static inline void *cpu_base(void) {
  static GICInterface_Type cpu;
  return &cpu;
}

static void handler(void) {}

static int check_ack(uint32_t ack, int special) {
  GICInterface->IAR = ack;
  GICInterface->EOIR = UINT32_MAX;
  IRQn_ID_t active = IRQ_GetActiveIRQ();
  int32_t result = IRQ_EndOfInterrupt(active);

  if (special) {
    return (uint32_t)active == ack && result == -1 && GICInterface->EOIR == UINT32_MAX;
  }
  return (uint32_t)active == ack && IRQ_GetHandler(active) == handler &&
         result == 0 && GICInterface->EOIR == ack;
}

int main(void) {
  unsigned int failures = 0;
  for (uint32_t id = 0; id < 16U; ++id) {
    IRQ_SetHandler(id, handler);
    for (uint32_t cpu = 0; cpu < 8U; ++cpu) {
      failures += !check_ack((cpu << 10) | id, 0);
    }
  }

  // Ordinary private and shared interrupts still complete normally.
  IRQ_SetHandler(29, handler);
  IRQ_SetHandler(93, handler);
  failures += !check_ack(29U, 0);
  failures += !check_ack(93U, 0);
  for (uint32_t id = 1020U; id <= 1023U; ++id) {
    failures += !check_ack(id, 1);
  }
  printf("IRQn_Type size %zu, %u of 134 acknowledgements failed\n", sizeof(IRQn_Type), failures);
  return failures != 0U;
}
