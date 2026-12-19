// REQUIRES: thumbv7m
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s

#include <stdint.h>
typedef int32_t IRQn_Type;
#define SysTick_IRQn ((IRQn_Type)-1)
#include CORE_HEADER

// ITM TPR has the four-bit PRIVMASK field in bits 3:0; the remaining bits
// are reserved. Not every device in this feature set implements the ITM.
#if defined(ITM_TPR_PRIVMASK_Pos)
_Static_assert(ITM_TPR_PRIVMASK_Pos == 0U, "ITM TPR PRIVMASK starts at bit 0");
_Static_assert(ITM_TPR_PRIVMASK_Msk == 0xFUL, "ITM TPR PRIVMASK is a four-bit field");
#endif
