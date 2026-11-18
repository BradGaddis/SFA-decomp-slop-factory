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

extern f32 lbl_80385AA8;
extern f32 lbl_80389BE4;
extern f32 lbl_80389C00;
extern f32 lbl_80389C04;
extern f32 lbl_80389C18;
extern f64 lbl_80389C20;
extern f64 lbl_80389C28;
extern u32 fn_8015F1BC();
extern u32 fn_8015F33C();
void fn_800FA9E0(double param_1,u32 *param_2,float *param_3,float *param_4,float *param_5,
                float *param_6)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  u32 uVar12;
  float fVar13;
  int iVar14;
  int unaff_r2;
  u32 uVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  
  if (param_1 < (double)*(float *)(u8 *)&lbl_80389BE4) {
    param_1 = (double)*(float *)(u8 *)&lbl_80389BE4;
  }
  if ((double)*(float *)(u8 *)&lbl_80389C00 < param_1) {
    param_1 = (double)*(float *)(u8 *)&lbl_80389C00;
  }
  fVar1 = (float)(param_1 * param_1);
  fVar4 = param_4[1] - param_3[1];
  fVar5 = param_5[1] - param_4[1];
  fVar7 = *param_4 - *param_3;
  fVar8 = *param_5 - *param_4;
  fVar6 = fVar5 - fVar4;
  fVar2 = *(float *)(u8 *)&lbl_80389C18;
  fVar13 = fVar8 - fVar7;
  fVar3 = *(float *)(u8 *)&lbl_80389C04;
  fVar9 = param_4[2] - param_3[2];
  fVar10 = param_5[2] - param_4[2];
  fVar11 = fVar10 - fVar9;
  dVar16 = (double)(fVar3 * (fVar4 + (((param_6[1] - param_5[1]) - fVar5) - fVar6) * fVar1 +
                                     (float)((double)(fVar2 * fVar6) * param_1)));
  dVar22 = (double)(fVar3 * (fVar7 + (((*param_6 - *param_5) - fVar8) - fVar13) * fVar1 +
                                     (float)((double)(fVar2 * fVar13) * param_1)));
  dVar21 = (double)(fVar3 * (fVar9 + (((param_6[2] - param_5[2]) - fVar10) - fVar11) * fVar1 +
                                     (float)((double)(fVar2 * fVar11) * param_1)));
  fVar1 = (float)(dVar21 * dVar21 +
                 (double)(float)(dVar22 * dVar22 + (double)(float)(dVar16 * dVar16)));
  dVar20 = (double)fVar1;
  if ((double)*(float *)(u8 *)&lbl_80389BE4 < dVar20) {
    dVar17 = 1.0 / SQRT(dVar20);
    dVar19 = *(double *)(u8 *)&lbl_80389C20;
    dVar18 = *(double *)(u8 *)&lbl_80389C28;
    dVar17 = dVar19 * dVar17 * -(dVar20 * dVar17 * dVar17 - dVar18);
    dVar17 = dVar19 * dVar17 * -(dVar20 * dVar17 * dVar17 - dVar18);
    dVar20 = (double)(float)(dVar20 * dVar19 * dVar17 * -(dVar20 * dVar17 * dVar17 - dVar18));
  }
  else if (dVar20 < (double)*(float *)(u8 *)&lbl_80389BE4) {
    dVar20 = (double)lbl_80385AA8;
  }
  else {
    uVar12 = (u32)fVar1 & 0x7f800000;
    if (uVar12 == 0x7f800000) {
      if (((u32)fVar1 & 0x7fffff) == 0) {
        iVar14 = 2;
      }
      else {
        iVar14 = 1;
      }
    }
    else if ((uVar12 < 0x7f800000) && (uVar12 == 0)) {
      if (((u32)fVar1 & 0x7fffff) == 0) {
        iVar14 = 3;
      }
      else {
        iVar14 = 5;
      }
    }
    else {
      iVar14 = 4;
    }
    if (iVar14 == 1) {
      dVar20 = (double)lbl_80385AA8;
    }
  }
  uVar15 = fn_8015F33C((double)(float)(dVar16 / dVar20));
  *param_2 = uVar15;
  /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
  uVar15 = fn_8015F1BC((double)(float)(dVar22 / dVar20),(double)(float)(dVar21 / dVar20));
  param_2[1] = uVar15;
  param_2[2] = (int)param_2[1] / 2;
  return;
}
