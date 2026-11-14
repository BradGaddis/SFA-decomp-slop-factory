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
extern u32 DAT_80380c64;
extern u32 DAT_80381464;
extern u32 DAT_80381880;
extern u32 lbl_8021BFC8;
extern u32 lbl_80380860;
void fn_801E7320(undefined4 * __restrict param_1, int * __restrict param_2) {
    undefined4 *self = param_1;
  ushort uVar1;
  uint uVar2;
  int iVar3;
  int __attribute__((aligned(16))) iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  double *pdVar9;
  uint uVar10;
  ushort *puVar11;
  ushort *puVar12;
  ushort *puVar13;
  ushort *puVar14;
  int iVar15;
  uint uVar16;
  ushort *puVar17;
  ushort *puVar18;
  uint *puVar19;
  double *pdVar20;
  int iVar21;
  undefined4 in_spr394;
  double dVar22;
  double dVar23;
  double dVar24;
  
  dVar22 = (double)lbl_8021BFC8;
  uVar7 = self[3];
  uVar6 = param_2[6];
  iVar3 = ((int)uVar7 >> 2) + (uint)((int)uVar7 < 0 && (uVar7 & 3) != 0);
  pdVar9 = (double *)*param_2;
  uVar5 = param_2[3] - uVar7;
  iVar4 = ((int)uVar5 >> 2) + (uint)((int)uVar5 < 0 && (uVar5 & 3) != 0);
  puVar14 = (ushort *)self[1];
  puVar13 = (ushort *)self[2];
  uVar7 = uVar7 >> 2;
  puVar19 = (uint *)*self;
  uVar5 = (uint)self[4] >> 1;
  pdVar20 = pdVar9 + 4;
  lbl_80380860 = in_spr394;
  for (iVar15 = 0; iVar15 < (int)(((int)uVar6 >> 2) + (uint)((int)uVar6 < 0 && (uVar6 & 3) != 0));
      iVar15 = iVar15 + 1) {
    puVar11 = puVar13 + uVar5;
    puVar12 = puVar14 + uVar5;
    puVar17 = puVar13;
    puVar18 = puVar14;
    iVar21 = iVar3;
    if ((0 < iVar3) != 0) {
      do {
        uVar1 = *puVar18;
        dataCacheBlockClearToZero(pdVar9);
        dataCacheBlockClearToZero(pdVar20);
        uVar10 = *puVar17 >> 6 & 0x3fc;
        uVar8 = uVar1 >> 6 & 0x3fc;
        uVar2 = *puVar17 & 0xff;
        dVar24 = (double)*(float *)((int)&DAT_80381880 + (*puVar19 >> 0x16 & 0x3fc)) +
                 (double)*(float *)((int)&uVar10 + DAT_80380c64) +
                 (double)*(float *)((int)&DAT_80381464 + uVar8);
        dVar23 = (double)*(float *)((int)&DAT_80381880 + (*puVar19 >> 6 & 0x3fc)) +
                 (double)(float)(&DAT_80380c64)[uVar2] +
                 (double)(float)(&DAT_80381464)[uVar1 & ~0xFFFFFF00];
        *pdVar9 = dVar22;
        *(double *)((int)pdVar9 + 2) = dVar22;
        *(double *)((int)pdVar9 + 4) = dVar22;
        *(double *)((int)pdVar9 + 6) = dVar22;
        *pdVar20 = dVar24;
        *(double *)((int)pdVar20 + 2) = dVar24;
        *(double *)((int)pdVar20 + 4) = dVar23;
        *(double *)((int)pdVar20 + 6) = dVar23;
        dVar24 = (double)*(float *)((int)&DAT_80381880 + (puVar19[uVar7] >> 0x16 & 0x3fc)) +
                 (double)*(float *)((int)&DAT_80380c64 + uVar10) +
                 (double)*(float *)((int)&DAT_80381464 + uVar8);
        dVar23 = (double)(float)(&DAT_80381880)[puVar19[uVar7] >> 8 & 0xff] +
                 (double)(float)(&DAT_80380c64)[uVar2] +
                 (double)(float)(&DAT_80381464)[uVar1 & ~0xFFFFFF00];
        pdVar9[1] = dVar22;
        *(double *)((int)pdVar9 + 10) = dVar22;
        *(double *)((int)pdVar9 + 0xc) = dVar22;
        *(double *)((int)pdVar9 + 0xe) = dVar22;
        pdVar20[1] = dVar24;
        *(double *)((int)pdVar20 + 10) = dVar24;
        *(double *)((int)pdVar20 + 0xc) = dVar23;
        *(double *)((int)pdVar20 + 0xe) = dVar23;
        puVar19 = puVar19 + uVar7 * 2;
        uVar10 = *puVar12 >> 6 & 0x3fc;
        uVar2 = *puVar12 & ~0xFFFFFF00;
        uVar16 = *puVar11 >> 6 & 0x3fc;
        uVar8 = *puVar11 & ~0xFFFFFF00;
        dVar24 = (double)*(float *)((int)&DAT_80381880 + (*puVar19 >> 0x16 & 0x3fc)) +
                 (double)*(float *)((int)&DAT_80380c64 + uVar16) +
                 (double)*(float *)((int)&DAT_80381464 + uVar10);
        dVar23 = (double)*(float *)((int)&DAT_80381880 + (*puVar19 >> 6 & 0x3fc)) +
                 (double)(float)(&DAT_80380c64)[uVar8] + (double)(float)(&DAT_80381464)[uVar2];
        pdVar9[2] = dVar22;
        *(double *)((int)pdVar9 + 0x12) = dVar22;
        *(double *)((int)pdVar9 + 0x14) = dVar22;
        *(double *)((int)pdVar9 + 0x16) = dVar22;
        pdVar20[2] = dVar24;
        *(double *)((int)pdVar20 + 0x12) = dVar24;
        *(double *)((int)pdVar20 + 0x14) = dVar23;
        *(double *)((int)pdVar20 + 0x16) = dVar23;
        dVar24 = (double)*(float *)((int)&DAT_80381880 + (puVar19[uVar7] >> 0x16 & 0x3fc)) +
                 (double)*(float *)((int)&DAT_80380c64 + uVar16) +
                 (double)*(float *)((int)&DAT_80381464 + uVar10);
        dVar23 = (double)*(float *)((int)&DAT_80381880 + (puVar19[uVar7] >> 6 & 0x3fc)) +
                 (double)(float)(&DAT_80380c64)[uVar8] + (double)(float)(&DAT_80381464)[uVar2];
        pdVar9[3] = dVar22;
        *(double *)((int)pdVar9 + 0x1a) = dVar22;
        *(double *)((int)pdVar9 + 0x1c) = dVar22;
        *(double *)((int)pdVar9 + 0x1e) = dVar22;
        pdVar20[3] = dVar24;
        *(double *)((int)pdVar20 + 0x1a) = dVar24;
        *(double *)((int)pdVar20 + 0x1c) = dVar23;
        *(double *)((int)pdVar20 + 0x1e) = dVar23;
        puVar19 = puVar19 + uVar7 * -2 + 1;
        pdVar9 = pdVar9 + 8;
        pdVar20 = pdVar20 + 8;
        puVar18 = puVar18 + 1;
        puVar12 = puVar12 + 1;
        puVar17 = puVar17 + 1;
        puVar11 = puVar11 + 1;
        iVar21 = iVar21 + -1;
      } while (iVar21 != 0);
    }
    puVar19 = puVar19 + uVar7 * 3;
    puVar14 = puVar14 + uVar5 * 2;
    puVar13 = puVar13 + uVar5 * 2;
    pdVar9 = pdVar9 + iVar4 * 8;
    pdVar20 = pdVar20 + iVar4 * 8;
  }
  return;
}
