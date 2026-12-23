// SPDX-License-Identifier: Apache-2.0
// Native register model. Select a single GCC device for the host check.
// REQUIRES: gcc, cortex-a9, !fpu
// RUN: cc -std=c11 -I%S/../../Include/a-profile -fshort-enums %s -o %t.short && %t.short
// RUN: cc -std=c11 -I%S/../../Include/a-profile -fno-short-enums %s -o %t.long && %t.long

#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef enum { SGI0_IRQn = 0, Last_IRQn = 127 } IRQn_Type;
#define __STATIC_INLINE static inline
#define __IOM volatile
#define __IM  volatile
#define __OM  volatile
#define RESERVED(n, type) type reserved##n;

static void *dist_base(void);
#define GIC_DISTRIBUTOR_BASE dist_base()
#define GIC_INTERFACE_BASE   0U
#include "gicv2.h"

static GICDistributor_Type dist;
static uint32_t disabled[32];

// Accumulate write-one-to-clear commands before the next register access.
static void *dist_base(void) {
  for (unsigned int i = 0; i < 32U; ++i) {
    disabled[i] |= dist.ICENABLER[i];
    dist.ICENABLER[i] = 0U;
  }
  return &dist;
}

static unsigned int check_init(uint32_t lines) {
  const uint32_t limit = lines == 31U ? 1020U : 32U * (lines + 1U);
  unsigned int failures = 0;

  memset(&dist, 0, sizeof(dist));
  memset(disabled, 0, sizeof(disabled));
  dist.TYPER = lines;
  dist.CTLR = 2U;
  for (unsigned int i = 0; i < 64U; ++i) {
    dist.ICFGR[i] = UINT32_MAX;
  }
  GIC_DistInit();
  (void)dist_base();

  failures += dist.CTLR != 3U;
  for (uint32_t id = 0; id < 1024U; ++id) {
    const uint32_t spi = (id >= 32U && id < limit);
    failures += ((disabled[id / 32U] >> (id % 32U)) & 1U) != spi;
    failures += ((dist.ICFGR[id / 16U] >> (2U * (id % 16U))) & 3U) != (spi ? 0U : 3U);
    if (id < 1020U) {
      const uint32_t shift = 8U * (id % 4U);
      failures += ((dist.ITARGETSR[id / 4U] >> shift) & 0xFFU) != spi;
      // SGI 0 is used to probe the number of implemented priority bits.
      if (id != 0U) {
        failures += ((dist.IPRIORITYR[id / 4U] >> shift) & 0xFFU) != (spi ? 0x7FU : 0U);
      }
    }
  }
  return failures;
}

int main(void) {
  unsigned int failures = 0;
  for (uint32_t lines = 0; lines <= 31U; ++lines) {
    failures += check_init(lines);
  }
  printf("IRQn_Type size %zu, %u distributor checks failed\n", sizeof(IRQn_Type), failures);
  return failures != 0U;
}
