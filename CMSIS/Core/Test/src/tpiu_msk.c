// REQUIRES: thumbv7m
// RUN: %cc% %ccflags% %ccout% %T/%basename_t.o %s

#include <stdint.h>
typedef int32_t IRQn_Type;
#define SysTick_IRQn ((IRQn_Type)-1)
#include CORE_HEADER

// Each field mask must be built from its own position macro.
#define CHECK_MSK(field, mask) \
  _Static_assert(field##_Msk == ((mask) << field##_Pos), #field "_Msk must equal (" #mask " << " #field "_Pos)")

// DEVTYPE packs MajorType in bits 3:0 and SubType in bits 7:4.
CHECK_MSK(TPIU_DEVTYPE_SubType, 0xFUL);
_Static_assert(TPIU_DEVTYPE_SubType_Pos == 4U, "TPIU DEVTYPE SubType starts at bit 4");
_Static_assert((TPIU_DEVTYPE_SubType_Msk & TPIU_DEVTYPE_MajorType_Msk) == 0U,
               "TPIU DEVTYPE SubType and MajorType masks must not overlap");

// ITFTTD fields are not present in every Cortex-M device header.
#if defined(TPIU_ITFTTD0_ATB_IF1_data2_Pos) && defined(TPIU_ITFTTD1_ATB_IF2_data2_Pos)
CHECK_MSK(TPIU_ITFTTD0_ATB_IF1_data2, 0xFFUL);
CHECK_MSK(TPIU_ITFTTD1_ATB_IF2_data2, 0xFFUL);

CHECK_MSK(TPIU_ITFTTD0_ATB_IF1_ATVALID, 1UL);
CHECK_MSK(TPIU_ITFTTD0_ATB_IF2_ATVALID, 1UL);
CHECK_MSK(TPIU_ITFTTD1_ATB_IF1_ATVALID, 1UL);
CHECK_MSK(TPIU_ITFTTD1_ATB_IF2_ATVALID, 1UL);
#endif
