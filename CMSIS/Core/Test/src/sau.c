// REQUIRES: thumbv8m.base
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s

#include <stddef.h>
#include <stdint.h>
typedef int32_t IRQn_Type;
#define SysTick_IRQn ((IRQn_Type)-1)
#include CORE_HEADER

#if defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
// Secure test targets have SAU regions; do not gate these checks on __SAUREGION_PRESENT.
_Static_assert(offsetof(SAU_Type, RNR) == 0x008U, "SAU RNR offset must be 0x008");
_Static_assert(offsetof(SAU_Type, RBAR) == 0x00CU, "SAU RBAR offset must be 0x00C");
_Static_assert(offsetof(SAU_Type, RLAR) == 0x010U, "SAU RLAR offset must be 0x010");
#endif
