// REQUIRES: clang, thumbv8m.main
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s

#include <stdint.h>
typedef int32_t IRQn_Type;
#define SysTick_IRQn ((IRQn_Type)-1)
#include CORE_HEADER

_Static_assert(MAIR_ATTR(0) == 0, "MAIR_ATTR(0)");
_Static_assert(MAIR_ATTR(7) == 7, "MAIR_ATTR(7)");
_Static_assert(MAIR_ATTR(8) == 0, "MAIR_ATTR must clamp values above 7");
_Static_assert(MAIR_ATTR(-1) == 0, "MAIR_ATTR must clamp negative values");
_Static_assert(MAIR_ATTR(1 | 2) == 3, "MAIR_ATTR must parenthesize its argument");
