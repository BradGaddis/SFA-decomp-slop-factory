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

extern u32 lbl_80386B48;
u32 fn_80194548(int param_1)

{
    u16 s0;
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int unaff_r13;
  
  iVar1 = 0;
  piVar2 = *(int **)((u8 *)&lbl_80386B48);
  iVar3 = 0;
  for (; iVar1 < piVar2[1]; iVar1 = iVar1 + 1) {
    piVar4 = (int *)(*piVar2 + iVar3);
    if ((*piVar4 != -1) && (*(u32 *)(param_1 + 8) == (u32)piVar4[2])) {
      *piVar4 = -1;
    }
    iVar3 = iVar3 + 0x28;
  }
  return 0;
}
