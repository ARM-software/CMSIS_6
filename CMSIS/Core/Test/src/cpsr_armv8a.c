// REQUIRES: armv8a
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s

#include <stdint.h>
#include CORE_HEADER

// The AArch32 CPSR mode field is five bits wide. Bit 4 is RES1 and is part
// of every CPSR_M_* mode value, so the mask must include it.
_Static_assert(CPSR_M_Msk == (0x1FUL << CPSR_M_Pos), "CPSR_M_Msk must cover bits 0..4");
_Static_assert((CPSR_M_USR & CPSR_M_Msk) == CPSR_M_USR, "CPSR_M_USR must fit in CPSR_M_Msk");
_Static_assert((CPSR_M_HYP & CPSR_M_Msk) == CPSR_M_HYP, "CPSR_M_HYP must fit in CPSR_M_Msk");
_Static_assert((CPSR_M_SYS & CPSR_M_Msk) == CPSR_M_SYS, "CPSR_M_SYS must fit in CPSR_M_Msk");

// The register abstraction must stay a single 32-bit word.
_Static_assert(sizeof(CPSR_Type) == sizeof(uint32_t), "CPSR_Type must remain 32 bits");
