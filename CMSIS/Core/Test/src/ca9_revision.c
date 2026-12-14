// REQUIRES: cortex-a9
// RUN: %cc% %ccflags% -Werror=cpp %ccout% %t.o %s

// The CA9 device supplies __CA9_REV. No Cortex-A7 revision is required.
#include <stdint.h>
#undef __CORTEX_A
#define __CHECK_DEVICE_DEFINES
#define __CA_REV __CA9_REV
#include CORE_HEADER

#ifdef __CA7_REV
#error "The Cortex-A9 header must not define __CA7_REV"
#endif
