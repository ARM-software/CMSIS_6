// SPDX-License-Identifier: Apache-2.0
// Native register model. Select a single GCC device for the host check.
// REQUIRES: gcc, cortex-a9, !fpu
// RUN: cc -std=c11 -I%S/../../Include/a-profile -I%S/../../Source %s -o %t && %t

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

int main(void) {
  unsigned int failures = 0;

  // SGIs use the source-CPU pending registers and must be accepted by the
  // split IRQ API even though their IDs are below 16.
  for (uint32_t id = 0; id < 16U; ++id) {
    const uint32_t reg = id / 4U;
    const uint32_t shift = (id % 4U) * 8U;

    for (uint32_t sources = 1U; sources <= 0xFFU; ++sources) {
      GICDistributor->SPENDSGIR[reg] = sources << shift;
      failures += (IRQ_GetPending((IRQn_ID_t)id) != 1U);
    }
    GICDistributor->SPENDSGIR[reg] = 0U;
    failures += (IRQ_GetPending((IRQn_ID_t)id) != 0U);

    for (unsigned int i = 0; i < 4U; ++i) {
      GICDistributor->CPENDSGIR[i] = 0U;
    }
    failures += (IRQ_ClearPending((IRQn_ID_t)id) != 0);
    for (unsigned int i = 0; i < 4U; ++i) {
      const uint32_t expected = (i == reg) ? (0xFFU << shift) : 0U;
      failures += (GICDistributor->CPENDSGIR[i] != expected);
    }
  }

  // PPIs and SPIs still use ISPENDR/ICPENDR.
  GICDistributor->ISPENDR[0] = 1U << 29U;
  GICDistributor->ISPENDR[2] = 1U << 29U;
  failures += (IRQ_GetPending(29) != 1U);
  failures += (IRQ_GetPending(93) != 1U);
  failures += (IRQ_ClearPending(29) != 0);
  failures += (IRQ_ClearPending(93) != 0);
  failures += (GICDistributor->ICPENDR[0] != (1U << 29U));
  failures += (GICDistributor->ICPENDR[2] != (1U << 29U));

  // Invalid IDs remain rejected.
  failures += (IRQ_GetPending(-1) != 0U);
  failures += (IRQ_GetPending((IRQn_ID_t)IRQ_GIC_LINE_COUNT) != 0U);
  failures += (IRQ_ClearPending(-1) != -1);
  failures += (IRQ_ClearPending((IRQn_ID_t)IRQ_GIC_LINE_COUNT) != -1);

  printf("%u IRQ pending checks failed\n", failures);
  return failures != 0U;
}
