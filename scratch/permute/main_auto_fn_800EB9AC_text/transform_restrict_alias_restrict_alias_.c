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

extern u32 lbl_80215148;
extern f32 lbl_80389800;
extern u32 lbl_8038B6D0;
extern u16 lbl_8038B6D4;
u32 fn_800EB9AC(double param_1, int param_2, u32 * __restrict param_3, u32 * __restrict param_4, u32 param_5, u8 * __restrict param_6, u32 * __restrict param_7) {
    u32 *self = param_3;
  u8 uVar1;
  u8 uVar2;
  u32 uVar3;
  u16 uVar4;
  u16 uVar5;
  int unaff_r2;
  u32 *puVar6;
  u8 *puVar7;
  u32 uVar8;
  u32 uVar9;
  char *pcVar10;
  int iVar11;
  u32 uVar12;
  u16 *puVar13;
  u32 *puVar14;
  u32 local_28;
  u16 local_24;
  u32 local_20;
  u32 local_1c;
  u32 local_18;
  
  if (*(u8 *)(param_2 + 0x48) == 0) {
    pcVar10 = (char *)0x0;
  }
  else {
    pcVar10 = (char *)(param_2 + (u32)*(u8 *)(param_2 + 0x48) * 4);
  }
  uVar9 = 0;
  for (; ((int)uVar9 < (int)(u32)*(u8 *)(param_2 + 0x3b) && (*pcVar10 != '\0'));
      pcVar10 = pcVar10 + 1) {
    uVar9 = uVar9 + 1;
  }
  if (uVar9 == *(u8 *)(param_2 + 0x3b)) {
    uVar9 = 0xffffffff;
  }
  else {
    *(char *)(param_2 + 0x3c) = *(char *)(param_2 + 0x3c) + '\x01';
    if (*(u8 *)(param_2 + 0x48) == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = param_2 + (u32)*(u8 *)(param_2 + 0x48) * 4;
    }
    *(u8 *)(iVar11 + uVar9) = 0xff;
    if (*(char *)(param_2 + 0x3a) == '\0') {
      local_20 = lbl_80215148;
      local_1c = *(u32 *)((u8 *)&lbl_80215148 + 0x4);
      local_18 = *(u32 *)((u8 *)&lbl_80215148 + 0x8);
      local_28 = *(u32 *)(u8 *)&lbl_8038B6D0;
      local_24 = *(u16 *)(u8 *)&lbl_8038B6D4;
      uVar12 = (u32)*(u8 *)(param_2 + 0x49);
      if (uVar12 == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = param_2 + uVar12 * 4;
      }
      if (iVar11 != 0) {
        if (uVar12 == 0) {
          iVar11 = 0;
        }
        else {
          iVar11 = param_2 + uVar12 * 4;
        }
        puVar14 = (u32 *)(iVar11 + uVar9 * 0xc);
        puVar6 = self;
        if (self == (u32 *)0x0) {
          puVar6 = &local_20;
        }
        uVar8 = puVar6[2];
        puVar6 = self;
        if (self == (u32 *)0x0) {
          puVar6 = &local_20;
        }
        uVar3 = puVar6[1];
        if (self == (u32 *)0x0) {
          self = &local_20;
        }
        *puVar14 = *self;
        puVar14[1] = uVar3;
        puVar14[2] = uVar8;
      }
      uVar12 = (u32)*(u8 *)(param_2 + 0x4a);
      if (uVar12 == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = param_2 + uVar12 * 4;
      }
      if (iVar11 != 0) {
        if (uVar12 == 0) {
          iVar11 = 0;
        }
        else {
          iVar11 = param_2 + uVar12 * 4;
        }
        puVar13 = (u16 *)(iVar11 + uVar9 * 6);
        puVar6 = param_4;
        if (param_4 == (u32 *)0x0) {
          puVar6 = &local_28;
        }
        uVar4 = *(u16 *)(puVar6 + 1);
        puVar6 = param_4;
        if (param_4 == (u32 *)0x0) {
          puVar6 = &local_28;
        }
        uVar5 = *(u16 *)((int)puVar6 + 2);
        if (param_4 == (u32 *)0x0) {
          param_4 = &local_28;
        }
        *puVar13 = *(u16 *)param_4;
        puVar13[1] = uVar5;
        puVar13[2] = uVar4;
      }
    }
    uVar12 = (u32)*(u8 *)(param_2 + 0x4b);
    if (uVar12 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = param_2 + uVar12 * 4;
    }
    if (iVar11 != 0) {
      if (uVar12 == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = param_2 + uVar12 * 4;
      }
      *(float *)(iVar11 + uVar9 * 4) = (float)param_1;
    }
    uVar12 = (u32)*(u8 *)(param_2 + 0x4c);
    if (uVar12 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = param_2 + uVar12 * 4;
    }
    if (iVar11 != 0) {
      if (uVar12 == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = param_2 + uVar12 * 4;
      }
      *(u32 *)(iVar11 + uVar9 * 4) = param_5;
    }
    uVar12 = (u32)*(u8 *)(param_2 + 0x4d);
    if (uVar12 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = param_2 + uVar12 * 4;
    }
    if (iVar11 != 0) {
      if (uVar12 == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = param_2 + uVar12 * 4;
      }
      puVar7 = (u8 *)(iVar11 + uVar9 * 4);
      uVar1 = param_6[1];
      *puVar7 = *param_6;
      uVar2 = param_6[2];
      puVar7[1] = uVar1;
      uVar1 = param_6[3];
      puVar7[2] = uVar2;
      puVar7[3] = uVar1;
    }
    uVar12 = (u32)*(u8 *)(param_2 + 0x4e);
    if (uVar12 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = param_2 + uVar12 * 4;
    }
    if (iVar11 != 0) {
      if (param_7 == (u32 *)0x0) {
        uVar8 = 0xffffffff;
      }
      else {
        uVar8 = *param_7;
      }
      if (uVar12 == 0) {
        iVar11 = 0;
      }
      else {
        iVar11 = param_2 + uVar12 * 4;
      }
      puVar6 = (u32 *)(iVar11 + uVar9 * 8);
      *puVar6 = (unsigned int) param_7;
      puVar6[1] = uVar8;
    }
    uVar12 = (u32)*(u8 *)(param_2 + 0x4f);
    if (uVar12 == 0) {
      iVar11 = 0;
    }
    else {
      iVar11 = param_2 + uVar12 * 4;
    }
    if (iVar11 != 0) {
      if (uVar12 == 0) {
        param_2 = 0;
      }
      else {
        param_2 = param_2 + uVar12 * 4;
      }
      *(u32 *)(param_2 + uVar9 * 4) = *(u32 *)(u8 *)&lbl_80389800;
    }
  }
  return uVar9;
}
