#include "types.h"
typedef unsigned int size_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef int bool;
extern u32 lbl_80386B48;
u32 fn_80194548(int param_1)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int m1;
  iVar1 = 0;
  piVar2 = *(int **)((u8 *)&lbl_80386B48);
  iVar3 = iVar1;
  m1 = -1;

  for (; iVar1 < piVar2[1]; iVar1 = iVar1 + 1) {
    piVar4 = (int *)(*piVar2 + iVar3);
    if ((*piVar4 != -1) && (*(u32 *)(param_1 + 8) == (u32)piVar4[2])) {
      *piVar4 = m1;
    }
    iVar3 = iVar3 + 0x28;
  }
  return 0;
}
