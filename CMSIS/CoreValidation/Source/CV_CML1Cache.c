/*-----------------------------------------------------------------------------
 *      Name:         CV_CML1Cache.c 
 *      Purpose:      CMSIS CORE validation tests implementation
 *-----------------------------------------------------------------------------
 *      Copyright (c) 2020 - 2024 ARM Limited. All rights reserved.
 *----------------------------------------------------------------------------*/

#include "CV_Framework.h"
#include "cmsis_cv.h"

/*-----------------------------------------------------------------------------
 *      Test implementation
 *----------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
 *      Test cases
 *----------------------------------------------------------------------------*/

/*=======0=========1=========2=========3=========4=========5=========6=========7=========8=========9=========0=========1====*/
void TC_CML1Cache_EnDisableICache(void) {
#if defined (__ICACHE_PRESENT) && (__ICACHE_PRESENT == 1U)
  SCB_EnableICache();
  
  ASSERT_TRUE((SCB->CCR & SCB_CCR_IC_Msk) == SCB_CCR_IC_Msk);
  
  SCB_DisableICache();

  ASSERT_TRUE((SCB->CCR & SCB_CCR_IC_Msk) == 0U);
#endif
}

/*=======0=========1=========2=========3=========4=========5=========6=========7=========8=========9=========0=========1====*/
void TC_CML1Cache_EnDisableDCache(void) {
#if defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
  SCB_EnableDCache();

  ASSERT_TRUE((SCB->CCR & SCB_CCR_DC_Msk) == SCB_CCR_DC_Msk);

  SCB_DisableDCache();

  ASSERT_TRUE((SCB->CCR & SCB_CCR_DC_Msk) == 0U);
#endif
}

/*=======0=========1=========2=========3=========4=========5=========6=========7=========8=========9=========0=========1====*/
#if defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
static uint32_t TC_CML1Cache_CleanDCacheByAddrWhileDisabled_Values[] = { 42U, 0U, 8U, 15U };
#endif

void TC_CML1Cache_CleanDCacheByAddrWhileDisabled(void) {
#if defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
  SCB_DisableDCache();
  SCB_CleanDCache_by_Addr(TC_CML1Cache_CleanDCacheByAddrWhileDisabled_Values, sizeof(TC_CML1Cache_CleanDCacheByAddrWhileDisabled_Values)/sizeof(TC_CML1Cache_CleanDCacheByAddrWhileDisabled_Values[0]));
  ASSERT_TRUE((SCB->CCR & SCB_CCR_DC_Msk) == 0U);
#endif
}

/*=======0=========1=========2=========3=========4=========5=========6=========7=========8=========9=========0=========1====*/
#if defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
#define DCACHE_TEST_WORDS_PER_LINE (__SCB_DCACHE_LINE_SIZE / sizeof(uint32_t))
/* Leave a guard line on either side of the largest range. */
static uint32_t DCacheTestLines[5][DCACHE_TEST_WORDS_PER_LINE] __ALIGNED(__SCB_DCACHE_LINE_SIZE);

static void PrepareDCacheTestLines(void) {
  for (uint32_t i = 0U; i < ARRAY_SIZE(DCacheTestLines); ++i) {
    volatile uint32_t *word = DCacheTestLines[i];
    *word = 0U;
  }
  __DSB();

  for (uint32_t i = 0U; i < ARRAY_SIZE(DCacheTestLines); ++i) {
    SCB->DCCIMVAC = (uint32_t)(uintptr_t)DCacheTestLines[i];
  }
  __DSB();

  /* Load each line before dirtying it so write allocation is not required. */
  for (uint32_t i = 0U; i < ARRAY_SIZE(DCacheTestLines); ++i) {
    volatile uint32_t *word = DCacheTestLines[i];
    (void)*word;
    *word = 1U;
  }
  __DSB();
}

static void InvalidateDCacheTestLines(void) {
  for (uint32_t i = 0U; i < ARRAY_SIZE(DCacheTestLines); ++i) {
    SCB->DCIMVAC = (uint32_t)(uintptr_t)DCacheTestLines[i];
  }
  __DSB();
}

static uint32_t ReadDCacheTestLines(void) {
  uint32_t lines = 0U;
  for (uint32_t i = 0U; i < ARRAY_SIZE(DCacheTestLines); ++i) {
    volatile const uint32_t *word = DCacheTestLines[i];
    lines |= *word << i;
  }
  return lines;
}
#endif

void TC_CML1Cache_DCacheByAddr(void) {
#if defined (__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
  /* Start at the last word of line 1, four bytes before line 2. */
  static const struct {
    int32_t size;
    uint32_t lines;
  } ranges[] = {
    { -1, 0x0U },
    {  0, 0x0U },
    {  1, 0x2U },
    {  4, 0x2U },
    {  5, 0x6U },
    { (int32_t)__SCB_DCACHE_LINE_SIZE,     0x6U },
    { (int32_t)__SCB_DCACHE_LINE_SIZE + 4, 0x6U },
    { (int32_t)__SCB_DCACHE_LINE_SIZE + 5, 0xEU }
  };
  const uint32_t all_lines = (1U << ARRAY_SIZE(DCacheTestLines)) - 1U;
  uint32_t enabled = SCB->CCR & SCB_CCR_DC_Msk;
  uint32_t *addr = &DCacheTestLines[1][DCACHE_TEST_WORDS_PER_LINE - 1U];

  if (enabled == 0U) {
    SCB_EnableDCache();
  }
  PrepareDCacheTestLines();
  InvalidateDCacheTestLines();

  /* Report the case as not executed when the buffer cannot hold dirty lines. */
  if (ReadDCacheTestLines() == 0U) {
    for (uint32_t i = 0U; i < ARRAY_SIZE(ranges); ++i) {
      PrepareDCacheTestLines();
      SCB_InvalidateDCache_by_Addr(addr, ranges[i].size);
      ASSERT_TRUE(ReadDCacheTestLines() == (all_lines ^ ranges[i].lines));

      /* Discard dirty lines to observe which writes reached RAM. */
      PrepareDCacheTestLines();
      SCB_CleanDCache_by_Addr(addr, ranges[i].size);
      InvalidateDCacheTestLines();
      ASSERT_TRUE(ReadDCacheTestLines() == ranges[i].lines);

      PrepareDCacheTestLines();
      SCB_CleanInvalidateDCache_by_Addr(addr, ranges[i].size);
      InvalidateDCacheTestLines();
      ASSERT_TRUE(ReadDCacheTestLines() == ranges[i].lines);
    }
  }

  if (enabled == 0U) {
    SCB_DisableDCache();
  }
#endif
}
