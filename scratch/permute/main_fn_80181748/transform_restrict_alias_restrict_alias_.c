#include "types.h"

typedef unsigned int size_t;
typedef int ssize_t;
typedef int ptrdiff_t;
typedef int intptr_t;
typedef unsigned int uintptr_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;
typedef int bool;
typedef void (*code_t)();
#define true 1
#define false 0

void fn_80181748(int * __restrict param_1, int param_2) {
    int *self = param_1;
  int *piVar1;
  int *piVar2;
  
  piVar2 = (int *)(param_2 + -0x20);
  **(u32 **)(param_2 + -0x1c) = *(u32 *)(param_2 + -0x20);
  *(u32 *)(*piVar2 + 4) = *(u32 *)(param_2 + -0x1c);
  for (piVar1 = (int *)*self; (piVar1 != self && (piVar1 <= piVar2)); piVar1 = (int *)*piVar1)
  {
  }
  *piVar2 = (int)piVar1;
  *(int *)(param_2 + -0x1c) = piVar1[1];
  *(int **)piVar1[1] = piVar2;
  piVar1[1] = (int)piVar2;
  piVar1 = (int *)*piVar2;
  if (piVar1 == (int *)((int)piVar2 + *(int *)(param_2 + -0x18))) {
    *(int *)piVar1[1] = *piVar1;
    *(int *)(*piVar1 + 4) = piVar1[1];
    *(int *)(param_2 + -0x18) = *(int *)(param_2 + -0x18) + piVar1[2];
  }
  piVar1 = *(int **)(param_2 + -0x1c);
  if (piVar2 != (int *)((int)piVar1 + piVar1[2])) {
    return;
  }
  *piVar1 = *piVar2;
  *(u32 *)(*piVar2 + 4) = *(u32 *)(param_2 + -0x1c);
  piVar1[2] = piVar1[2] + *(int *)(param_2 + -0x18);
  return;
}
