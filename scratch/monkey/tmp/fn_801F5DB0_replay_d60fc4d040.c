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

void fn_801F5DB0(u8 *param_1,int param_2,int param_3)

{
  u8 *pbVar1;
  u8 *pbVar2;
  u8 *pbVar3;
  u8 *pbVar4;
  u8 *pbVar5;
  u8 *pbVar6;
  u8 *pbVar7;
  u8 *pbVar8;
  u8 *pbVar9;
  u8 *pbVar10;
  u8 *pbVar11;
  u8 *pbVar12;
  u8 *pbVar13;
  u8 *pbVar14;
  u8 bVar15;
  u8 bVar16;
  u8 bVar17;
  u8 bVar18;
  char cVar19;
  int iVar20;
  u8 *pbVar21;
  u8 *pbVar22;
  u8 *pbVar23;
  int iVar24;
  u32 uVar25;
  u32 uVar26;
  u8 *pbVar27;
  int iVar28;
  u32 uVar29;
  u8 abStack_68 [84];
  
  bVar15 = *(u8 *)(param_3 + 4);
  bVar16 = *(u8 *)(param_2 + 4);
  uVar29 = 0;
  iVar28 = (u32)bVar16 + (bVar15 - 1);
  pbVar23 = abStack_68 + iVar28 + 1;
  *param_1 = 0;
  pbVar22 = pbVar23;
  for (; 0 < iVar28; iVar28 = iVar28 + -1) {
    iVar24 = bVar15 - 1;
    iVar20 = (iVar28 - iVar24) + -1;
    if (iVar20 < 0) {
      iVar20 = 0;
      iVar24 = iVar28 + -1;
    }
    uVar26 = (u32)bVar16 - iVar20;
    pbVar27 = (u8 *)(param_2 + iVar20 + 5);
    pbVar21 = (u8 *)(param_3 + iVar24 + 5);
    uVar25 = iVar24 + 1U;
    if ((int)uVar26 < (int)(iVar24 + 1U)) {
      uVar25 = uVar26;
    }
    if (0 < (int)uVar25) {
      uVar26 = uVar25 >> 3;
      if (uVar26 != 0) {
        do {
          bVar17 = *pbVar27;
          bVar18 = *pbVar21;
          pbVar1 = pbVar27 + 1;
          pbVar2 = pbVar21 + -1;
          pbVar3 = pbVar27 + 2;
          pbVar4 = pbVar21 + -2;
          pbVar5 = pbVar27 + 3;
          pbVar6 = pbVar21 + -3;
          pbVar7 = pbVar27 + 4;
          pbVar8 = pbVar21 + -4;
          pbVar9 = pbVar27 + 5;
          pbVar10 = pbVar21 + -5;
          pbVar11 = pbVar27 + 6;
          pbVar12 = pbVar21 + -6;
          pbVar13 = pbVar27 + 7;
          pbVar14 = pbVar21 + -7;
          pbVar27 = pbVar27 + 8;
          pbVar21 = pbVar21 + -8;
          uVar29 = uVar29 + (u32)bVar17 * (u32)bVar18 + (u32)*pbVar1 * (u32)*pbVar2 +
                   (u32)*pbVar3 * (u32)*pbVar4 + (u32)*pbVar5 * (u32)*pbVar6 +
                   (u32)*pbVar7 * (u32)*pbVar8 + (u32)*pbVar9 * (u32)*pbVar10 +
                   (u32)*pbVar11 * (u32)*pbVar12 + (u32)*pbVar13 * (u32)*pbVar14;
          uVar26 = uVar26 - 1;
        } while (uVar26 != 0);
        uVar25 = uVar25 & 7;
        if (uVar25 == 0) goto LAB_801f5ef8;
      }
      do {
        bVar17 = *pbVar27;
        pbVar27 = pbVar27 + 1;
        bVar18 = *pbVar21;
        pbVar21 = pbVar21 + -1;
        uVar29 = uVar29 + (u32)bVar17 * (u32)bVar18;
        uVar25 = uVar25 - 1;
      } while (uVar25 != 0);
    }
LAB_801f5ef8:
    uVar25 = uVar29 / 10;
    cVar19 = (char)uVar29;
    uVar29 = uVar29 / 10;
    pbVar22 = pbVar22 + -1;
    *pbVar22 = cVar19 + (char)uVar25 * -10;
  }
  *(short *)(param_1 + 2) = *(short *)(param_2 + 2) + *(short *)(param_3 + 2);
  if (uVar29 != 0) {
    pbVar22 = pbVar22 + -1;
    *pbVar22 = (u8)uVar29;
    *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
  }
  iVar28 = 0;
  for (; (iVar28 < 0x24 && (pbVar22 < pbVar23)); pbVar22 = pbVar22 + 1) {
    iVar20 = iVar28 + 5;
    iVar28 = iVar28 + 1;
    param_1[iVar20] = *pbVar22;
  }
  param_1[4] = (char)iVar28;
  if ((pbVar22 < pbVar23) && (4 < *pbVar22)) {
    if (*pbVar22 == 5) {
      pbVar21 = pbVar22 + 1;
      iVar28 = (int)pbVar23 - (int)pbVar21;
      if (pbVar21 < pbVar23) {
        do {
          if (*pbVar21 != 0) goto LAB_801f5fc4;
          pbVar21 = pbVar21 + 1;
          iVar28 = iVar28 + -1;
        } while (iVar28 != 0);
      }
      if ((pbVar22[-1] & 1) == 0) {
        return;
      }
    }
LAB_801f5fc4:
    for (pbVar22 = param_1 + 5 + ((u8)param_1[4] - 1); 8 < *pbVar22; pbVar22 = pbVar22 + -1) {
      if (pbVar22 == param_1 + 5) {
        *pbVar22 = 1;
        *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
        return;
      }
      *pbVar22 = 0;
    }
    *pbVar22 = *pbVar22 + 1;
  }
  return;
}
