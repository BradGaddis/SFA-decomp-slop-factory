/* Ghidra emitter builtins (x is the high part, y the low part). A raw decompiler body
 * names these but the lifting scaffold's prefix is not stored with it, so MWCC emitted CALL * a to an undefined function - `bl CONCAT11` - in a body the factory ranked best
 * (lane121 #293). Definitions use plain C types, so they cannot clash with a body's own
 * typedefs. */
#ifndef CONCAT11
#define CONCAT11(x, y) ((unsigned short)(((unsigned short)(unsigned char)(x) << 8) | (unsigned char)(y)))
#define CONCAT12(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 16) | (unsigned short)(y)))
#define CONCAT13(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 24) | (unsigned int)(y)))
#define CONCAT21(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 8) | (unsigned char)(y)))
#define CONCAT22(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 16) | (unsigned short)(y)))
#define CONCAT31(x, y) ((unsigned int)(((unsigned int)(x) << 8) | (unsigned char)(y)))
#define CONCAT44(x, y) ((unsigned long long)(((unsigned long long)(unsigned int)(x) << 32) | (unsigned int)(y)))
#define SUB41(x, y) ((unsigned char)((unsigned char)(x) - (unsigned char)(y)))
#define SUB42(x, y) ((unsigned short)((unsigned short)(x) - (unsigned short)(y)))
#define SUB84(x, y) ((unsigned int)((unsigned long long)(x) - (unsigned int)(y)))
#define CARRY4(x, y) ((unsigned int)(((unsigned long long)(unsigned int)(x) + (unsigned int)(y)) >> 32) & 1)
#endif

#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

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
typedef int m2c_bool;
typedef void (*code_t)();
#define true 1
#define false 0

extern "C" u32 lbl_802A2B60;
extern "C" f32 lbl_802D2D40;
extern "C" f32 lbl_803861BC;
extern "C" f32 lbl_80389864;
extern "C" f32 lbl_8038986C;
extern "C" f64 lbl_80389870;
extern "C" f32 lbl_80389878;
extern "C" f32 lbl_8038987C;
extern "C" f32 lbl_8038988C;
extern "C" f32 lbl_803898B4;
extern "C" f32 lbl_803898BC;
extern "C" f32 lbl_803898CC;
extern "C" f32 lbl_803898D0;
extern "C" f32 lbl_803898D4;
extern "C" f32 lbl_803898D8;
extern "C" f32 lbl_803898DC;
extern "C" f32 lbl_803898E0;
extern "C" f32 lbl_803898E4;
extern "C" f32 lbl_803898E8;
extern "C" int fn_800D38E4(M2C_UNK);
extern "C" u32 fn_8015F068();
extern "C" u32 fn_801F9500();
extern "C" void fn_800EDA60(int *param_1)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  int unaff_r2;
  int iVar8;
  u32 uVar9;
  u32 uVar10;
  u32 *puVar11;
  int iVar12;
  int unaff_r13;
  u32 uVar13;
  double dVar14;
  u64 local_30;
  
  iVar8 = fn_800D38E4(param_1[1]);
  if (iVar8 != 0) {
    param_1[4] = *(int *)(u8 *)&lbl_8038988C;
  }
  iVar8 = (int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((int) ((**(code_t **)(*param_1 + 0xc))(param_1)))))))))))))))));
  if (iVar8 != 0) {
    fVar3 = *(float *)(u8 *)&lbl_803861BC * (float)param_1[5];
    fVar1 = *(float *)(u8 *)&lbl_80389864;
    param_1[6] = (int)((float)param_1[6] - fVar3);
    if ((float)param_1[6] < fVar1) {
      uVar13 = 0x3c;
      if (3 < *(u32 *)((u8 *)&lbl_802A2B60 + 0x153)) {
        uVar13 = 0x1e;
      }
      uVar9 = fn_801F9500();
      param_1[6] = (int)(*(float *)(u8 *)&lbl_803898CC +
                        (*(float *)(u8 *)&lbl_803898D0 *
                        (float)((double)CONCAT44(0x43300000,uVar9 ^ 0x80000000) -
                               *(double *)(u8 *)&lbl_80389870)) / *(float *)(u8 *)&lbl_80389878);
      uVar9 = fn_801F9500();
      dVar14 = *(double *)(u8 *)&lbl_80389870;
      fVar1 = *(float *)(u8 *)&lbl_803898D4;
      fVar2 = *(float *)(u8 *)&lbl_80389878;
      uVar10 = fn_801F9500();
      local_30 = (double)CONCAT44(0x43300000,uVar13 ^ 0x80000000);
      fVar1 = (*(float *)(u8 *)&lbl_803898D4 *
              (float)((double)CONCAT44(0x43300000,uVar10 ^ 0x80000000) -
                     *(double *)(u8 *)&lbl_80389870)) / *(float *)(u8 *)&lbl_80389878 +
              (fVar1 * (float)((double)CONCAT44(0x43300000,uVar9 ^ 0x80000000) - dVar14)) / fVar2;
      param_1[7] = (int)(((float)(local_30 - *(double *)(u8 *)&lbl_80389870) *
                          fVar1 * fVar1 * fVar1 - (float)param_1[10]) / (float)param_1[6]);
    }
    fVar1 = *(float *)(u8 *)&lbl_80389864;
    param_1[10] = (int)((float)param_1[7] * fVar3 + (float)param_1[10]);
    if ((float)param_1[10] < fVar1) {
      param_1[10] = (int)fVar1;
    }
    if (*(float *)(u8 *)&lbl_8038986C < (float)param_1[10]) {
      param_1[10] = (int)*(float *)(u8 *)&lbl_8038986C;
    }
    fVar1 = *(float *)(u8 *)&lbl_803898B4;
    param_1[8] = (int)((float)param_1[9] * *(float *)(u8 *)&lbl_803861BC + (float)param_1[8]);
    dVar14 = (double)fn_8015F068((int)(fVar1 * (float)param_1[8]));
    iVar8 = *(int *)(u8 *)&lbl_803898DC;
    puVar11 = (unsigned int *) (&lbl_802D2D40);
    fVar1 = *(float *)(u8 *)&lbl_80389864;
    iVar12 = 0;
    fVar3 = *(float *)(u8 *)&lbl_803898E0;
    fVar2 = *(float *)(u8 *)&lbl_803898E8;
    param_1[0xe] = (int)(*(float *)(u8 *)&lbl_803898D4 *
                        *(float *)(u8 *)&lbl_803898D8 *
                        (float)((double)*(float *)(u8 *)&lbl_803898BC + dVar14));
    param_1[0xc] = iVar8;
    fVar6 = (float)param_1[0xc] * *(float *)(u8 *)&lbl_803861BC;
    iVar8 = 0x1e;
    do {
      puVar11[1] = (float)puVar11[1] - fVar6;
      if ((float)puVar11[1] < fVar1) {
        puVar11[1] = (float)puVar11[1] + *(float *)(u8 *)&lbl_8038987C;
      }
      fVar4 = (float)puVar11[1];
      fVar5 = fVar4;
      if ((fVar3 <= fVar4) && (fVar5 = fVar3, *(float *)(u8 *)&lbl_803898E4 < fVar4)) {
        fVar5 = *(float *)(u8 *)&lbl_8038987C - fVar4;
      }
      fVar4 = fVar1;
      if (fVar1 < fVar5) {
        fVar4 = fVar5 / *(float *)(u8 *)&lbl_803898E0;
      }
      *(char *)((int)param_1 + iVar12 + 0x40) = (char)(int)(fVar2 * fVar4);
      puVar11[4] = (float)puVar11[4] - fVar6;
      if ((float)puVar11[4] < fVar1) {
        puVar11[4] = (float)puVar11[4] + *(float *)(u8 *)&lbl_8038987C;
      }
      fVar4 = (float)puVar11[4];
      fVar5 = fVar4;
      if ((fVar3 <= fVar4) && (fVar5 = fVar3, *(float *)(u8 *)&lbl_803898E4 < fVar4)) {
        fVar5 = *(float *)(u8 *)&lbl_8038987C - fVar4;
      }
      fVar4 = fVar1;
      if (fVar1 < fVar5) {
        fVar4 = fVar5 / *(float *)(u8 *)&lbl_803898E0;
      }
      iVar7 = iVar12 + 0x41;
      puVar11 = puVar11 + 6;
      iVar12 = 2 + iVar12;
      *(char *)((int)param_1 + iVar7) = (char)(int)(fVar2 * fVar4);
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
  }
  return;
}
