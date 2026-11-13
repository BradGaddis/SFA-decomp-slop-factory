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
extern u32 lbl_8021A2F8;
void fn_801BC320(int param_1,int param_2,int param_3)

{
  double dVar1;
  double *pdVar2;
  double *pdVar3;
  uint uVar4;
  double *pdVar5;
  double *pdVar6;
  uint *puVar7;
  int iVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  
  dVar1 = lbl_8021A2F8;
  pdVar6 = *(double **)(param_1 + 4);
  pdVar5 = *(double **)(param_1 + 8);
  puVar7 = (uint *)(param_2 + 4);
  pdVar2 = *(double **)(param_1 + 0xc);
  iVar8 = 0;
  do {
    pdVar3 = (double *)*puVar7;
    uVar4 = puVar7[1];
    puVar7 = puVar7 + 2;
    if (param_3 < 0) {
      if (((uint)pdVar3 & 0x1f) == 0) {
        iVar9 = 4;
        do {
          dataCacheBlockClearToZero(pdVar3);
          dVar10 = *(double *)((int)pdVar5 + 2);
          dVar13 = *(double *)((int)pdVar2 + 2);
          dVar11 = *(double *)((int)pdVar5 + 4);
          dVar16 = *(double *)((int)pdVar2 + 4);
          dVar12 = *(double *)((int)pdVar5 + 6);
          dVar17 = *(double *)((int)pdVar2 + 6);
          dVar14 = *(double *)((int)pdVar6 + 4);
          dVar15 = pdVar6[1];
          dVar18 = *(double *)((int)pdVar6 + 0xc);
          *pdVar3 = *pdVar5 + *pdVar2 + dVar1 + *pdVar6;
          *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1 + dVar14;
          *(double *)((int)pdVar3 + 4) = dVar11 + dVar16 + dVar1 + dVar15;
          *(double *)((int)pdVar3 + 6) = dVar12 + dVar17 + dVar1 + dVar18;
          pdVar3 = (double *)((int)pdVar3 + uVar4);
          dataCacheBlockClearToZero(pdVar3);
          dVar10 = *(double *)((int)pdVar5 + 10);
          dVar13 = *(double *)((int)pdVar2 + 10);
          dVar11 = *(double *)((int)pdVar5 + 0xc);
          dVar16 = *(double *)((int)pdVar2 + 0xc);
          dVar12 = *(double *)((int)pdVar5 + 0xe);
          dVar17 = *(double *)((int)pdVar2 + 0xe);
          dVar14 = *(double *)((int)pdVar6 + 0x14);
          dVar15 = pdVar6[3];
          dVar18 = *(double *)((int)pdVar6 + 0x1c);
          *pdVar3 = pdVar5[1] + pdVar2[1] + dVar1 + pdVar6[2];
          *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1 + dVar14;
          *(double *)((int)pdVar3 + 4) = dVar11 + dVar16 + dVar1 + dVar15;
          *(double *)((int)pdVar3 + 6) = dVar12 + dVar17 + dVar1 + dVar18;
          pdVar3 = (double *)((int)pdVar3 + uVar4);
          pdVar5 = pdVar5 + 2;
          pdVar2 = pdVar2 + 2;
          pdVar6 = pdVar6 + 4;
          iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
      }
      else {
        iVar9 = 4;
        do {
          dVar10 = *(double *)((int)pdVar5 + 2);
          dVar13 = *(double *)((int)pdVar2 + 2);
          dVar11 = *(double *)((int)pdVar5 + 4);
          dVar16 = *(double *)((int)pdVar2 + 4);
          dVar12 = *(double *)((int)pdVar5 + 6);
          dVar17 = *(double *)((int)pdVar2 + 6);
          dVar14 = *(double *)((int)pdVar6 + 4);
          dVar15 = pdVar6[1];
          dVar18 = *(double *)((int)pdVar6 + 0xc);
          *pdVar3 = *pdVar5 + *pdVar2 + dVar1 + *pdVar6;
          *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1 + dVar14;
          *(double *)((int)pdVar3 + 4) = dVar11 + dVar16 + dVar1 + dVar15;
          *(double *)((int)pdVar3 + 6) = dVar12 + dVar17 + dVar1 + dVar18;
          pdVar3 = (double *)((int)pdVar3 + uVar4);
          dVar10 = *(double *)((int)pdVar5 + 10);
          dVar13 = *(double *)((int)pdVar2 + 10);
          dVar11 = *(double *)((int)pdVar5 + 0xc);
          dVar16 = *(double *)((int)pdVar2 + 0xc);
          dVar12 = *(double *)((int)pdVar5 + 0xe);
          dVar17 = *(double *)((int)pdVar2 + 0xe);
          dVar14 = *(double *)((int)pdVar6 + 0x14);
          dVar15 = pdVar6[3];
          dVar18 = *(double *)((int)pdVar6 + 0x1c);
          *pdVar3 = pdVar5[1] + pdVar2[1] + dVar1 + pdVar6[2];
          *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1 + dVar14;
          *(double *)((int)pdVar3 + 4) = dVar11 + dVar16 + dVar1 + dVar15;
          *(double *)((int)pdVar3 + 6) = dVar12 + dVar17 + dVar1 + dVar18;
          pdVar3 = (double *)((int)pdVar3 + uVar4);
          pdVar5 = pdVar5 + 2;
          pdVar2 = pdVar2 + 2;
          pdVar6 = pdVar6 + 4;
          iVar9 = iVar9 + -1;
        } while (iVar9 != 0);
      }
    }
    else if (((uint)pdVar3 & 0x1f) == 0) {
      iVar9 = 4;
      pdVar6 = pdVar6 + 0x10;
      do {
        dataCacheBlockClearToZero(pdVar3);
        dVar10 = *(double *)((int)pdVar5 + 2);
        dVar13 = *(double *)((int)pdVar2 + 2);
        dVar11 = *(double *)((int)pdVar5 + 4);
        dVar14 = *(double *)((int)pdVar2 + 4);
        dVar12 = *(double *)((int)pdVar5 + 6);
        dVar16 = *(double *)((int)pdVar2 + 6);
        *pdVar3 = *pdVar5 + *pdVar2 + dVar1;
        *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1;
        *(double *)((int)pdVar3 + 4) = dVar11 + dVar14 + dVar1;
        *(double *)((int)pdVar3 + 6) = dVar12 + dVar16 + dVar1;
        pdVar3 = (double *)((int)pdVar3 + uVar4);
        dataCacheBlockClearToZero(pdVar3);
        dVar10 = *(double *)((int)pdVar5 + 10);
        dVar13 = *(double *)((int)pdVar2 + 10);
        dVar11 = *(double *)((int)pdVar5 + 0xc);
        dVar14 = *(double *)((int)pdVar2 + 0xc);
        dVar12 = *(double *)((int)pdVar5 + 0xe);
        dVar16 = *(double *)((int)pdVar2 + 0xe);
        *pdVar3 = pdVar5[1] + pdVar2[1] + dVar1;
        *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1;
        *(double *)((int)pdVar3 + 4) = dVar11 + dVar14 + dVar1;
        *(double *)((int)pdVar3 + 6) = dVar12 + dVar16 + dVar1;
        pdVar3 = (double *)((int)pdVar3 + uVar4);
        pdVar5 = pdVar5 + 2;
        pdVar2 = pdVar2 + 2;
        iVar9 = iVar9 + -1;
      } while (iVar9 != 0);
    }
    else {
      iVar9 = 4;
      pdVar6 = pdVar6 + 0x10;
      do {
        dVar10 = *(double *)((int)pdVar5 + 2);
        dVar13 = *(double *)((int)pdVar2 + 2);
        dVar11 = *(double *)((int)pdVar5 + 4);
        dVar14 = *(double *)((int)pdVar2 + 4);
        dVar12 = *(double *)((int)pdVar5 + 6);
        dVar16 = *(double *)((int)pdVar2 + 6);
        *pdVar3 = *pdVar5 + *pdVar2 + dVar1;
        *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1;
        *(double *)((int)pdVar3 + 4) = dVar11 + dVar14 + dVar1;
        *(double *)((int)pdVar3 + 6) = dVar12 + dVar16 + dVar1;
        pdVar3 = (double *)((int)pdVar3 + uVar4);
        dVar10 = *(double *)((int)pdVar5 + 10);
        dVar13 = *(double *)((int)pdVar2 + 10);
        dVar11 = *(double *)((int)pdVar5 + 0xc);
        dVar14 = *(double *)((int)pdVar2 + 0xc);
        dVar12 = *(double *)((int)pdVar5 + 0xe);
        dVar16 = *(double *)((int)pdVar2 + 0xe);
        *pdVar3 = pdVar5[1] + pdVar2[1] + dVar1;
        *(double *)((int)pdVar3 + 2) = dVar10 + dVar13 + dVar1;
        *(double *)((int)pdVar3 + 4) = dVar11 + dVar14 + dVar1;
        *(double *)((int)pdVar3 + 6) = dVar12 + dVar16 + dVar1;
        pdVar3 = (double *)((int)pdVar3 + uVar4);
        pdVar5 = pdVar5 + 2;
        pdVar2 = pdVar2 + 2;
        iVar9 = iVar9 + -1;
      } while (iVar9 != 0);
    }
    iVar8 = iVar8 + 1;
    param_3 = param_3 << 1;
  } while (iVar8 < 6);
  return;
}
