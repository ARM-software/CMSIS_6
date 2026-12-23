// SPDX-License-Identifier: Apache-2.0
// REQUIRES: gcc, cortex-m3
// RUN: cc -std=c11 -O2 -I%S/Inputs/vio -I%S/../../../Driver/VIO/Include %s -o %t.memory && %t.memory
// RUN: cc -std=c11 -O2 -I%S/Inputs/vio -I%S/../../../Driver/VIO/Include -DTEST_VIO_TEMPLATE %s -o %t.template && %t.template

#include <assert.h>
#ifdef TEST_VIO_TEMPLATE
#include "../../../Driver/VIO/Source/vio.c"
#else
#include "../../../Driver/VIO/Source/vio_memory.c"
#endif

// Check the pointed-to types, since reading a scalar drops its qualifiers.
_Static_assert(_Generic(&vioSignalIn,  volatile uint32_t *: 1, default: 0), "vioSignalIn must be volatile");
_Static_assert(_Generic(&vioSignalOut, volatile uint32_t *: 1, default: 0), "vioSignalOut must be volatile");
_Static_assert(_Generic(&vioValue[0],  volatile int32_t  *: 1, default: 0), "vioValue must be volatile");

int main(void) {
  vioSignalIn = UINT32_MAX;
  vioSetSignal(UINT32_MAX, UINT32_MAX);
  for (uint32_t i = 0U; i < VIO_VALUE_NUM; ++i) {
    vioSetValue(i, -1);
  }

  vioInit();
  assert(vioGetSignal(UINT32_MAX) == 0U);
  assert(vioSignalOut == 0U);
  for (uint32_t i = 0U; i < VIO_VALUE_NUM; ++i) {
    assert(vioGetValue(i) == 0);
    vioSetValue(i, -(int32_t)(i + 1U));
  }

  vioSetValue(VIO_VALUE_NUM, 123);
  vioSetValue(UINT32_MAX, 123);
  assert(vioGetValue(VIO_VALUE_NUM) == 0);
  assert(vioGetValue(UINT32_MAX) == 0);
  for (uint32_t i = 0U; i < VIO_VALUE_NUM; ++i) {
    assert(vioGetValue(i) == -(int32_t)(i + 1U));
  }

  vioSignalIn = 0x12345678U;
  assert(vioGetSignal(0xFF00U) == 0x5600U);
  vioSetSignal(UINT32_MAX, 0xA5A5A5A5U);
  vioSetSignal(0xFF00U, 0x1200U);
  assert(vioSignalOut == 0xA5A512A5U);
  return 0;
}
