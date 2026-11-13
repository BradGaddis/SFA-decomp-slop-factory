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

extern u32 lbl_80386450;
u8 fn_80126758(int param_1)

{
    u16 s0;
  int unaff_r13;
  
  if (lbl_80386450 == 0) {
    return 0;
  }
  return *(u8 *)(lbl_80386450 + param_1 + 0x370);
}
u8 fn_80126778(int param_1)

{
  int unaff_r13;
  
  if (lbl_80386450 == 0) {
    return 0;
  }
  return *(u8 *)(lbl_80386450 + param_1 + 0x250);
}
int fn_80126798(int param_1)

{
  int iVar1;
  int unaff_r13;
  
  if (7 < param_1) {
    return 0;
  }
  if ((*(int *)(lbl_80386450 + param_1 * 0x18) != -1) &&
     (iVar1 = *(int *)(param_1 + lbl_80386450 * 0x18 + 4), iVar1 != 0)) {
    return iVar1;
  }
  return 0;
}
void fn_801267D8(int *param_1,int *param_2,int *param_3,int param_4)

{
  int iVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int iVar5;
  int unaff_r13;
  
  iVar5 = 0;
  piVar3 = *(int **)((u8 *)&lbl_80386450);
  do {
    if (piVar3 == (int *)0x0) {
      return;
    }
    if (iVar5 < 8) {
      if ((*piVar3 == -1) || (iVar1 = piVar3[1], iVar1 == 0)) {
        iVar1 = 0;
      }
    }
    else {
      iVar1 = 0;
    }
    if ((iVar1 != 0) && (*(int *)(iVar1 + 0x14) != 0)) {
      iVar4 = *(int *)(iVar1 + 0x18);
      if ((iVar4 != 0) && (piVar2 = (int *)(iVar1 + *(int *)(iVar1 + 0x14)), 0 < iVar4)) {
        do {
          if (*piVar2 == param_4) {
            *param_1 = piVar2[3];
            param_1[1] = piVar2[4];
            param_1[2] = piVar2[5];
            if (param_2 != (int *)0x0) {
              *param_2 = piVar2[6];
            }
            if (param_3 != (int *)0x0) {
              *param_3 = piVar2[7];
              return;
            }
            return;
          }
          piVar2 = piVar2 + 8;
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
    }
    iVar5 = iVar5 + 1;
    piVar3 = piVar3 + 6;
    if (7 < iVar5) {
      return;
    }
  } while( true );
}
