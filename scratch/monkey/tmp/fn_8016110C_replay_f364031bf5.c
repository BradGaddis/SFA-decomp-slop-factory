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

extern f32 lbl_8038AC48;
extern f32 lbl_8038AC4C;
extern u32 DCFlushRange();
extern u32 fn_8015FFD4();
extern u32 fn_80160030();
extern u32 memcpy();
void fn_8016110C(int param_1)

{
  float *pfVar1;
  float fVar2;
  float fVar3;
  u16 uVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  int unaff_r2;
  int iVar10;
  float *pfVar11;
  u8 *__src;
  float *pfVar12;
  int iVar13;
  short *psVar14;
  float *pfVar15;
  u32 uVar16;
  u32 uVar17;
  short *psVar18;
  u8 *puVar19;
  float *pfVar20;
  u32 uVar21;
  float *pfVar22;
  float *pfVar23;
  u32 uVar24;
  int iVar25;
  u8 local_1e8;
  u16 uStack_1e4;
  u16 uStack_1e0;
  u16 uStack_1dc;
  u16 uStack_1d8;
  u16 uStack_1d4;
  u16 uStack_1d0;
  u8 uStack_1cc;
  u16 uStack_1c8;
  u16 uStack_1c4;
  u16 uStack_1c0;
  u16 uStack_1bc;
  u16 uStack_1b8;
  u16 uStack_1b4;
  u8 uStack_1b0;
  u8 uStack_1ac;
  u16 uStack_1a8;
  u16 uStack_1a4;
  u16 uStack_1a0;
  u16 uStack_19c;
  u16 uStack_198;
  u16 uStack_194;
  u16 uStack_190;
  u16 uStack_18c;
  u16 uStack_188;
  u16 uStack_184;
  u16 uStack_180;
  u16 local_17c;
  
  iVar10 = *(int *)(param_1 + 0x24);
  if (iVar10 != 0) {
    iVar13 = *(int *)(iVar10 + 0x210);
    psVar14 = *(short **)(iVar10 + 0x218);
    pfVar11 = *(float **)(param_1 + 0x60);
    fVar2 = lbl_8038AC48;
    for (iVar10 = (u32)*(u16 *)(param_1 + 100) * 3; iVar10 != 0; iVar10 = iVar10 + -1) {
      if (fVar2 < ABS(*pfVar11)) {
        fVar2 = ABS(*pfVar11);
      }
      pfVar11 = pfVar11 + 1;
    }
    if (fVar2 < lbl_8038AC4C) {
      fVar2 = lbl_8038AC48;
      *(u8 *)(*(int *)(param_1 + 0x24) + 10) = 1;
      iVar10 = 0;
      *(u8 *)(param_1 + 0x18) = 0;
      for (uVar16 = (u32)*(u16 *)(param_1 + 100); uVar16 != 0; uVar16 = uVar16 - iVar25) {
        if (fVar2 == *(float *)(iVar13 + 4)) {
          iVar25 = 1;
          iVar9 = iVar13;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            psVar18 = psVar18 + 4;
            if (((0xfe < iVar25) || (lbl_8038AC48 != *(float *)(iVar9 + 0x14))) ||
               (*psVar18 != *psVar14)) break;
            iVar25 = iVar25 + 1;
            iVar9 = iVar9 + 0x10;
          }
          iVar10 = iVar10 + 3;
        }
        else if (fVar2 == *(float *)(iVar13 + 8)) {
          iVar25 = 1;
          iVar9 = iVar13;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            if (((0xfe < iVar25) || (lbl_8038AC48 == *(float *)(iVar9 + 0x14))) ||
               ((lbl_8038AC48 != *(float *)(iVar9 + 0x18) ||
                ((psVar18[4] != *psVar14 || (psVar18[5] != psVar14[1])))))) break;
            iVar25 = iVar25 + 1;
            iVar9 = iVar9 + 0x10;
            psVar18 = psVar18 + 4;
          }
          iVar10 = iVar25 * 2 + iVar10 + 4;
        }
        else if (fVar2 == *(float *)(iVar13 + 0xc)) {
          iVar25 = 1;
          fVar3 = lbl_8038AC48;
          iVar9 = iVar13;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            if (((((0xfe < iVar25) || (fVar3 == *(float *)(iVar9 + 0x14))) ||
                 (fVar3 == *(float *)(iVar9 + 0x18))) ||
                ((fVar3 != *(float *)(iVar9 + 0x1c) || (psVar18[4] != *psVar14)))) ||
               ((psVar18[5] != psVar14[1] || (psVar18[6] != psVar14[2])))) break;
            iVar25 = iVar25 + 1;
            iVar9 = iVar9 + 0x10;
            psVar18 = psVar18 + 4;
          }
          iVar9 = 2;
          if (iVar25 != 1) {
            iVar9 = iVar25;
          }
          iVar10 = iVar9 * 3 + iVar10 + 5;
        }
        else {
          iVar25 = 1;
          fVar3 = lbl_8038AC48;
          iVar9 = iVar13;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            if ((((0xfe < iVar25) || (fVar3 == *(float *)(iVar9 + 0x14))) ||
                (fVar3 == *(float *)(iVar9 + 0x18))) ||
               (((fVar3 == *(float *)(iVar9 + 0x1c) || (psVar18[4] != *psVar14)) ||
                ((psVar18[5] != psVar14[1] ||
                 ((psVar18[6] != psVar14[2] || (psVar18[7] != psVar14[3])))))))) break;
            iVar25 = iVar25 + 1;
            iVar9 = iVar9 + 0x10;
            psVar18 = psVar18 + 4;
          }
          iVar9 = 2;
          if (iVar25 != 1) {
            iVar9 = iVar25;
          }
          iVar10 = iVar9 * 4 + iVar10 + 6;
        }
        psVar14 = psVar14 + iVar25 * 4;
        iVar13 = iVar13 + iVar25 * 0x10;
      }
      uVar4 = *(u16 *)(param_1 + 100);
      __src = (u8 *)fn_8015FFD4(iVar10 + 1);
      pfVar15 = *(float **)(param_1 + 0x60);
      pfVar11 = pfVar15;
      if (*(short *)(param_1 + 0x6c) != 0) {
        pfVar11 = *(float **)(param_1 + 0x68);
      }
      uVar16 = (u32)*(u16 *)(param_1 + 100);
      pfVar12 = *(float **)(*(int *)(param_1 + 0x24) + 0x210);
      psVar14 = *(short **)(*(int *)(param_1 + 0x24) + 0x218);
      fVar2 = lbl_8038AC48;
      puVar19 = __src;
      pfVar20 = pfVar15;
      while (uVar16 != 0) {
        if (fVar2 == pfVar12[1]) {
          sVar5 = *psVar14;
          uVar21 = 1;
          pfVar23 = pfVar12;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            psVar18 = psVar18 + 4;
            if (((0xfe < (int)uVar21) || (lbl_8038AC48 != pfVar23[5])) ||
               (*psVar18 != sVar5)) break;
            uVar21 = uVar21 + 1;
            pfVar23 = pfVar23 + 4;
          }
          *puVar19 = 1;
          puVar19[1] = (char)uVar21;
          puVar19[2] = (char)sVar5;
          puVar19 = puVar19 + 3;
          if (0 < (int)uVar21) {
            uVar24 = uVar21 >> 1;
            uVar17 = uVar21;
            if (uVar24 != 0) {
              do {
                local_17c = (u16)((u64)(double)*pfVar15 >> 0x30);
                *(u16 *)pfVar20 = local_17c;
                uStack_180 = (u16)((u64)(double)pfVar15[1] >> 0x30);
                *(u16 *)((int)pfVar20 + 2) = uStack_180;
                uStack_184 = (u16)((u64)(double)pfVar15[2] >> 0x30);
                *(u16 *)(pfVar20 + 1) = uStack_184;
                uStack_188 = (u16)((u64)(double)*pfVar11 >> 0x30);
                *(u16 *)((int)pfVar20 + 6) = uStack_188;
                uStack_18c = (u16)((u64)(double)pfVar11[1] >> 0x30);
                *(u16 *)(pfVar20 + 2) = uStack_18c;
                uStack_190 = (u16)((u64)(double)pfVar11[2] >> 0x30);
                *(u16 *)((int)pfVar20 + 10) = uStack_190;
                local_17c = (u16)((u64)(double)pfVar15[3] >> 0x30);
                *(u16 *)(pfVar20 + 3) = local_17c;
                uStack_180 = (u16)((u64)(double)pfVar15[4] >> 0x30);
                *(u16 *)((int)pfVar20 + 0xe) = uStack_180;
                uStack_184 = (u16)((u64)(double)pfVar15[5] >> 0x30);
                *(u16 *)(pfVar20 + 4) = uStack_184;
                uStack_188 = (u16)((u64)(double)pfVar11[3] >> 0x30);
                *(u16 *)((int)pfVar20 + 0x12) = uStack_188;
                uStack_18c = (u16)((u64)(double)pfVar11[4] >> 0x30);
                *(u16 *)(pfVar20 + 5) = uStack_18c;
                uStack_190 = (u16)((u64)(double)pfVar11[5] >> 0x30);
                uVar16 = uVar16 - 2;
                pfVar15 = pfVar15 + 6;
                pfVar11 = pfVar11 + 6;
                *(u16 *)((int)pfVar20 + 0x16) = uStack_190;
                pfVar20 = pfVar20 + 6;
                uVar24 = uVar24 - 1;
              } while (uVar24 != 0);
              uVar17 = uVar21 & 1;
              if (uVar17 == 0) goto LAB_80161744;
            }
            do {
              local_17c = (u16)((u64)(double)*pfVar15 >> 0x30);
              *(u16 *)pfVar20 = local_17c;
              uStack_180 = (u16)((u64)(double)pfVar15[1] >> 0x30);
              *(u16 *)((int)pfVar20 + 2) = uStack_180;
              uStack_184 = (u16)((u64)(double)pfVar15[2] >> 0x30);
              *(u16 *)(pfVar20 + 1) = uStack_184;
              uStack_188 = (u16)((u64)(double)*pfVar11 >> 0x30);
              *(u16 *)((int)pfVar20 + 6) = uStack_188;
              uStack_18c = (u16)((u64)(double)pfVar11[1] >> 0x30);
              *(u16 *)(pfVar20 + 2) = uStack_18c;
              uStack_190 = (u16)((u64)(double)pfVar11[2] >> 0x30);
              uVar16 = uVar16 - 1;
              pfVar15 = pfVar15 + 3;
              pfVar11 = pfVar11 + 3;
              *(u16 *)((int)pfVar20 + 10) = uStack_190;
              pfVar20 = pfVar20 + 3;
              uVar17 = uVar17 - 1;
            } while (uVar17 != 0);
          }
LAB_80161744:
          psVar14 = psVar14 + uVar21 * 4;
          pfVar12 = pfVar12 + uVar21 * 4;
        }
        else if (fVar2 == pfVar12[2]) {
          sVar5 = *psVar14;
          sVar6 = psVar14[1];
          iVar13 = 1;
          pfVar23 = pfVar12;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            if (((0xfe < iVar13) || (lbl_8038AC48 == pfVar23[5])) ||
               ((lbl_8038AC48 != pfVar23[6] ||
                ((psVar18[4] != sVar5 || (psVar18[5] != sVar6)))))) break;
            iVar13 = iVar13 + 1;
            pfVar23 = pfVar23 + 4;
            psVar18 = psVar18 + 4;
          }
          *puVar19 = 2;
          puVar19[1] = (char)iVar13;
          puVar19[2] = (char)sVar5;
          puVar19[3] = (char)sVar6;
          puVar19 = puVar19 + 4;
          iVar25 = iVar13;
          if (0 < iVar13) {
            do {
              uStack_194 = (u16)((u64)(double)*pfVar15 >> 0x30);
              *(u16 *)pfVar20 = uStack_194;
              uStack_198 = (u16)((u64)(double)pfVar15[1] >> 0x30);
              *(u16 *)((int)pfVar20 + 2) = uStack_198;
              uStack_19c = (u16)((u64)(double)pfVar15[2] >> 0x30);
              *(u16 *)(pfVar20 + 1) = uStack_19c;
              uStack_1a0 = (u16)((u64)(double)*pfVar11 >> 0x30);
              *(u16 *)((int)pfVar20 + 6) = uStack_1a0;
              uStack_1a4 = (u16)((u64)(double)pfVar11[1] >> 0x30);
              *(u16 *)(pfVar20 + 2) = uStack_1a4;
              uStack_1a8 = (u16)((u64)(double)pfVar11[2] >> 0x30);
              *(u16 *)((int)pfVar20 + 10) = uStack_1a8;
              uStack_1ac = (u8)((u64)(double)*pfVar12 >> 0x38);
              *puVar19 = uStack_1ac;
              pfVar23 = pfVar12 + 1;
              uVar16 = uVar16 - 1;
              pfVar12 = pfVar12 + 4;
              pfVar15 = pfVar15 + 3;
              uStack_1b0 = (u8)((u64)(double)*pfVar23 >> 0x38);
              pfVar20 = pfVar20 + 3;
              pfVar11 = pfVar11 + 3;
              puVar19[1] = uStack_1b0;
              puVar19 = puVar19 + 2;
              iVar25 = iVar25 + -1;
            } while (iVar25 != 0);
          }
          psVar14 = psVar14 + iVar13 * 4;
        }
        else if (fVar2 == pfVar12[3]) {
          sVar5 = *psVar14;
          sVar6 = psVar14[1];
          uVar21 = 1;
          sVar7 = psVar14[2];
          fVar3 = lbl_8038AC48;
          pfVar23 = pfVar12;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            if (((((0xfe < (int)uVar21) || (fVar3 == pfVar23[5])) || (fVar3 == pfVar23[6])) ||
                ((fVar3 != pfVar23[7] || (psVar18[4] != sVar5)))) ||
               ((psVar18[5] != sVar6 || (psVar18[6] != sVar7)))) break;
            uVar21 = uVar21 + 1;
            pfVar23 = pfVar23 + 4;
            psVar18 = psVar18 + 4;
          }
          *puVar19 = 3;
          puVar19[1] = (char)uVar21;
          puVar19[2] = (char)sVar5;
          puVar19[3] = (char)sVar6;
          puVar19[4] = (char)sVar7;
          puVar19 = puVar19 + 5;
          if (0 < (int)uVar21) {
            uVar24 = uVar21 >> 1;
            uVar17 = uVar21;
            if (uVar24 != 0) {
              do {
                uStack_1b4 = (u16)((u64)(double)*pfVar15 >> 0x30);
                *(u16 *)pfVar20 = uStack_1b4;
                uStack_1b8 = (u16)((u64)(double)pfVar15[1] >> 0x30);
                *(u16 *)((int)pfVar20 + 2) = uStack_1b8;
                uStack_1bc = (u16)((u64)(double)pfVar15[2] >> 0x30);
                *(u16 *)(pfVar20 + 1) = uStack_1bc;
                uStack_1c0 = (u16)((u64)(double)*pfVar11 >> 0x30);
                *(u16 *)((int)pfVar20 + 6) = uStack_1c0;
                uStack_1c4 = (u16)((u64)(double)pfVar11[1] >> 0x30);
                *(u16 *)(pfVar20 + 2) = uStack_1c4;
                uStack_1c8 = (u16)((u64)(double)pfVar11[2] >> 0x30);
                *(u16 *)((int)pfVar20 + 10) = uStack_1c8;
                uStack_1b4 = (u16)((u64)(double)pfVar15[3] >> 0x30);
                *(u16 *)(pfVar20 + 3) = uStack_1b4;
                uStack_1b8 = (u16)((u64)(double)pfVar15[4] >> 0x30);
                *(u16 *)((int)pfVar20 + 0xe) = uStack_1b8;
                uStack_1bc = (u16)((u64)(double)pfVar15[5] >> 0x30);
                *(u16 *)(pfVar20 + 4) = uStack_1bc;
                uStack_1c0 = (u16)((u64)(double)pfVar11[3] >> 0x30);
                *(u16 *)((int)pfVar20 + 0x12) = uStack_1c0;
                uStack_1c4 = (u16)((u64)(double)pfVar11[4] >> 0x30);
                *(u16 *)(pfVar20 + 5) = uStack_1c4;
                uStack_1c8 = (u16)((u64)(double)pfVar11[5] >> 0x30);
                uVar16 = uVar16 - 2;
                pfVar15 = pfVar15 + 6;
                pfVar11 = pfVar11 + 6;
                *(u16 *)((int)pfVar20 + 0x16) = uStack_1c8;
                pfVar20 = pfVar20 + 6;
                uVar24 = uVar24 - 1;
              } while (uVar24 != 0);
              uVar17 = uVar21 & 1;
              if (uVar17 == 0) goto LAB_80161b20;
            }
            do {
              uStack_1b4 = (u16)((u64)(double)*pfVar15 >> 0x30);
              *(u16 *)pfVar20 = uStack_1b4;
              uStack_1b8 = (u16)((u64)(double)pfVar15[1] >> 0x30);
              *(u16 *)((int)pfVar20 + 2) = uStack_1b8;
              uStack_1bc = (u16)((u64)(double)pfVar15[2] >> 0x30);
              *(u16 *)(pfVar20 + 1) = uStack_1bc;
              uStack_1c0 = (u16)((u64)(double)*pfVar11 >> 0x30);
              *(u16 *)((int)pfVar20 + 6) = uStack_1c0;
              uStack_1c4 = (u16)((u64)(double)pfVar11[1] >> 0x30);
              *(u16 *)(pfVar20 + 2) = uStack_1c4;
              uStack_1c8 = (u16)((u64)(double)pfVar11[2] >> 0x30);
              uVar16 = uVar16 - 1;
              pfVar15 = pfVar15 + 3;
              pfVar11 = pfVar11 + 3;
              *(u16 *)((int)pfVar20 + 10) = uStack_1c8;
              pfVar20 = pfVar20 + 3;
              uVar17 = uVar17 - 1;
            } while (uVar17 != 0);
          }
LAB_80161b20:
          iVar13 = 0;
          pfVar23 = pfVar12;
          do {
            if (0 < (int)uVar21) {
              uVar24 = uVar21 >> 3;
              pfVar22 = pfVar23;
              uVar17 = uVar21;
              if (uVar24 != 0) {
                do {
                  uStack_1cc = (u8)((u64)(double)*pfVar22 >> 0x38);
                  *puVar19 = uStack_1cc;
                  uStack_1cc = (u8)((u64)(double)pfVar22[4] >> 0x38);
                  puVar19[1] = uStack_1cc;
                  uStack_1cc = (u8)((u64)(double)pfVar22[8] >> 0x38);
                  puVar19[2] = uStack_1cc;
                  uStack_1cc = (u8)((u64)(double)pfVar22[0xc] >> 0x38);
                  puVar19[3] = uStack_1cc;
                  uStack_1cc = (u8)((u64)(double)pfVar22[0x10] >> 0x38);
                  puVar19[4] = uStack_1cc;
                  uStack_1cc = (u8)((u64)(double)pfVar22[0x14] >> 0x38);
                  puVar19[5] = uStack_1cc;
                  uStack_1cc = (u8)((u64)(double)pfVar22[0x18] >> 0x38);
                  puVar19[6] = uStack_1cc;
                  pfVar1 = pfVar22 + 0x1c;
                  pfVar22 = pfVar22 + 0x20;
                  uStack_1cc = (u8)((u64)(double)*pfVar1 >> 0x38);
                  puVar19[7] = uStack_1cc;
                  puVar19 = puVar19 + 8;
                  uVar24 = uVar24 - 1;
                } while (uVar24 != 0);
                uVar17 = uVar21 & 7;
                if (uVar17 == 0) goto LAB_80161bfc;
              }
              do {
                uStack_1cc = (u8)((u64)(double)*pfVar22 >> 0x38);
                *puVar19 = uStack_1cc;
                puVar19 = puVar19 + 1;
                uVar17 = uVar17 - 1;
                pfVar22 = pfVar22 + 4;
              } while (uVar17 != 0);
            }
LAB_80161bfc:
            if (uVar21 == 1) {
              *puVar19 = 0;
              puVar19 = puVar19 + 1;
            }
            iVar13 = iVar13 + 1;
            pfVar23 = pfVar23 + 1;
          } while (iVar13 < 3);
          psVar14 = psVar14 + uVar21 * 4;
          pfVar12 = pfVar12 + uVar21 * 4;
        }
        else {
          sVar5 = *psVar14;
          sVar6 = psVar14[1];
          uVar21 = 1;
          sVar7 = psVar14[2];
          sVar8 = psVar14[3];
          fVar3 = lbl_8038AC48;
          pfVar23 = pfVar12;
          psVar18 = psVar14;
          uVar24 = uVar16;
          while (uVar24 = uVar24 - 1, uVar24 != 0) {
            if ((((0xfe < (int)uVar21) || (fVar3 == pfVar23[5])) ||
                (((fVar3 == pfVar23[6] || ((fVar3 == pfVar23[7] || (psVar18[4] != sVar5)))) ||
                 (psVar18[5] != sVar6)))) || ((psVar18[6] != sVar7 || (psVar18[7] != sVar8))))
            break;
            uVar21 = uVar21 + 1;
            pfVar23 = pfVar23 + 4;
            psVar18 = psVar18 + 4;
          }
          *puVar19 = 4;
          puVar19[1] = (char)uVar21;
          puVar19[2] = (char)sVar5;
          puVar19[3] = (char)sVar6;
          puVar19[4] = (char)sVar7;
          puVar19[5] = (char)sVar8;
          puVar19 = puVar19 + 6;
          if (0 < (int)uVar21) {
            uVar24 = uVar21 >> 1;
            uVar17 = uVar21;
            if (uVar24 != 0) {
              do {
                uStack_1d0 = (u16)((u64)(double)*pfVar15 >> 0x30);
                *(u16 *)pfVar20 = uStack_1d0;
                uStack_1d4 = (u16)((u64)(double)pfVar15[1] >> 0x30);
                *(u16 *)((int)pfVar20 + 2) = uStack_1d4;
                uStack_1d8 = (u16)((u64)(double)pfVar15[2] >> 0x30);
                *(u16 *)(pfVar20 + 1) = uStack_1d8;
                uStack_1dc = (u16)((u64)(double)*pfVar11 >> 0x30);
                *(u16 *)((int)pfVar20 + 6) = uStack_1dc;
                uStack_1e0 = (u16)((u64)(double)pfVar11[1] >> 0x30);
                *(u16 *)(pfVar20 + 2) = uStack_1e0;
                uStack_1e4 = (u16)((u64)(double)pfVar11[2] >> 0x30);
                *(u16 *)((int)pfVar20 + 10) = uStack_1e4;
                uStack_1d0 = (u16)((u64)(double)pfVar15[3] >> 0x30);
                *(u16 *)(pfVar20 + 3) = uStack_1d0;
                uStack_1d4 = (u16)((u64)(double)pfVar15[4] >> 0x30);
                *(u16 *)((int)pfVar20 + 0xe) = uStack_1d4;
                uStack_1d8 = (u16)((u64)(double)pfVar15[5] >> 0x30);
                *(u16 *)(pfVar20 + 4) = uStack_1d8;
                uStack_1dc = (u16)((u64)(double)pfVar11[3] >> 0x30);
                *(u16 *)((int)pfVar20 + 0x12) = uStack_1dc;
                uStack_1e0 = (u16)((u64)(double)pfVar11[4] >> 0x30);
                *(u16 *)(pfVar20 + 5) = uStack_1e0;
                uStack_1e4 = (u16)((u64)(double)pfVar11[5] >> 0x30);
                uVar16 = uVar16 - 2;
                pfVar15 = pfVar15 + 6;
                pfVar11 = pfVar11 + 6;
                *(u16 *)((int)pfVar20 + 0x16) = uStack_1e4;
                pfVar20 = pfVar20 + 6;
                uVar24 = uVar24 - 1;
              } while (uVar24 != 0);
              uVar17 = uVar21 & 1;
              if (uVar17 == 0) goto LAB_80161e58;
            }
            do {
              uStack_1d0 = (u16)((u64)(double)*pfVar15 >> 0x30);
              *(u16 *)pfVar20 = uStack_1d0;
              uStack_1d4 = (u16)((u64)(double)pfVar15[1] >> 0x30);
              *(u16 *)((int)pfVar20 + 2) = uStack_1d4;
              uStack_1d8 = (u16)((u64)(double)pfVar15[2] >> 0x30);
              *(u16 *)(pfVar20 + 1) = uStack_1d8;
              uStack_1dc = (u16)((u64)(double)*pfVar11 >> 0x30);
              *(u16 *)((int)pfVar20 + 6) = uStack_1dc;
              uStack_1e0 = (u16)((u64)(double)pfVar11[1] >> 0x30);
              *(u16 *)(pfVar20 + 2) = uStack_1e0;
              uStack_1e4 = (u16)((u64)(double)pfVar11[2] >> 0x30);
              uVar16 = uVar16 - 1;
              pfVar15 = pfVar15 + 3;
              pfVar11 = pfVar11 + 3;
              *(u16 *)((int)pfVar20 + 10) = uStack_1e4;
              pfVar20 = pfVar20 + 3;
              uVar17 = uVar17 - 1;
            } while (uVar17 != 0);
          }
LAB_80161e58:
          iVar13 = 0;
          pfVar23 = pfVar12;
          do {
            if (0 < (int)uVar21) {
              uVar24 = uVar21 >> 3;
              pfVar22 = pfVar23;
              uVar17 = uVar21;
              if (uVar24 != 0) {
                do {
                  local_1e8 = (u8)((u64)(double)*pfVar22 >> 0x38);
                  *puVar19 = local_1e8;
                  local_1e8 = (u8)((u64)(double)pfVar22[4] >> 0x38);
                  puVar19[1] = local_1e8;
                  local_1e8 = (u8)((u64)(double)pfVar22[8] >> 0x38);
                  puVar19[2] = local_1e8;
                  local_1e8 = (u8)((u64)(double)pfVar22[0xc] >> 0x38);
                  puVar19[3] = local_1e8;
                  local_1e8 = (u8)((u64)(double)pfVar22[0x10] >> 0x38);
                  puVar19[4] = local_1e8;
                  local_1e8 = (u8)((u64)(double)pfVar22[0x14] >> 0x38);
                  puVar19[5] = local_1e8;
                  local_1e8 = (u8)((u64)(double)pfVar22[0x18] >> 0x38);
                  puVar19[6] = local_1e8;
                  pfVar1 = pfVar22 + 0x1c;
                  pfVar22 = pfVar22 + 0x20;
                  local_1e8 = (u8)((u64)(double)*pfVar1 >> 0x38);
                  puVar19[7] = local_1e8;
                  puVar19 = puVar19 + 8;
                  uVar24 = uVar24 - 1;
                } while (uVar24 != 0);
                uVar17 = uVar21 & 7;
                if (uVar17 == 0) goto LAB_80161f34;
              }
              do {
                local_1e8 = (u8)((u64)(double)*pfVar22 >> 0x38);
                *puVar19 = local_1e8;
                puVar19 = puVar19 + 1;
                uVar17 = uVar17 - 1;
                pfVar22 = pfVar22 + 4;
              } while (uVar17 != 0);
            }
LAB_80161f34:
            if (uVar21 == 1) {
              *puVar19 = 0;
              puVar19 = puVar19 + 1;
            }
            iVar13 = iVar13 + 1;
            pfVar23 = pfVar23 + 1;
          } while (iVar13 < 4);
          psVar14 = psVar14 + uVar21 * 4;
          pfVar12 = pfVar12 + uVar21 * 4;
        }
      }
      *puVar19 = 0;
      DCFlushRange(*(u32 *)(param_1 + 0x60),(u32)uVar4 * 0xc);
      memcpy(*(void **)(*(int *)(param_1 + 0x24) + 0x210),__src,iVar10 + 1U);
      fn_80160030(__src);
      DCFlushRange(*(u32 *)(*(int *)(param_1 + 0x24) + 0x210),iVar10 + 1U);
      *(u8 *)(param_1 + 0x66) = 0xa3;
      *(u8 *)(param_1 + 0x6e) = 0xa3;
    }
  }
  return;
}
