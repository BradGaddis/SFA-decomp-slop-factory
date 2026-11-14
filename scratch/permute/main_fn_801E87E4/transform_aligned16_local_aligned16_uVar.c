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
extern s32 LAB_801e88f8;
extern s32 LAB_801e896c;
extern s32 LAB_801e8b44;
void fn_801E87E4(char *param_1,int param_2,int param_3)

{
  undefined1 uVar1;
  uint uVar2;
  char *pcVar3;
  undefined1 *puVar4;
  char *pcVar5;
  uint __attribute__((aligned(16))) uVar6;
  undefined1 *puVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  char cVar14;
  char cVar15;
  int iVar13;
  uint uVar16;
  
  iVar12 = 0;
  pcVar5 = param_1;
  for (iVar10 = 0; iVar10 < 0x10; iVar10 = iVar10 + 2) {
    *pcVar5 = (char)iVar12;
    pcVar5[1] = (char)iVar12 + '\x01';
    iVar12 = iVar12 + 3;
    pcVar5 = pcVar5 + 2;
  }
  uVar2 = 0xb1U - iVar10 >> 1;
  if ((iVar10 < 0xb0) != 0) {
    uVar16 = 0xb1U - iVar10 >> 4;
    if (uVar16 != 0) {
      do {
        cVar14 = (char)iVar12;
        param_1[iVar10] = cVar14;
        (param_1 + iVar10)[1] = cVar14;
        param_1[iVar10 + 2] = cVar14 + '\x01';
        (param_1 + iVar10 + 2)[1] = cVar14 + '\x01';
        param_1[iVar10 + 4] = cVar14 + '\x02';
        (param_1 + iVar10 + 4)[1] = cVar14 + '\x02';
        param_1[iVar10 + 6] = cVar14 + '\x03';
        (param_1 + iVar10 + 6)[1] = cVar14 + '\x03';
        param_1[iVar10 + 8] = cVar14 + '\x04';
        (param_1 + iVar10 + 8)[1] = cVar14 + '\x04';
        param_1[iVar10 + 10] = cVar14 + '\x05';
        (param_1 + iVar10 + 10)[1] = cVar14 + '\x05';
        iVar11 = iVar10 + 0xe;
        param_1[iVar10 + 0xc] = cVar14 + '\x06';
        (param_1 + iVar10 + 0xc)[1] = cVar14 + '\x06';
        iVar10 = iVar10 + 0x10;
        param_1[iVar11] = cVar14 + '\a';
        (param_1 + iVar11)[1] = cVar14 + '\a';
        iVar12 = iVar12 + 8;
        uVar16 = uVar16 - 1;
      } while (uVar16 != 0);
      uVar2 = uVar2 & 7;
      if (uVar2 == 0) goto LAB_801e88f8;
    }
    do {
      pcVar5 = param_1 + iVar10;
      iVar10 = iVar10 + 2;
      *pcVar5 = (char)iVar12;
      pcVar5[1] = (char)iVar12;
      iVar12 = iVar12 + 1;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
LAB_801e88f8:
  pcVar5 = param_1 + iVar10;
  uVar2 = 0xc0 - iVar10;
  if (0xc0 > iVar10) {
    uVar16 = uVar2 >> 3;
    uVar6 = uVar2;
    if (uVar16 == 0) goto LAB_801e896c;
    do {
      cVar14 = (char)iVar12;
      *pcVar5 = cVar14;
      pcVar5[1] = cVar14 + '\x01';
      pcVar5[2] = cVar14 + '\x02';
      pcVar5[3] = cVar14 + '\x03';
      pcVar5[4] = cVar14 + '\x04';
      pcVar5[5] = cVar14 + '\x05';
      pcVar5[6] = cVar14 + '\x06';
      pcVar5[7] = cVar14 + '\a';
      iVar12 = iVar12 + 8;
      pcVar5 = pcVar5 + 8;
      uVar16 = uVar16 - 1;
    } while (uVar16 != 0);
    for (uVar6 = uVar2 & 7; uVar6 != 0; uVar6 = uVar6 - 1) {
LAB_801e896c:
      *pcVar5 = (char)iVar12;
      iVar12 = iVar12 + 1;
      pcVar5 = pcVar5 + 1;
    }
    iVar10 = iVar10 + uVar2;
  }
  iVar11 = 0x100 - iVar10;
  param_1 = param_1 + iVar10;
  if (iVar10 < 0x100) {
    do {
      cVar14 = -1;
      if (iVar12 < 0xff) {
        cVar14 = (char)iVar12;
      }
      *param_1 = cVar14;
      iVar12 = iVar12 + 2;
      param_1 = param_1 + 1;
      iVar11 = iVar11 + -1;
    } while (iVar11 != 0);
  }
  iVar10 = 0x80;
  iVar11 = 2;
  iVar12 = 0x80;
  do {
    *((s32 *) &iVar8) = iVar12;
    pcVar5 = (char *)(param_2 + iVar8);
    pcVar3 = (char *)(param_3 + iVar8);
    cVar15 = (char)iVar10;
    *pcVar5 = cVar15;
    *pcVar3 = cVar15;
    pcVar5[-1] = cVar15;
    pcVar3[-1] = cVar15;
    pcVar5[-2] = cVar15;
    pcVar5 = (char *)(param_2 + iVar8 + -3);
    pcVar3[-2] = cVar15;
    cVar14 = cVar15 + -1;
    pcVar3 = (char *)(param_3 + iVar8 + -3);
    *pcVar5 = cVar14;
    *pcVar3 = cVar14;
    pcVar5[-1] = cVar14;
    pcVar3[-1] = cVar14;
    pcVar5[-2] = cVar14;
    pcVar5 = (char *)(param_2 + iVar8 + -6);
    pcVar3[-2] = cVar14;
    cVar14 = cVar15 + -2;
    pcVar3 = (char *)(param_3 + iVar8 + -6);
    *pcVar5 = cVar14;
    *pcVar3 = cVar14;
    pcVar5[-1] = cVar14;
    pcVar3[-1] = cVar14;
    pcVar5[-2] = cVar14;
    pcVar5 = (char *)(param_2 + iVar8 + -9);
    pcVar3[-2] = cVar14;
    cVar15 = cVar15 + -3;
    pcVar3 = (char *)(param_3 + iVar8 + -9);
    iVar12 = iVar8 + -0xc;
    *pcVar5 = cVar15;
    *pcVar3 = cVar15;
    pcVar5[-1] = cVar15;
    pcVar3[-1] = cVar15;
    pcVar5[-2] = cVar15;
    pcVar3[-2] = cVar15;
    iVar10 = iVar10 + -4;
    iVar11 = iVar11 + -1;
  } while (iVar11 != 0);
  iVar11 = iVar12 * iVar10;
  puVar7 = (undefined1 *)(param_2 + iVar12);
  puVar4 = (undefined1 *)(param_3 + iVar12);
  uVar2 = iVar8 - 0xb;
  if (iVar12 > -1) {
    uVar16 = uVar2 >> 3;
    if (uVar16 != 0) {
      do {
        uVar1 = (undefined1)(iVar11 / iVar12);
        *puVar7 = uVar1;
        *puVar4 = uVar1;
        iVar8 = (iVar11 - iVar10) - iVar10;
        uVar1 = (undefined1)((iVar11 - iVar10) / iVar12);
        puVar7[-1] = uVar1;
        puVar4[-1] = uVar1;
        iVar11 = iVar8 - iVar10;
        uVar1 = (undefined1)(iVar8 / iVar12);
        puVar7[-2] = uVar1;
        puVar4[-2] = uVar1;
        iVar8 = iVar11 - iVar10;
        uVar1 = (undefined1)(iVar11 / iVar12);
        puVar7[-3] = uVar1;
        puVar4[-3] = uVar1;
        iVar11 = iVar8 - iVar10;
        uVar1 = (undefined1)(iVar8 / iVar12);
        puVar7[-4] = uVar1;
        puVar4[-4] = uVar1;
        iVar8 = iVar11 - iVar10;
        uVar1 = (undefined1)(iVar11 / iVar12);
        puVar7[-5] = uVar1;
        puVar4[-5] = uVar1;
        iVar9 = iVar8 - iVar10;
        uVar1 = (undefined1)(iVar8 / iVar12);
        puVar7[-6] = uVar1;
        puVar4[-6] = uVar1;
        iVar11 = iVar9 - iVar10;
        uVar1 = (undefined1)(iVar9 / iVar12);
        puVar7[-7] = uVar1;
        puVar7 = puVar7 + -8;
        puVar4[-7] = uVar1;
        puVar4 = puVar4 + -8;
        uVar16 = uVar16 - 1;
      } while (uVar16 != 0);
      uVar2 = uVar2 & 7;
      if (!uVar2) goto LAB_801e8b44;
    }
    do {
      iVar8 = iVar11 / iVar12;
      iVar11 = iVar11 - iVar10;
      uVar1 = (undefined1)iVar8;
      *puVar7 = uVar1;
      puVar7 = puVar7 + -1;
      *puVar4 = uVar1;
      puVar4 = puVar4 + -1;
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
LAB_801e8b44:
  iVar12 = 0x80;
  iVar10 = 0x80;
  iVar11 = 2;
  do {
    pcVar5 = (char *)(param_2 + iVar12);
    pcVar3 = (char *)(param_3 + iVar12);
    cVar15 = (char)iVar10;
    *pcVar5 = cVar15;
    *pcVar3 = cVar15;
    pcVar5[1] = cVar15;
    pcVar3[1] = cVar15;
    pcVar5[2] = cVar15;
    pcVar5 = (char *)(param_2 + iVar12 + 3);
    pcVar3[2] = cVar15;
    cVar14 = cVar15 + '\x01';
    pcVar3 = (char *)(param_3 + iVar12 + 3);
    *pcVar5 = cVar14;
    *pcVar3 = cVar14;
    pcVar5[1] = cVar14;
    pcVar3[1] = cVar14;
    pcVar5[2] = cVar14;
    pcVar5 = (char *)(param_2 + iVar12 + 6);
    pcVar3[2] = cVar14;
    cVar14 = cVar15 + '\x02';
    pcVar3 = (char *)(param_3 + iVar12 + 6);
    *pcVar5 = cVar14;
    *pcVar3 = cVar14;
    pcVar5[1] = cVar14;
    pcVar3[1] = cVar14;
    pcVar5[2] = cVar14;
    pcVar5 = (char *)(param_2 + iVar12 + 9);
    pcVar3[2] = cVar14;
    cVar15 = cVar15 + '\x03';
    pcVar3 = (char *)(param_3 + iVar12 + 9);
    iVar12 = iVar12 + 0xc;
    *pcVar5 = cVar15;
    *pcVar3 = cVar15;
    pcVar5[1] = cVar15;
    pcVar3[1] = cVar15;
    pcVar5[2] = cVar15;
    pcVar3[2] = cVar15;
    iVar10 = iVar10 + 4;
    iVar11 = iVar11 + -1;
  } while (iVar11 != 0);
  iVar11 = 0xff - iVar10;
  iVar8 = 0xff - iVar12;
  pcVar3 = (char *)(param_2 + iVar12);
  pcVar5 = (char *)(param_3 + iVar12);
  uVar2 = 0x100 - iVar12;
  if (0xff < iVar12) {
    return;
  }
  uVar16 = uVar2 >> 3;
  cVar14 = (char)iVar10;
  iVar10 = iVar12;
  if (uVar16 != 0) {
    do {
      cVar15 = cVar14 + (char)((iVar11 * (iVar10 - iVar12)) / iVar8);
      *pcVar3 = cVar15;
      *pcVar5 = cVar15;
      cVar15 = cVar14 + (char)((iVar11 * ((iVar10 + 1) - iVar12)) / iVar8);
      pcVar3[1] = cVar15;
      pcVar5[1] = cVar15;
      cVar15 = cVar14 + (char)((iVar11 * ((iVar10 + 2) - iVar12)) / iVar8);
      pcVar3[2] = cVar15;
      pcVar5[2] = cVar15;
      cVar15 = cVar14 + (char)((iVar11 * ((iVar10 + 3) - iVar12)) / iVar8);
      pcVar3[3] = cVar15;
      pcVar5[3] = cVar15;
      iVar9 = iVar10 + 6;
      cVar15 = cVar14 + (char)((iVar11 * ((iVar10 + 4) - iVar12)) / iVar8);
      pcVar3[4] = cVar15;
      pcVar5[4] = cVar15;
      iVar13 = iVar10 + 7;
      cVar15 = cVar14 + (char)((iVar11 * ((iVar10 + 5) - iVar12)) / iVar8);
      pcVar3[5] = cVar15;
      pcVar5[5] = cVar15;
      iVar10 = iVar10 + 8;
      cVar15 = cVar14 + (char)((iVar11 * (iVar9 - iVar12)) / iVar8);
      pcVar3[6] = cVar15;
      pcVar5[6] = cVar15;
      cVar15 = cVar14 + (char)((iVar11 * (iVar13 - iVar12)) / iVar8);
      pcVar3[7] = cVar15;
      pcVar3 = pcVar3 + 8;
      pcVar5[7] = cVar15;
      pcVar5 = pcVar5 + 8;
      uVar16 = uVar16 - 1;
    } while (uVar16 != 0);
    uVar2 = uVar2 & 7;
    if (uVar2 == 0) {
      return;
    }
  }
  do {
    cVar15 = cVar14 + (char)((iVar11 * (iVar10 - iVar12)) / iVar8);
    *pcVar3 = cVar15;
    pcVar3 = pcVar3 + 1;
    *pcVar5 = cVar15;
    pcVar5 = pcVar5 + 1;
    uVar2 = uVar2 - 1;
    iVar10 = iVar10 + 1;
  } while (uVar2 != 0);
  return;
}
