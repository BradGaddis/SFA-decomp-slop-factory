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
extern u32 lbl_80217B48;
int fn_801A59B4(ushort * __restrict param_1, int param_2, undefined2 * __restrict param_3, short * __restrict param_4, undefined2 * __restrict param_5, short * __restrict param_6, short param_7, short param_8, ushort * __restrict param_9, short param_10, short param_11) {
    ushort *self = param_1;
  char cVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  ushort *puVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  int iVar16;
  int iVar17;
  
  iVar7 = (int)param_8;
  iVar6 = (int)param_7;
  iVar13 = 0;
  iVar14 = (int)*param_4;
  iVar8 = (int)param_4[1];
  iVar15 = (int)*param_6;
  iVar16 = (int)param_6[1];
  while( true ) {
    if (param_2 / 2 <= iVar13) {
      *param_4 = (short)iVar14;
      param_4[1] = (short)iVar8;
      *param_6 = (short)iVar15;
      param_6[1] = (short)iVar16;
      return param_2;
    }
    uVar3 = *self;
    if (((int)(short)uVar3 & 0x8000U) != 0) break;
    uVar4 = *param_9;
    *param_9 = param_11 + uVar4 * param_10;
    iVar12 = (int)(short)(((uVar3 ^ uVar4) & 0x1fff) + 1);
    *param_9 = *param_9 & 0x7fff;
    uVar3 = self[9];
    if (((int)(short)uVar3 & 0x8000U) != 0) {
      return iVar13 << 1;
    }
    uVar4 = *param_9;
    *param_9 = uVar4 + param_11 * param_10;
    iVar11 = (int)(short)(((uVar3 ^ uVar4) & 0x1fff) + 1);
    *param_9 = *param_9 & 0x7fff;
    iVar17 = 0x10;
    puVar5 = self + 1;
    do {
      self = puVar5;
      cVar1 = *(char *)self;
      cVar2 = *(char *)(self + 9);
      iVar8 = ((int)cVar1 >> 4) * iVar12 + (iVar6 * iVar14 + iVar7 * iVar8 >> 0xc);
      if ((0x7fff < iVar8) || (iVar8 < -0x8000)) {
        if (iVar8 < -0x8000) {
          iVar8 = -0x8000;
        }
        else if (0x7fff < iVar8) {
          iVar8 = 0x7fff;
        }
      }
      iVar16 = ((int)cVar2 >> 4) * iVar11 + (iVar6 * iVar15 + iVar7 * iVar16 >> 0xc);
      if ((0x7fff < iVar16) || (iVar16 < -0x8000)) {
        if (iVar16 < -0x8000) {
          iVar16 = -0x8000;
        }
        else if (0x7fff < iVar16) {
          iVar16 = 0x7fff;
        }
      }
      iVar9 = (iVar16 + iVar8) * 7;
      iVar9 = iVar9 / 10 + (iVar9 >> 0x1f);
      iVar9 = iVar9 - (iVar9 >> 0x1f);
      if ((0x7fff < iVar9) || (iVar9 < -0x8000)) {
        if (iVar9 < -0x8000) {
          iVar9 = -0x8000;
        }
        else if (0x7fff < iVar9) {
          iVar9 = 0x7fff;
        }
      }
      *param_5 = (short)iVar9;
      iVar10 = *(int *)(&lbl_80217B48 + ((int)cVar1 & 0xfU) * 4);
      *param_3 = (short)iVar9;
      iVar14 = iVar10 * iVar12 + (iVar6 * iVar8 + iVar7 * iVar14 >> 0xc);
      if ((0x7fff < iVar14) || (iVar14 < -0x8000)) {
        if (iVar14 < -0x8000) {
          iVar14 = -0x8000;
        }
        else if (0x7fff < iVar14) {
          iVar14 = 0x7fff;
        }
      }
      iVar15 = *(int *)(&lbl_80217B48 + ((int)cVar2 & 0xfU) * 4) * iVar11 +
               (iVar6 * iVar16 + iVar7 * iVar15 >> 0xc);
      if ((0x7fff < iVar15) || (iVar15 < -0x8000)) {
        if (iVar15 < -0x8000) {
          iVar15 = -0x8000;
        }
        else if (0x7fff < iVar15) {
          iVar15 = 0x7fff;
        }
      }
      iVar9 = (iVar14 + iVar15) * 7;
      iVar9 = iVar9 / 10 + (iVar9 >> 0x1f);
      iVar9 = iVar9 - (iVar9 >> 0x1f);
      if ((0x7fff < iVar9) || (iVar9 < -0x8000)) {
        if (iVar9 < -0x8000) {
          iVar9 = -0x8000;
        }
        else if (0x7fff < iVar9) {
          iVar9 = 0x7fff;
        }
      }
      param_5[1] = (short)iVar9;
      param_5 = param_5 + 2;
      param_3[1] = (short)iVar9;
      param_3 = param_3 + 2;
      iVar17 = iVar17 + -1;
      puVar5 = (ushort *)((int)self + 1);
    } while (iVar17 != 0);
    self = (ushort *)((int)self + 0x13);
    iVar13 = iVar13 + 1;
  }
  return iVar13 << 1;
}
