// REQUIRES: armv8a
// RUN: %cc% %ccflags% %ccout% %t.o %s

#include <stdint.h>
#if (defined(__ARM_NEON) || defined(__ARM_FEATURE_DSP)) && !defined(__DSP_PRESENT)
#define __DSP_PRESENT 1U
#endif
#include CORE_HEADER

// Extract MT from a masked MPIDR, independent of the low affinity bit.
_Static_assert(MPIDR_SUPPORT_MT(0x81000000ULL & 0x01FFFFFFULL) == 1U, "MT set");
_Static_assert(MPIDR_SUPPORT_MT(0x80000001ULL & 0x01FFFFFFULL) == 0U, "MT clear");
