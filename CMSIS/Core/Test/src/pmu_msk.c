// REQUIRES: thumbv8.1m.main
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s

#include <stdint.h>
typedef int32_t IRQn_Type;
#define SysTick_IRQn ((IRQn_Type)-1)
#include CORE_HEADER

// Each field mask must be built from its own position macro.
#define CHECK_MSK(field, mask) \
  _Static_assert(field##_Msk == ((mask) << field##_Pos), #field "_Msk must equal (" #mask " << " #field "_Pos)")

CHECK_MSK(PMU_CTRL_FRZ_ON_OV, 1UL);
CHECK_MSK(PMU_CTRL_TRACE_ON_OV, 1UL);
CHECK_MSK(PMU_TYPE_TRACE_ON_OV_SUPPORT, 1UL);
CHECK_MSK(PMU_CNTENCLR_CNT0_ENABLE, 1UL);
CHECK_MSK(PMU_INTENCLR_CNT0_ENABLE, 1UL);
CHECK_MSK(PMU_INTENSET_CYCCNT_ENABLE, 1UL);
CHECK_MSK(PMU_INTENCLR_CYCCNT_ENABLE, 1UL);

// PMU event IDs are independent; LD_MULTI_SPEC (0x261) and ST_MULTI_RETIRED (0x264) must not alias.
_Static_assert(ARM_PMU_MVE_LD_MULTI_SPEC == 0x0261U, "ARM_PMU_MVE_LD_MULTI_SPEC must be 0x0261");
_Static_assert(ARM_PMU_MVE_ST_MULTI_RETIRED == 0x0264U, "ARM_PMU_MVE_ST_MULTI_RETIRED must be 0x0264");
_Static_assert(ARM_PMU_MVE_LD_MULTI_SPEC != ARM_PMU_MVE_ST_MULTI_RETIRED, "Armv8.1-M PMU event IDs must be distinct");
