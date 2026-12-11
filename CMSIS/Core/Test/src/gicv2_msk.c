// REQUIRES: armv7a
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s

#include <stdint.h>
#include CORE_HEADER

// Each field mask must be built from its own position macro.
#define CHECK_MSK(field, mask) \
  _Static_assert(field##_Msk == ((mask) << field##_Pos), #field "_Msk must equal (" #mask " << " #field "_Pos)")

CHECK_MSK(GICDistributor_TYPER_ITLinesNumber, 0x1FUL);

// GICD_IROUTER is a 64-bit register. IRM occupies bit 31 only and Aff3 starts
// at bit 32, so neither field may spill into the other.
_Static_assert(GICDistributor_IROUTER_IRM_Msk == (1ULL << GICDistributor_IROUTER_IRM_Pos),
               "GICDistributor_IROUTER_IRM_Msk must be a single bit");
_Static_assert(GICDistributor_IROUTER_IRM(0xFFU) == (1ULL << GICDistributor_IROUTER_IRM_Pos),
               "GICDistributor_IROUTER_IRM must only set the IRM bit");
_Static_assert(GICDistributor_IROUTER_Aff3(1U) == (1ULL << GICDistributor_IROUTER_Aff3_Pos),
               "GICDistributor_IROUTER_Aff3 must occupy bits 32..39");

// The TYPER accessor must use its own mask, not one from another register.
_Static_assert(GICDistributor_TYPER_ITLinesNumber(0xFFFFFFFFU) == 0x1FU,
               "GICDistributor_TYPER_ITLinesNumber must use ITLinesNumber_Msk");
