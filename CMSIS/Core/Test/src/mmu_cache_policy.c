// SPDX-License-Identifier: Apache-2.0
// Native checks of short-descriptor attributes, without executing CP15 operations.
// REQUIRES: gcc, cortex-a9, !fpu
// RUN: cc -std=c11 -Wall -Wextra -Werror -Wno-pointer-to-int-cast -I%S/../../Include %s -o %t && %t

#include <stdint.h>
#include <stdio.h>

// Supply only the processor intrinsics. The production MMU helpers are included
// unchanged from armv7a.h, including all descriptor construction functions.
#define __ARM_V7A_GENERIC
#define __STATIC_INLINE static inline
#define __STATIC_FORCEINLINE static inline
#define __ASM __asm
#define __GIC_PRESENT 0U
#define __TIM_PRESENT 0U
#define __L2C_PRESENT 0U
#define __ISB() ((void)0)
#define __DSB() ((void)0)
#define __DMB() ((void)0)
#define GET_REGISTER(name) static inline uint32_t __get_##name(void) { return 0U; }
#define SET_REGISTER(name) static inline void __set_##name(uint32_t value) { (void)value; }
GET_REGISTER(SCTLR)
GET_REGISTER(CLIDR)
GET_REGISTER(CCSIDR)
GET_REGISTER(CPACR)
GET_REGISTER(FPEXC)
GET_REGISTER(FPSCR)
SET_REGISTER(SCTLR)
SET_REGISTER(BPIALL)
SET_REGISTER(ICIMVAC)
SET_REGISTER(ICIALLU)
SET_REGISTER(DCCMVAC)
SET_REGISTER(DCIMVAC)
SET_REGISTER(DCCIMVAC)
SET_REGISTER(CSSELR)
SET_REGISTER(DCISW)
SET_REGISTER(DCCSW)
SET_REGISTER(DCCISW)
SET_REGISTER(TLBIALL)
SET_REGISTER(CPACR)
SET_REGISTER(FPEXC)
SET_REGISTER(FPSCR)
#include "a-profile/armv7a.h"

static unsigned int checks, failures;
#define CHECK(expr) do { ++checks; if (!(expr)) { ++failures; } } while (0)

static void check_normal(mmu_region_size_Type size, mmu_cacheability_Type outer,
                         mmu_cacheability_Type inner, uint32_t outer_code,
                         uint32_t inner_code) {
  const uint32_t tex_shift = size == PAGE_4k ? 6U : 12U;
  const uint32_t attr_mask = (7U << tex_shift) | (3U << 2U);
  // Physical address and permission bits outside TEX/C/B must survive an update.
  const uint32_t seed = size == SECTION ? 0xABC983F2U :
                        (size == PAGE_4k ? 0xABCD0E33U : 0xABCD8E31U);
  const uint32_t expected = (4U << tex_shift) | (outer_code << tex_shift) |
                            (inner_code << 2U);
  uint32_t desc = seed;
  if (size == SECTION) {
    MMU_MemorySection(&desc, NORMAL, outer, inner);
  } else {
    MMU_MemoryPage(&desc, NORMAL, outer, inner, size);
  }
  CHECK((desc & attr_mask) == expected);
  CHECK((desc & ~attr_mask) == (seed & ~attr_mask));

  mmu_region_attributes_Type reg = {0};
  reg.rg_t = size;
  reg.mem_t = NORMAL;
  reg.inner_norm_t = inner;
  reg.outer_norm_t = outer;
  reg.priv_t = RW;
  reg.user_t = RW;
  reg.xn_t = NON_EXECUTE;
  reg.sec_t = NON_SECURE;
  uint32_t l1, l2;
  if (size == SECTION) {
    MMU_GetSectionDescriptor(&l1, reg);
    CHECK((l1 & attr_mask) == expected);
    CHECK((l1 & 3U) == 2U);
  } else {
    MMU_GetPageDescriptor(&l1, &l2, reg);
    CHECK((l2 & attr_mask) == expected);
    CHECK((l1 & 3U) == 1U);
    CHECK((l2 & 2U) == (size == PAGE_4k ? 2U : 0U));
  }
}

int main(void) {
  // Armv7-A short-descriptor policy encodings when TEX[2] is set.
  const struct { mmu_cacheability_Type policy; uint32_t code; } policies[] = {
    {NON_CACHEABLE, 0U}, {WB_WA, 1U}, {WT, 2U}, {WB_NO_WA, 3U}
  };
  const mmu_region_size_Type sizes[] = {SECTION, PAGE_4k, PAGE_64k};
  for (unsigned int s = 0; s < 3U; ++s) {
    for (unsigned int o = 0; o < 4U; ++o) {
      for (unsigned int i = 0; i < 4U; ++i) {
        check_normal(sizes[s], policies[o].policy, policies[i].policy,
                     policies[o].code, policies[i].code);
      }
    }
  }
  printf("%u of %u MMU cache policy checks failed\n", failures, checks);
  return failures != 0U;
}
