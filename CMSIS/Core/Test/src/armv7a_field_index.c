// REQUIRES: armv7a
// RUN: %cc% %ccflags% %ccout% %t.o %s

#include <stdint.h>
#include CORE_HEADER

// The complete field index must be evaluated before scaling it by two.
_Static_assert(CPACR_CP_Pos_(9U + 1U) == 20U, "CP10 position");
_Static_assert(CPACR_CP_Msk_(9U + 1U) == (3UL << 20U), "CP10 mask");
_Static_assert(DACR_D_Pos_(4U + 1U) == 10U, "D5 position");
_Static_assert(DACR_D_Msk_(4U + 1U) == (3UL << 10U), "D5 mask");
