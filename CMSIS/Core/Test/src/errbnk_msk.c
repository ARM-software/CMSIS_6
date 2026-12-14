// REQUIRES: cortex-m52 || cortex-m55 || cortex-m85
// RUN: %cc% %ccflags% %ccout% %t.o %s

#include <stdint.h>
typedef int32_t IRQn_Type;
#define SysTick_IRQn ((IRQn_Type)-1)
#include CORE_HEADER

// Expanding each mask must produce the valid bit at bit 0.
_Static_assert(ERRBNK_IEBR0_VALID_Msk == 1UL, "IEBR0 VALID");
_Static_assert(ERRBNK_IEBR1_VALID_Msk == 1UL, "IEBR1 VALID");
_Static_assert(ERRBNK_DEBR0_VALID_Msk == 1UL, "DEBR0 VALID");
_Static_assert(ERRBNK_DEBR1_VALID_Msk == 1UL, "DEBR1 VALID");
_Static_assert(ERRBNK_TEBR0_VALID_Msk == 1UL, "TEBR0 VALID");
_Static_assert(ERRBNK_TEBR1_VALID_Msk == 1UL, "TEBR1 VALID");
