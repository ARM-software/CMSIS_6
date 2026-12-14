// REQUIRES: thumbv8m.base
// RUN: %cc% %ccflags% %ccout% %t.o %s

#include <stdint.h>
typedef int32_t IRQn_Type;
#define SysTick_IRQn ((IRQn_Type)-1)
#include CORE_HEADER

_Static_assert(DIB_DDEVARCH_PRESENT_Msk == (1UL << 20U), "DDEVARCH PRESENT must be bit 20");
_Static_assert((DIB_DDEVARCH_PRESENT_Msk & DIB_DDEVARCH_ARCHITECT_Msk) == 0U,
               "PRESENT must not overlap ARCHITECT");
