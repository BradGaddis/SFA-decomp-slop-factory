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
extern u32 lbl_80380860;
void fn_801E6D58(int * __restrict param_1, int * __restrict param_2, int param_3) {
    int *self = param_1;
  float fVar1;
  float fVar2;
  float fVar3;
  ushort uVar4;
  ushort uVar5;
  int iVar6;
  uint uVar7;
  double *pdVar8;
  uint *puVar9;
  uint uVar10;
  ushort *puVar11;
  ushort *puVar12;
  int iVar13;
  ushort *puVar14;
  ushort *puVar15;
  int iVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  double *pdVar20;
  int iVar21;
  uint uVar22;
  int iVar23;
  ushort *puVar24;
  ushort *puVar25;
  int iVar26;
  int iVar27;
  undefined4 in_spr394;
  double dVar28;
  double dVar29;
  double dVar30;
  int local_140;
  
  iVar16 = param_3 + 0x1000;
  iVar26 = param_3 + 0x2000;
  uVar18 = self[3];
  uVar10 = param_2[2];
  pdVar20 = (double *)*param_2;
  iVar6 = ((int)uVar18 >> 2) + (uint)((int)uVar18 < 0 && (uVar18 & 3) != 0);
  iVar13 = ((int)uVar7 >> 2) + (uint)((int)uVar7 < 0 && (uVar7 & 3) != 0);
   uVar7 = param_2[3] - uVar18;
  puVar14 = (ushort *)self[1];
  puVar15 = (ushort *)self[2];
  uVar18 = uVar18 >> 2;
  puVar9 = (uint *)*self;
  uVar7 = (uint)self[4] >> 1;
  pdVar8 = pdVar20 + 4;
  lbl_80380860 = in_spr394;
  for (local_140 = 0;
      local_140 < (int)(((int)uVar10 >> 2) + (uint)((int)uVar10 < 0 && (uVar10 & 3) != 0));
      local_140 = local_140 + 1) {
    puVar24 = puVar15 + uVar7;
    puVar25 = puVar14 + uVar7;
    puVar11 = puVar14;
    puVar12 = puVar15;
    *((s32 *) &iVar27) = iVar6;
    if ((0 < iVar6) != 0) {
      do {
        uVar19 = *puVar9;
        uVar4 = *puVar11;
        dataCacheBlockClearToZero(pdVar20);
        dataCacheBlockClearToZero(pdVar8);
        iVar21 = iVar26 + (*puVar12 >> 4 & 0xff0);
        uVar17 = uVar19 >> 0x14 & 0xff0;
        uVar22 = uVar19 >> 4 & 0xff0;
        iVar23 = iVar26 + (*puVar12 & 0xff) * 0x10;
        dVar30 = (double)*(float *)(iVar16 + (uVar4 & 0xff) * 0x10 + 8);
        dVar29 = (double)*(float *)(param_3 + uVar17 + 4) +
                 (double)*(float *)(iVar21 + 8) +
                 (double)*(float *)(iVar16 + (uVar4 >> 4 & 0xff0) + 8);
        fVar1 = *(float *)(param_3 + (uVar19 >> 0xc & 0xff0));
        fVar2 = *(float *)(param_3 + uVar22);
        fVar3 = *(float *)(param_3 + (uVar19 & ~0xFFFFFF00) * 0x10);
        dVar28 = (double)*(float *)(param_3 + uVar22 + 4) + (double)*(float *)(iVar23 + 8) + dVar30;
        *pdVar20 = (double)*(float *)(param_3 + uVar17);
        *(double *)((int)pdVar20 + 2) = (double)fVar1;
        *(double *)((int)pdVar20 + 4) = (double)fVar2;
        *(double *)((int)pdVar20 + 6) = (double)fVar3;
        *pdVar8 = dVar29;
        *(double *)((int)pdVar8 + 2) = dVar29;
        *(double *)((int)pdVar8 + 4) = dVar28;
        *(double *)((int)pdVar8 + 6) = dVar28;
        uVar17 = puVar9[uVar18];
        uVar19 = uVar17 >> 0x14 & 0xff0;
        uVar22 = uVar17 >> 4 & 0xff0;
        fVar1 = *(float *)(param_3 + (uVar17 >> 0x10 & 0xff) * 0x10);
        fVar2 = *(float *)(param_3 + uVar22);
        fVar3 = *(float *)(param_3 + (uVar17 & 0xff) * 0x10);
        dVar29 = (double)*(float *)(param_3 + uVar19 + 4) +
                 (double)*(float *)(iVar21 + 8) +
                 (double)*(float *)(iVar16 + (uint)(uVar4 >> 8) * 0x10 + 8);
        dVar28 = (double)*(float *)(param_3 + uVar22 + 4) + (double)*(float *)(iVar23 + 8) + dVar30;
        pdVar20[1] = (double)*(float *)(param_3 + uVar19);
        *(double *)((int)pdVar20 + 10) = (double)fVar1;
        *(double *)((int)pdVar20 + 0xc) = (double)fVar2;
        *(double *)((int)pdVar20 + 0xe) = (double)fVar3;
        pdVar8[1] = dVar29;
        *(double *)((int)pdVar8 + 10) = dVar29;
        *(double *)((int)pdVar8 + 0xc) = dVar28;
        *(double *)((int)pdVar8 + 0xe) = dVar28;
        puVar9 = puVar9 + uVar18 * 2;
        uVar17 = *puVar9;
        uVar4 = *puVar25;
        uVar22 = uVar17 >> 0x14 & 0xff0;
        uVar5 = *puVar24;
        uVar19 = uVar17 >> 4 & 0xff0;
        iVar21 = iVar26 + (uVar5 >> 4 & 0xff0);
        dVar30 = (double)*(float *)(iVar16 + (uVar4 >> 4 & 0xff0) + 8);
  fVar2 = *(float *)(param_3 + uVar19);
         fVar1 = *(float *)(param_3 + (uVar17 >> 0xc & 0xff0));
        dVar29 = (double)*(float *)(param_3 + uVar22 + 4) + (double)*(float *)(iVar21 + 8) + dVar30;
        fVar3 = *(float *)(param_3 + (uVar17 & 0xff) * 0x10);
        dVar28 = (double)*(float *)(param_3 + uVar19 + 4) +
                 (double)*(float *)(iVar26 + (uVar5 & ~0xFFFFFF00) * 0x10 + 8) +
                 (double)*(float *)(iVar16 + (uVar4 & 0xff) * 0x10 + 8);
        pdVar20[2] = (double)*(float *)(param_3 + uVar22);
        *(double *)((int)pdVar20 + 0x12) = (double)fVar1;
        *(double *)((int)pdVar20 + 0x14) = (double)fVar2;
        *(double *)((int)pdVar20 + 0x16) = (double)fVar3;
        pdVar8[2] = dVar29;
        *(double *)((int)pdVar8 + 0x12) = dVar29;
        *(double *)((int)pdVar8 + 0x14) = dVar28;
        *(double *)((int)pdVar8 + 0x16) = dVar28;
        uVar17 = puVar9[uVar18];
        uVar22 = uVar17 >> 0x14 & 0xff0;
        uVar19 = uVar17 >> 4 & 0xff0;
        fVar1 = *(float *)(param_3 + (uVar17 >> 0xc & 0xff0));
        fVar2 = *(float *)(param_3 + uVar19);
        dVar29 = (double)*(float *)(param_3 + uVar22 + 4) + (double)*(float *)(iVar21 + 8) + dVar30;
        fVar3 = *(float *)(param_3 + (uVar17 & 0xff) * 0x10);
        dVar28 = (double)*(float *)(param_3 + uVar19 + 4) +
                 (double)*(float *)(iVar26 + (uVar5 & 0xff) * 0x10 + 8) +
                 (double)*(float *)(iVar16 + (uVar4 & 0xff) * 0x10 + 8);
        pdVar20[3] = (double)*(float *)(param_3 + uVar22);
        *(double *)((int)pdVar20 + 0x1a) = (double)fVar1;
        *(double *)((int)pdVar20 + 0x1c) = (double)fVar2;
        *(double *)((int)pdVar20 + 0x1e) = (double)fVar3;
        pdVar8[3] = dVar29;
        *(double *)((int)pdVar8 + 0x1a) = dVar29;
        *(double *)((int)pdVar8 + 0x1c) = dVar28;
        *(double *)((int)pdVar8 + 0x1e) = dVar28;
        pdVar8 = pdVar8 + 8;
        puVar9 = puVar9 + uVar18 * -2 + 1;
        puVar11 = puVar11 + 1;
        puVar25 = puVar25 + 1;
        puVar12 = puVar12 + 1;
        puVar24 = puVar24 + 1;
        pdVar20 = pdVar20 + 8;
        iVar27 = iVar27 + -1;
      } while (iVar27 != 0);
    }
    puVar9 = puVar9 + uVar18 * 3;
    puVar14 = puVar14 + uVar7 * 2;
    puVar15 = puVar15 + uVar7 * 2;
    pdVar20 = pdVar20 + iVar13 * 8;
    pdVar8 = pdVar8 + iVar13 * 8;
  }
  return;
}
