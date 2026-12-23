// SPDX-License-Identifier: Apache-2.0
// Native register model for both priority layouts, with and without STTNS.
// REQUIRES: gcc, cortex-m3
// RUN: cc -std=c11 -D__ARM_ARCH_6M__=1 -I%S/../../../RTOS2/Include -I%S/../../../RTOS2/Source %s -o %t.m0 && %t.m0
// RUN: cc -std=c11 -D__ARM_ARCH_7M__=1 -I%S/../../../RTOS2/Include -I%S/../../../RTOS2/Source %s -o %t.m3 && %t.m3
// RUN: cc -std=c11 -D__ARM_ARCH_8M_BASE__=1 -I%S/../../../RTOS2/Include -I%S/../../../RTOS2/Source %s -o %t.m23 && %t.m23
// RUN: cc -std=c11 -D__ARM_ARCH_8M_MAIN__=1 -I%S/../../../RTOS2/Include -I%S/../../../RTOS2/Source %s -o %t.m33 && %t.m33

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define CMSIS_device_header <stdint.h>
#define __WEAK
#define SysTick_IRQn (-1)
#define SysTick_CTRL_ENABLE_Msk    (1U << 0)
#define SysTick_CTRL_TICKINT_Msk   (1U << 1)
#define SysTick_CTRL_CLKSOURCE_Msk (1U << 2)
#define SCB_ICSR_PENDSTSET_Pos     26U
#define SCB_ICSR_PENDSTSET_Msk     (1U << SCB_ICSR_PENDSTSET_Pos)
#define SCB_ICSR_PENDSTCLR_Msk     (1U << 25)
#define SCB_ICSR_PENDSVSET_Msk     (1U << 28)
#define SCB_ICSR_NMIPENDSET_Msk    (1U << 31)
#if defined(__ARM_ARCH_8M_BASE__) || defined(__ARM_ARCH_8M_MAIN__)
#define SCB_ICSR_STTNS_Msk         (1U << 24)
#endif

static uint32_t SystemCoreClock = 48000000U;
static struct { volatile uint32_t CTRL, LOAD, VAL; } timer;
static struct {
  volatile uint32_t ICSR;
#if defined(__ARM_ARCH_6M__) || defined(__ARM_ARCH_8M_BASE__)
  volatile uint32_t SHPR[2];
#else
  volatile uint8_t SHPR[12];
#endif
} scb;
#define SysTick (&timer)
#define SCB     (&scb)

#include "os_systick.c"

static void check_handover(uint32_t target) {
  const uint32_t other = target | SCB_ICSR_PENDSVSET_Msk | SCB_ICSR_NMIPENDSET_Msk;
  const uint32_t pending = other | SCB_ICSR_PENDSTSET_Msk;
  const uint32_t config = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk;

  // A previous timebase has a tick pending while exceptions are masked.
  timer.CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_TICKINT_Msk;
  timer.LOAD = 999U;
  timer.VAL = 42U;
  scb.ICSR = pending;
  assert(OS_Tick_Setup(0U, NULL) == -1);
  assert(OS_Tick_Setup(1U, NULL) == -1);  // Reload exceeds 24 bits.
  assert(timer.CTRL == (SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_TICKINT_Msk));
  assert(timer.LOAD == 999U && timer.VAL == 42U && scb.ICSR == pending);

  assert(OS_Tick_Setup(1000U, NULL) == 0);
  assert(timer.CTRL == config && timer.LOAD == 47999U && timer.VAL == 0U);
  // Inspect each write before modeling its effect. Never replay other commands.
  assert(scb.ICSR == (target | SCB_ICSR_PENDSTCLR_Msk));
  scb.ICSR = other;
  OS_Tick_Enable();
  assert(timer.CTRL == (config | SysTick_CTRL_ENABLE_Msk));
  assert(scb.ICSR == other && OS_Tick_GetOverflow() == 0U);

  // Pausing without a pending tick must not create one.
  OS_Tick_Disable();
  assert(timer.CTRL == config && scb.ICSR == other);
  OS_Tick_Enable();
  assert(scb.ICSR == other);

  // A rejected setup must preserve a saved tick for exactly one resume.
  scb.ICSR = pending;
  OS_Tick_Disable();
  assert(scb.ICSR == (target | SCB_ICSR_PENDSTCLR_Msk));
  scb.ICSR = other;
  assert(OS_Tick_Setup(SystemCoreClock + 1U, NULL) == -1);
  assert(scb.ICSR == other);
  OS_Tick_Enable();
  assert(scb.ICSR == (target | SCB_ICSR_PENDSTSET_Msk));
  scb.ICSR = other;
  OS_Tick_Enable();
  assert(scb.ICSR == other);

  // Successful setup starts a new timebase and discards any saved tick.
  scb.ICSR = pending;
  OS_Tick_Disable();
  scb.ICSR = other;
  assert(OS_Tick_Setup(2000U, NULL) == 0);
  assert(timer.CTRL == config && timer.LOAD == 23999U);
  assert(scb.ICSR == (target | SCB_ICSR_PENDSTCLR_Msk));
  scb.ICSR = other;
  OS_Tick_Enable();
  assert(scb.ICSR == other);
}

int main(void) {
  check_handover(0U);
#if defined(SCB_ICSR_STTNS_Msk)
  check_handover(SCB_ICSR_STTNS_Msk);
#endif
  return 0;
}
