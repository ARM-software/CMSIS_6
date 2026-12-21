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

static unsigned int failures;

static void check(int condition) {
  if (!condition) {
    failures++;
  }
}

int main(void) {
  const IRQn_ID_t irq = 5;
  uint32_t mode;

  // Enable Security Extensions in GICD_TYPER.
  GICDistributor->TYPER = (1U << 10U);

  // Non-secure mode maps to Group 1 and round-trips through IRQ_GetMode().
  mode = IRQ_MODE_TRIG_EDGE | IRQ_MODE_DOMAIN_NONSECURE | IRQ_MODE_CPU_0;
  check(IRQ_SetMode(irq, mode) == 0);
  check(GIC_GetGroup((IRQn_Type)irq) == 1U);
  check((IRQ_GetMode(irq) & IRQ_MODE_DOMAIN_Msk) == IRQ_MODE_DOMAIN_NONSECURE);

  // Secure mode maps to Group 0 and round-trips through IRQ_GetMode().
  mode = IRQ_MODE_TRIG_LEVEL | IRQ_MODE_DOMAIN_SECURE | IRQ_MODE_CPU_1;
  check(IRQ_SetMode(irq, mode) == 0);
  check(GIC_GetGroup((IRQn_Type)irq) == 0U);
  check((IRQ_GetMode(irq) & IRQ_MODE_DOMAIN_Msk) == IRQ_MODE_DOMAIN_SECURE);

  // Switching back to Non-secure clears the previous Group 0 setting.
  check(IRQ_SetMode(irq, IRQ_MODE_TRIG_EDGE | IRQ_MODE_DOMAIN_NONSECURE) == 0);
  check(GIC_GetGroup((IRQn_Type)irq) == 1U);
  check((IRQ_GetMode(irq) & IRQ_MODE_DOMAIN_Msk) == IRQ_MODE_DOMAIN_NONSECURE);

  // Without Security Extensions, Secure requests fail and group bits stay unchanged.
  GICDistributor->TYPER = 0U;
  GICDistributor->IGROUPR[0] = 0U;
  check(IRQ_SetMode(irq, IRQ_MODE_TRIG_EDGE | IRQ_MODE_DOMAIN_SECURE) == -1);
  check(GICDistributor->IGROUPR[0] == 0U);
  check(IRQ_SetMode(irq, IRQ_MODE_TRIG_EDGE | IRQ_MODE_DOMAIN_NONSECURE) == 0);
  check(GICDistributor->IGROUPR[0] == 0U);
  check((IRQ_GetMode(irq) & IRQ_MODE_DOMAIN_Msk) == IRQ_MODE_DOMAIN_NONSECURE);

  // Invalid modes and IDs remain rejected.
  check(IRQ_SetMode(irq, IRQ_MODE_DOMAIN_SECURE | IRQ_MODE_TYPE_FIQ) == -1);
  check(IRQ_GetMode((IRQn_ID_t)-1) == IRQ_MODE_ERROR);

  printf("IRQ mode checks: %u failures\n", failures);
  return failures != 0U;
}
