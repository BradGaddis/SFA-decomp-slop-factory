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
typedef unsigned char bool;
typedef void (*code_t)();
#define true 1
#define false 0

extern u32 lbl_80386AF0;
extern u32 lbl_80386AF8;
void fn_80188D88(u32 param_1,u32 param_2,int param_3,int param_4,int param_5,u32 param_6,
                u32 param_7,u32 param_8,u8 param_9,u8 param_10,u8 param_11,
                u8 param_12)

{
  bool bVar1;
  u8 *puVar9;
  u32 __attribute__((aligned(16))) uVar3;
  u32 *puVar4;
  u32 uVar5;
  int unaff_r13;
  u32 *puVar6;
  int iVar7;
  int iVar8;
  int iVar2;
  u32 uVar10;
  
  uVar3 = param_8 & 0xf;
  if (param_8 == 0x13) {
    uVar3 = 0xb;
  }
  if ((param_8 == 0x26) || ((((int)param_8 < 0x26 && ((int)param_8 < 4)) && (0 <= (int)param_8)))) {
    uVar5 = 0x18000;
  }
  else {
    uVar5 = 0x10000;
  }
  iVar2 = 0;
  if (((param_10 != 0) || (param_11 != 0)) || (param_12 != 0)) {
    iVar2 = 1;
  }
  if (iVar2 != 0) {
    puVar9 = *(u8 **)(lbl_80386AF0 + 8);
    *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
    *puVar9 = 0x61;
    puVar4 = *(u32 **)(lbl_80386AF0 + 8);
    *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
    *puVar4 = (u32)param_12 << 4 | 0x4000000f;
    puVar9 = *(u8 **)(lbl_80386AF0 + 8);
    *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
    *puVar9 = 0x61;
    puVar4 = *(u32 **)(lbl_80386AF0 + 8);
    *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
    *puVar4 = (u32)param_10 << 3 | (u32)param_11 << 4 | 0x41000000;
  }
  *((s32 *) &bVar1) = false;
  if (((param_8 & 0x10) == 0x10) && (lbl_80386AF8 != 3)) {
    bVar1 = true;
    uVar10 = 0x43000003;
  }
  else {
    uVar10 = lbl_80386AF8 | 0x43000000;
  }
  if ((iVar2 != 0) || ((param_8 & 0x10) == 0x10)) {
    puVar9 = *(u8 **)(lbl_80386AF0 + 8);
    *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
    *puVar9 = 0x61;
    puVar6 = *(u32 **)(lbl_80386AF0 + 8);
    *(u32 **)(lbl_80386AF0 + 8) = puVar6 + 1;
    *puVar6 = 0xfe000047;
    puVar9 = *(u8 **)(lbl_80386AF0 + 8);
    *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
    *puVar9 = 0x61;
    puVar4 = *(u32 **)(lbl_80386AF0 + 8);
    *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
    *puVar4 = uVar10;
  }
  param_6 = param_6 & 0xffff;
  switch(param_8) {
  case 0:
  case 8:
  case 0xe:
  case 0x20:
  case 0x30:
    iVar8 = 3;
    break;
  case 1:
  case 2:
  case 9:
  case 0x11:
  case 0x22:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x39:
  case 0x3a:
    iVar8 = 3;
    break;
  case 3:
  case 4:
  case 5:
  case 6:
  case 10:
  case 0x13:
  case 0x16:
  case 0x23:
  case 0x2b:
  case 0x2c:
  case 0x3c:
    iVar8 = 2;
    break;
  default:
    iVar8 = 0;
  }
  if (param_6 == 0) {
    param_6 = 1;
  }
  iVar7 = 0;
  if ((param_8 == 6) || (param_8 == 0x16)) {
    iVar7 = 1;
  }
  puVar9 = *(u8 **)(lbl_80386AF0 + 8);
  *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0x61;
  puVar4 = *(u32 **)(lbl_80386AF0 + 8);
  *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
  *puVar4 = param_3 << 10 | 0x49000000U | param_2;
  puVar9 = *(u8 **)(lbl_80386AF0 + 8);
  *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0x61;
  puVar4 = *(u32 **)(lbl_80386AF0 + 8);
  *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
  *puVar4 = (param_5 + -1) * 0x400 | 0x4a000000U | param_4 - 1U;
  puVar9 = *(u8 **)(lbl_80386AF0 + 8);
  *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0x61;
  puVar4 = *(u32 **)(lbl_80386AF0 + 8);
  *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
  *puVar4 = ((int)(param_6 + (1 << iVar8) + -1) >> iVar8) * (1 - (-iVar7 >> 0x1f)) | 0x4d000000;
  puVar9 = *(u8 **)(lbl_80386AF0 + 8);
  *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0x61;
  puVar4 = *(u32 **)(lbl_80386AF0 + 8);
  *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
  *puVar4 = param_1 >> 5 & 0x1ffffff | 0x4b000000;
  puVar9 = *(u8 **)(lbl_80386AF0 + 8);
  *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0x61;
  puVar6 = *(u32 **)(lbl_80386AF0 + 8);
  *(u32 **)(lbl_80386AF0 + 8) = puVar6 + 1;
  *puVar6 = 0xfe01ca78;
  puVar9 = *(u8 **)(lbl_80386AF0 + 8);
  *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0x61;
  puVar4 = *(u32 **)(lbl_80386AF0 + 8);
  *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
  *puVar4 = uVar3 | uVar5 & 0xfffffff8 |
                    (uVar3 & 7) << 4 | iVar2 << 0xb | 0x52000000U | (u32)param_9 << 9;
  if (bVar1) {
    uVar3 = lbl_80386AF8;
    puVar9 = *(u8 **)(lbl_80386AF0 + 8);
    *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
    *puVar9 = 0x61;
    puVar6 = *(u32 **)(lbl_80386AF0 + 8);
    *(u32 **)(lbl_80386AF0 + 8) = puVar6 + 1;
    *puVar6 = 0xfe000047;
    puVar9 = *(u8 **)(lbl_80386AF0 + 8);
    *(u8 **)(lbl_80386AF0 + 8) = puVar9 + 1;
    *puVar9 = 0x61;
    puVar4 = *(u32 **)(lbl_80386AF0 + 8);
    *(u32 **)(lbl_80386AF0 + 8) = puVar4 + 1;
    *puVar4 = uVar3 | 0x43000000;
  }
  return;
}
