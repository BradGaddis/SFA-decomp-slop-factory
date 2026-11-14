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
void fn_801AEEC0(undefined4 param_1,int param_2,int param_3,undefined4 *param_4)

{
  uint uVar1;
  int *piVar2;
  int __attribute__((aligned(16))) iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  if (param_3 == -0x80000000) {
    param_3 = 0x7fffffff;
  }
  if (param_2 == -0x80000000) {
    param_2 = 0x7fffffff;
  }
  *param_4 = 0;
  param_4[1] = 0;
  param_4[2] = 0;
  param_4[3] = 0;
  param_4[4] = 0;
  param_4[5] = 0;
  param_4[6] = 0;
  param_4[7] = 0;
  param_4[8] = 0;
  param_4[9] = param_2;
  param_4[10] = param_2;
  param_4[0xb] = param_2;
  param_4[0xc] = param_2;
  param_4[0xd] = param_2;
  param_4[0xe] = param_2;
  param_4[0xf] = param_2;
  param_4[0x10] = param_2;
  if (param_2 == param_3) {
    iVar3 = 0x11;
    piVar2 = (int *) (param_4 + 0x11);
    iVar11 = 5;
    do {
      *piVar2 = param_2;
      iVar3 = iVar3 + 0x28;
      piVar2[1] = param_2;
      piVar2[2] = param_2;
      piVar2[3] = param_2;
      piVar2[4] = param_2;
      piVar2[5] = param_2;
      piVar2[6] = param_2;
      piVar2[7] = param_2;
      piVar2[8] = param_2;
      piVar2[9] = param_2;
      piVar2[10] = param_2;
      piVar2[0xb] = param_2;
      piVar2[0xc] = param_2;
      piVar2[0xd] = param_2;
      piVar2[0xe] = param_2;
      piVar2[0xf] = param_2;
      piVar2[0x10] = param_2;
      piVar2[0x11] = param_2;
      piVar2[0x12] = param_2;
      piVar2[0x13] = param_2;
      piVar2[0x14] = param_2;
      piVar2[0x15] = param_2;
      piVar2[0x16] = param_2;
      piVar2[0x17] = param_2;
      piVar2[0x18] = param_2;
      piVar2[0x19] = param_2;
      piVar2[0x1a] = param_2;
      piVar2[0x1b] = param_2;
      piVar2[0x1c] = param_2;
      piVar2[0x1d] = param_2;
      piVar2[0x1e] = param_2;
      piVar2[0x1f] = param_2;
      piVar2[0x20] = param_2;
      piVar2[0x21] = param_2;
      piVar2[0x22] = param_2;
      piVar2[0x23] = param_2;
      piVar2[0x24] = param_2;
      piVar2[0x25] = param_2;
      piVar2[0x26] = param_2;
      piVar2[0x27] = param_2;
  piVar2 = piVar2 + 0x28;
   iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
    iVar11 = 0xe0 - iVar3;
    piVar2 = (int *) (param_4 + iVar3);
    if (iVar3 < 0xe0) {
      do {
        *piVar2 = param_2;
        piVar2 = piVar2 + 1;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
  }
  else {
    iVar3 = 0x11;
    piVar2 = (int *) (param_4 + 0x11);
    uVar1 = (uint)(param_3 - param_2) / 0xcf;
    iVar11 = 0x19;
    do {
      iVar4 = iVar3 + -0x10;
      iVar10 = iVar3 + -0xf;
      iVar9 = iVar3 + -0xe;
      iVar8 = iVar3 + -0xd;
      iVar7 = iVar3 + -0xc;
      iVar6 = iVar3 + -0xb;
      *piVar2 = param_2 + (iVar3 + -0x11) * uVar1;
      iVar5 = iVar3 + -10;
      iVar3 = iVar3 + 8;
      piVar2[1] = param_2 + iVar4 * uVar1;
      piVar2[2] = param_2 + iVar10 * uVar1;
      piVar2[3] = param_2 + iVar9 * uVar1;
      piVar2[4] = param_2 + iVar8 * uVar1;
      piVar2[5] = param_2 + iVar7 * uVar1;
      piVar2[6] = param_2 + iVar6 * uVar1;
      piVar2[7] = param_2 + iVar5 * uVar1;
      piVar2 = piVar2 + 8;
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
    iVar11 = 0xe0 - iVar3;
    piVar2 = (int *) (param_4 + iVar3);
    if ((iVar3 < 0xe0) != 0) {
      do {
        iVar4 = iVar3 + -0x11;
        iVar3 = iVar3 + 1;
        *piVar2 = param_2 + iVar4 * uVar1;
        piVar2 = piVar2 + 1;
        iVar11 = iVar11 + -1;
      } while (iVar11 != 0);
    }
  }
  param_4[0xe0] = param_3;
  param_4[0xe1] = param_3;
  param_4[0xe2] = param_3;
  param_4[0xe3] = param_3;
  param_4[0xe4] = param_3;
  param_4[0xe5] = param_3;
  param_4[0xe6] = param_3;
  param_4[0xe7] = param_3;
  param_4[0xe8] = param_3;
  param_4[0xe9] = param_3;
  param_4[0xea] = param_3;
  param_4[0xeb] = param_3;
  param_4[0xec] = param_3;
  param_4[0xed] = param_3;
  param_4[0xee] = param_3;
  param_4[0xef] = param_3;
  param_4[0xf0] = 0x7fffffff;
  param_4[0xf1] = 0x7fffffff;
  param_4[0xf2] = 0x7fffffff;
  param_4[0xf3] = 0x7fffffff;
  param_4[0xf4] = 0x7fffffff;
  param_4[0xf5] = 0x7fffffff;
  param_4[0xf6] = 0x7fffffff;
  param_4[0xf7] = 0x7fffffff;
  param_4[0xf8] = 0x7fffffff;
  param_4[0xf9] = 0x7fffffff;
  param_4[0xfa] = 0x7fffffff;
  param_4[0xfb] = 0x7fffffff;
  param_4[0xfc] = 0x7fffffff;
  param_4[0xfd] = 0x7fffffff;
  param_4[0xfe] = 0x7fffffff;
  param_4[0xff] = 0x7fffffff;
  return;
}
