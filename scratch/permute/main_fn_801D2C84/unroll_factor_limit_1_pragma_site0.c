#pragma ppc_unroll_factor_limit 1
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

extern u32 lbl_8021A4D0;
extern u32 lbl_8021A4F4;
extern u32 lbl_8021A514;
extern u32 lbl_8021A6D0;
extern u32 fn_801DF658();
void fn_801D2C84(u32 param_1,u32 param_2,int param_3,int param_4,int param_5,
                int *param_6)

{
    u16 s0;
  int iVar1;
  u32 uVar2;
  int extraout_r4;
  int iVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  u32 uVar8;
  int iVar9;
  
  uVar8 = *(u32 *)(&lbl_8021A6D0 + param_3 * 4);
  iVar9 = *(int *)(&lbl_8021A4D0 + param_3 * 4);
  fn_801DF658(param_1,param_2,(int)(uVar8 << 1 | uVar8 >> 0x1f) >> 0x1f,uVar8 << 1,0,90000000);
  *(u16 *)((int)param_6 + 0x1e) = (u16)extraout_r4 & 1;
  uVar2 = (extraout_r4 >> 1) - param_5;
  *param_6 = param_3;
  param_6[1] = param_4;
  uVar2 = uVar2 & (int)(-uVar2 & ~uVar2) >> 0x1f;
  if ((param_4 == 0) || ((uVar8 != 0x7512 && (uVar8 != 0xea24)))) {
    iVar3 = (int)uVar2 / iVar9;
    iVar7 = iVar3 / 0x3c + (iVar3 >> 0x1f);
    iVar6 = iVar7 - (iVar7 >> 0x1f);
    iVar4 = iVar6 / 0x3c + (iVar6 >> 0x1f);
    iVar1 = iVar4 - (iVar4 >> 0x1f);
    iVar9 = uVar2 - iVar3 * iVar9;
  iVar6 = iVar6 + (iVar4 - (iVar4 >> 0x1f)) * -0x3c;
     iVar3 = iVar3 + (iVar7 - (iVar7 >> 0x1f)) * -0x3c;
  }
  else {
    piVar5 = (int *) (&lbl_8021A514);
    if (uVar8 == 0x7512) {
      piVar5 = (int *) (&lbl_8021A4F4);
    }
    iVar1 = (int)uVar2 / *piVar5;
    iVar9 = uVar2 - iVar1 * *piVar5;
    iVar7 = iVar9 / piVar5[1];
    iVar9 = iVar9 - iVar7 * piVar5[1];
    if (iVar9 < piVar5[6]) {
      iVar6 = 0;
      iVar3 = iVar9 / piVar5[5];
      iVar9 = iVar9 - iVar3 * piVar5[5];
    }
    else {
      iVar9 = iVar9 - piVar5[2];
      iVar4 = iVar9 / piVar5[3];
      iVar6 = iVar4 + 1;
      iVar9 = iVar9 - iVar4 * piVar5[3];
      if ((iVar9 < piVar5[4]) != 0) {
        iVar3 = 0;
        iVar9 = iVar9 + piVar5[7];
      }
      else {
  iVar4 = iVar9 / piVar5[5];
         iVar9 = iVar9 - piVar5[4];
        iVar3 = iVar4 + 1;
        iVar9 = iVar9 - iVar4 * piVar5[5];
      }
    }
    iVar6 = iVar6 + piVar5[6] * iVar7;
  }
  param_6[2] = iVar1;
  param_6[3] = iVar6;
  param_6[4] = iVar3;
  param_6[5] = iVar9;
  return;
}
