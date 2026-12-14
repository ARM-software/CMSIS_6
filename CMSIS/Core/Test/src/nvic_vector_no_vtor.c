// REQUIRES: clang, cortex-m23
// RUN: %cc% %ccflags% -fsanitize=pointer-overflow -fsanitize-trap=pointer-overflow -U__VTOR_PRESENT -D__VTOR_PRESENT=0U %ccout% %t.o %s
// RUN: llvm-objdump --mcpu=%mcpu% -d %t.o | FileCheck %s

// With VTOR absent, the vector table starts at address zero.
// Use runtime vector indices to prevent constant address folding.
// Enable pointer-overflow sanitization to detect null pointer
// arithmetic even when Clang preserves the memory accesses.
typedef enum {
    PendSV_IRQn = -2,
    SysTick_IRQn = -1,
} IRQn_Type;

#include CORE_HEADER

// CHECK-LABEL: <set_external_vector>:
// CHECK: str r0, [
void set_external_vector(uint32_t vector, uint32_t irq) {
    NVIC_SetVector((IRQn_Type)(irq & 1U), vector);
}

// CHECK-LABEL: <get_external_vector>:
// CHECK: ldr r0, [
uint32_t get_external_vector(uint32_t irq) {
    return NVIC_GetVector((IRQn_Type)(irq & 1U));
}

// Select either PendSV or SysTick, both of which have negative IRQ numbers.
// CHECK-LABEL: <set_exception_vector>:
// CHECK: str r0, [
void set_exception_vector(uint32_t vector, uint32_t exception) {
    NVIC_SetVector((IRQn_Type)(PendSV_IRQn + (int32_t)(exception & 1U)), vector);
}

// CHECK-LABEL: <get_exception_vector>:
// CHECK: ldr r0, [
uint32_t get_exception_vector(uint32_t exception) {
    return NVIC_GetVector((IRQn_Type)(PendSV_IRQn + (int32_t)(exception & 1U)));
}
