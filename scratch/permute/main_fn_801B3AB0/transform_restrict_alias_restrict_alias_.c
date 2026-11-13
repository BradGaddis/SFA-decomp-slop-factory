typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int int3;
typedef unsigned int uint3;
typedef unsigned char undefined;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef int size_t;
typedef int ssize_t;
typedef unsigned char bool;
typedef unsigned char byte;
typedef int BOOL;
typedef int M2C_UNK;
typedef signed char M2C_UNK8;
typedef short M2C_UNK16;
typedef int M2C_UNK32;
typedef long long M2C_UNK64;
typedef void code;
#define true 1
#define false 0
#define NULL ((void *)0)
extern s32 lbl_8036C140;
extern s32 lbl_8036C144;
undefined4 fn_801B3AB0(uint * __restrict param_1, int * __restrict param_2, int * __restrict param_3, int * __restrict param_4) {
    uint *self = param_1;
  short sVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint *puVar6;
  undefined4 uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  int iVar11;
  
  uVar7 = 0;
  uVar3 = self[2];
  uVar2 = *self;
  uVar4 = self[1];
  puVar6 = (uint *)self[3];
  uVar10 = uVar2 >> 0x15;
  uVar8 = param_2[1];
  if (0x15 < (int)uVar3) {
    uVar10 = uVar10 | uVar4 >> (0x35 - uVar3 & 0x3f);
  }
  if (uVar10 >> 7 == 0) {
    sVar1 = *(short *)(lbl_8036C144 + uVar10 * 2);
  }
  else {
    sVar1 = *(short *)(lbl_8036C140 + (uVar10 >> 5 & 0x7fffffe));
  }
  iVar11 = (int)(char)sVar1;
  if (iVar11 == 0x7f) {
    uVar7 = 0xffffffff;
  }
  else {
    uVar3 = uVar3 + ((uint)(int)sVar1 >> 8 & 0xff);
    if ((int)uVar3 < 0x20) {
      uVar2 = uVar2 << ((uint)(int)sVar1 >> 8 & 0x3f);
    }
    else {
      uVar3 = uVar3 - 0x20;
      uVar2 = uVar4 << (uVar3 & 0x3f);
      uVar4 = *puVar6;
      puVar6 = puVar6 + 1;
    }
    if (iVar11 == 0) {
      *param_3 = *param_4;
    }
    else {
      if (uVar8 != 0) {
        uVar10 = 0x20 - uVar8;
        if ((int)uVar3 < (int)uVar10) {
          uVar10 = uVar2 >> (uVar10 & 0x3f);
          uVar3 = uVar8 + uVar3;
          uVar2 = uVar2 << (uVar8 & 0x3f);
        }
        else {
          uVar3 = uVar3 - uVar10;
          if (uVar3 == 0) {
            uVar10 = uVar2 >> (uVar10 & 0x3f);
          }
          else {
            uVar10 = (uVar2 | uVar4 >> (uVar8 - uVar3 & 0x3f)) >> (uVar10 & 0x3f);
            uVar4 = uVar4 << (uVar3 & ~0xFFFFFFC0);
          }
          uVar5 = *puVar6;
          puVar6 = puVar6 + 1;
          uVar2 = uVar4;
          uVar4 = uVar5;
        }
  iVar9 = (param_2[3] + -1) - uVar10;
         iVar11 = iVar11 << (uVar8 & 0x3f);
        if (iVar11 < 1) {
          iVar11 = iVar11 + iVar9;
        }
        else {
          iVar11 = iVar11 - iVar9;
        }
      }
      *param_3 = (iVar11 + *param_4 << (param_2[2] & 0x3fU)) >> (param_2[2] & 0x3fU);
      *param_4 = *param_3;
    }
    if (*param_2 != 0) {
      *param_3 = *param_3 << 1;
    }
  }
  *self = uVar2;
  self[1] = uVar4;
  self[2] = uVar3;
  self[3] = (uint)puVar6;
  return uVar7;
}
