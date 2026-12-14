// REQUIRES: armv7r
// RUN: %cc% %ccflags% %ccout% %t.o %s

#include <stddef.h>
#include <stdint.h>

#ifndef IRQn_Type
#define IRQn_Type int
#endif

// The Vectored Interrupt Controller is optional on Armv7-R devices.
#define __VIC_PRESENT 1U
#include CORE_HEADER

// Reserved areas are declared with the array form RESERVED(n[count], type).
// Using the bit-field form RESERVED(n:width, type) here would produce a
// bit-field whose width is invalid as well as wrong register offsets.
_Static_assert(sizeof(VIC_Type) == 0x1000, "VIC register block must span 4 KiB");

_Static_assert(offsetof(VIC_Type, VICIRQSTATUS) == 0x000, "VICIRQSTATUS offset");
_Static_assert(offsetof(VIC_Type, VICPROTECTION) == 0x020, "VICPROTECTION offset");
_Static_assert(offsetof(VIC_Type, VICVECTADDR) == 0x030, "VICVECTADDR offset");
_Static_assert(offsetof(VIC_Type, VICDEFVECTADDR) == 0x034, "VICDEFVECTADDR offset");
_Static_assert(offsetof(VIC_Type, VICVECTADDRx) == 0x100, "VICVECTADDRx offset");
_Static_assert(offsetof(VIC_Type, VICVECTCNTLx) == 0x200, "VICVECTCNTLx offset");
_Static_assert(offsetof(VIC_Type, VICPERIPHID0) == 0xFE0, "VICPERIPHID0 offset");
_Static_assert(offsetof(VIC_Type, VICPCELLID) == 0xFF0, "VICPCELLID offset");
