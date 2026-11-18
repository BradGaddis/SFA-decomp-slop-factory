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
extern s32 LAB_8015e5e0;
extern u8 lbl_8038AB58;
extern u8 lbl_8038AB5C;
extern u8 lbl_8038AB68;
double fn_8015E350(float *param_1,int *param_2)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  int iVar4;
  int __attribute__((aligned(16))) iVar5;
  int *piVar6;
  float *pfVar7;
  int iVar8;
  int iVar9;
  float *pfVar10;
  int *piVar11;
  int iVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  float *pfVar16;
  int iVar17;
  int iVar18;
  uint uVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  float local_38[3];
  
  dVar21 = (double)*(float *)(&lbl_8038AB5C);
  pfVar10 = local_38;
  fVar2 = *(float *)(&lbl_8038AB58);
  iVar12 = 0;
  iVar18 = 4;
  piVar6 = param_2;
  pfVar7 = param_1;
  while( true ) {
    *piVar6 = iVar12;
    dVar20 = (double)*pfVar7;
    if (dVar20 < dVar21) {
      dVar20 = -dVar20;
    }
    dVar22 = (double)*(float *)(&lbl_8038AB5C);
    if ((double)*(float *)(&lbl_8038AB5C) < dVar20) {
      dVar22 = dVar20;
    }
    dVar20 = (double)pfVar7[1];
    if (dVar20 < dVar21) {
      dVar20 = -dVar20;
    }
    if (dVar20 > dVar22) {
      dVar22 = dVar20;
    }
    dVar20 = (double)pfVar7[2];
    if (dVar20 < dVar21) {
      dVar20 = -dVar20;
    }
    if (dVar20 > dVar22) {
      dVar22 = dVar20;
    }
    dVar20 = (double)pfVar7[3];
    if (dVar21 > dVar20) {
      dVar20 = -dVar20;
    }
    if (dVar22 < dVar20) {
      dVar22 = dVar20;
    }
    iVar5 = 4;
    if (dVar21 == dVar22) break;
    piVar6 = piVar6 + 1;
    pfVar7 = pfVar7 + 4;
    iVar12 = iVar12 + 1;
    *pfVar10 = (float)((double)fVar2 / dVar22);
    pfVar10 = pfVar10 + 1;
    iVar18 = iVar18 + -1;
    if (iVar18 == 0) {
      iVar18 = 0;
      dVar21 = (double)*(float *)(&lbl_8038AB58);
      fVar2 = *(float *)(&lbl_8038AB5C);
      iVar17 = 0;
      iVar12 = 0;
      piVar6 = param_2;
      pfVar7 = param_1;
      do {
        iVar8 = 4 - iVar12;
        piVar11 = (int *)((int)param_2 + iVar18);
        fVar3 = *(float *)(&lbl_8038AB68);
        iVar13 = iVar12;
        if (iVar12 < 4) {
          do {
            dVar20 = (double)pfVar7[*piVar11 * 4];
            if (dVar20 < (double)fVar2) {
              dVar20 = -dVar20;
            }
            if (fVar3 < (float)((double)local_38[*piVar11] * dVar20)) {
              iVar5 = iVar13;
              fVar3 = (float)((double)local_38[*piVar11] * dVar20);
            }
            piVar11 = piVar11 + 1;
            iVar13 = iVar13 + 1;
            iVar8 = iVar8 + -1;
          } while (iVar8 != 0);
        }
        iVar13 = param_2[iVar5];
        if (iVar5 != iVar12) {
          dVar21 = -dVar21;
          param_2[iVar5] = *piVar6;
          *piVar6 = iVar13;
        }
        dVar20 = (double)*(float *)((int)iVar17 + param_1 + iVar13 * 0x10);
        dVar21 = (double)(float)(dVar21 * dVar20);
        if ((double)fVar2 == dVar20) {
          return dVar21;
        }
        iVar8 = iVar12 + 1;
        piVar11 = param_2 + iVar8;
        for (; iVar8 < 4; iVar8 = iVar8 + 1) {
          iVar9 = *piVar11;
          iVar5 = iVar12 + 1;
          iVar4 = iVar9 * 0x10;
          pfVar10 = param_1 + iVar13 * 4 + iVar5;
          uVar14 = 4 - iVar5;
          pfVar16 = param_1 + iVar9 * 4 + iVar5;
          pfVar7[iVar9 * 4] = (float)((double)pfVar7[iVar9 * 4] / dVar20);
          if (iVar5 < 4) {
            uVar19 = uVar14 >> 3;
            uVar15 = uVar14;
            if (uVar19 == 0) goto LAB_8015e5e0;
            do {
              *pfVar16 = -(*(float *)((int)param_1 + iVar17 + iVar4) * *pfVar10 - *pfVar16);
              pfVar16[1] = -(*(float *)((int)param_1 + iVar17 + iVar4) * pfVar10[1] - pfVar16[1]);
              pfVar16[2] = -(*(float *)((int)param_1 + iVar17 + iVar4) * pfVar10[2] - pfVar16[2]);
              pfVar16[3] = -(*(float *)((int)param_1 + iVar17 + iVar4) * pfVar10[3] - pfVar16[3]);
              pfVar16[4] = -(*(float *)((int)param_1 + iVar17 + iVar4) * pfVar10[4] - pfVar16[4]);
              pfVar16[5] = -(*(float *)((int)param_1 + iVar17 + iVar4) * pfVar10[5] - pfVar16[1]);
              pfVar16[6] = -(*(float *)((int)param_1 + iVar17 + iVar4) * pfVar10[6] - pfVar16[6]);
              pfVar1 = pfVar10 + 7;
              pfVar10 = pfVar10 + 8;
              pfVar16[7] = -(*(float *)((int)param_1 + iVar17 + iVar4) * *pfVar1 - pfVar16[7]);
              pfVar16 = pfVar16 + 8;
              uVar19 = uVar19 - 1;
            } while (uVar19 != 0);
            for (uVar15 = uVar14 & 7; uVar15 != 0; uVar15 = uVar15 - 1) {
LAB_8015e5e0:
              fVar3 = *pfVar10;
              pfVar10 = pfVar10 + 1;
              *pfVar16 = -(*(float *)((int)param_1 + iVar17 + iVar4) * fVar3 - *pfVar16);
              pfVar16 = pfVar16 + 1;
            }
            iVar5 = iVar5 + uVar14;
          }
          piVar11 = piVar11 + 1;
        }
        iVar12 = iVar12 + 1;
        piVar6 = piVar6 + 1;
        iVar17 = iVar17 + 4;
        iVar18 = iVar18 + 4;
        pfVar7 = pfVar7 + 1;
      } while (iVar12 < 4);
      return dVar21;
    }
  }
  return dVar21;
}
