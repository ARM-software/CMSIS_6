// SPDX-License-Identifier: Apache-2.0
// Native register model. Select a single GCC device for the host check.
// REQUIRES: gcc, cortex-a9, !fpu
// RUN: cc -std=c11 -I%S/../../Include/a-profile %s -o %t && %t

#include <stdio.h>
#include <stdint.h>

typedef enum { SGI0_IRQn = 0, Last_IRQn = 127 } IRQn_Type;

#define __GIC_PRESENT 1U
#define __STATIC_INLINE static inline
#define __IOM volatile
#define __IM  volatile
#define __OM  volatile
#define RESERVED(n, type) type reserved##n;

static inline void *dist_base(void);
static inline void *cpu_base(void);
#define GIC_DISTRIBUTOR_BASE dist_base()
#define GIC_INTERFACE_BASE   cpu_base()

#include "gicv2.h"

static inline void *dist_base(void) {
  static GICDistributor_Type dist;
  return &dist;
}

static inline void *cpu_base(void) {
  static GICInterface_Type cpu;
  return &cpu;
}

static int check_sgi(uint32_t id, uint32_t sources) {
  const uint32_t reg = id / 4U;
  const uint32_t shift = (id % 4U) * 8U;
  const uint32_t others = ~(0xFFU << shift);

  // Populate the other three SGIs too. A clear must leave them pending.
  GICDistributor->SPENDSGIR[reg] = others | (sources << shift);
  for (unsigned int i = 0; i < 4U; ++i) {
    GICDistributor->CPENDSGIR[i] = 0U;
  }
  if (!GIC_GetPendingIRQ((IRQn_Type)id)) {
    return 0;
  }
  // Both SGI register views expose the same pending state when read.
  GICDistributor->CPENDSGIR[reg] = GICDistributor->SPENDSGIR[reg];
  GIC_ClearPendingIRQ((IRQn_Type)id);
  // Model the write-one-to-clear effect on the pending state.
  for (unsigned int i = 0; i < 4U; ++i) {
    if (i != reg && GICDistributor->CPENDSGIR[i] != 0U) {
      return 0;
    }
  }
  GICDistributor->SPENDSGIR[reg] &= ~GICDistributor->CPENDSGIR[reg];
  return !GIC_GetPendingIRQ((IRQn_Type)id) && GICDistributor->SPENDSGIR[reg] == others;
}

int main(void) {
  unsigned int failures = 0;
  for (uint32_t id = 0; id < 16U; ++id) {
    for (uint32_t sources = 1U; sources <= 0xFFU; ++sources) {
      failures += !check_sgi(id, sources);
    }
  }
  // Private and shared interrupts still use ICPENDR.
  GIC_ClearPendingIRQ((IRQn_Type)29);
  GIC_ClearPendingIRQ((IRQn_Type)93);
  failures += GICDistributor->ICPENDR[0] != (1U << 29);
  failures += GICDistributor->ICPENDR[2] != (1U << 29);
  printf("%u of 4082 pending clears failed\n", failures);
  return failures != 0U;
}
