/* Ghidra emitter builtins (x is the high part, y the low part). A raw decompiler body
 * names these but the lifting scaffold's prefix is not stored with it, so MWCC emitted a
 * CALL to an undefined function - `bl CONCAT11` - in a body the factory ranked best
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

#pragma ppc_unroll_factor_limit 1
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
extern u32 lbl_80386AF0;
extern f32 lbl_8038AEF0;
extern f32 lbl_8038AF08;
extern f32 lbl_8038AF24;
extern f64 lbl_8038AF28;
extern f64 lbl_8038AF30;
extern f64 lbl_8038AF38;
extern u32 fn_8018199C();
void fn_801840E0(double param_1,double param_2,double param_3,u32 param_4)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  int iVar7;
  u32 uVar8;
  int unaff_r2;
  u8 *puVar9;
  int unaff_r13;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  
  param_2 = -param_2;
  param_1 = -param_1;
  dVar14 = (double)(float)((double)*(float *)(u8 *)&lbl_8038AF08 - param_3);
  fVar1 = (float)(dVar14 * dVar14 +
                 (double)(float)(param_1 * param_1 + (double)(float)(param_2 * param_2)));
  dVar13 = (double)fVar1;
  if ((double)*(float *)(u8 *)&lbl_8038AEF0 != dVar13) {
    if (dVar13 <= (double)*(float *)(u8 *)&lbl_8038AEF0) {
      if (*(double *)(u8 *)&lbl_8038AF38 <= dVar13) {
        uVar8 = (u32)fVar1 & 0x7f800000;
        if (uVar8 == 0x7f800000) {
          if (((u32)fVar1 & 0x7fffff) == 0) {
            iVar7 = 2;
          }
          else {
            iVar7 = 1;
          }
        }
        else if ((uVar8 < 0x7f800000) && (uVar8 == 0)) {
          if (((u32)fVar1 & 0x7fffff) == 0) {
            iVar7 = 3;
          }
          else {
            iVar7 = 5;
          }
        }
        else {
          iVar7 = 4;
        }
        if (iVar7 == 1) {
          dVar13 = (double)lbl_80385AA8;
        }
      }
      else {
        dVar13 = (double)lbl_80385AA8;
      }
    }
    else {
      dVar10 = 1.0 / SQRT(dVar13);
      dVar12 = *(double *)(u8 *)&lbl_8038AF28;
      dVar11 = *(double *)(u8 *)&lbl_8038AF30;
      dVar10 = dVar12 * dVar10 * -(dVar13 * dVar10 * dVar10 - dVar11);
      dVar10 = dVar12 * dVar10 * -(dVar13 * dVar10 * dVar10 - dVar11);
      dVar13 = (double)(float)(dVar13 * dVar12 * dVar10 * -(dVar13 * dVar10 * dVar10 - dVar11));
    }
    dVar13 = (double)(float)((double)*(float *)(u8 *)&lbl_8038AF08 / dVar13);
  }
  dVar10 = (double)*(float *)(u8 *)&lbl_8038AF24;
  uVar8 = 0x1fU - LZCOUNT(param_4) & 0xffff;
  fVar1 = (float)(param_1 * dVar13);
  fVar2 = (float)(param_2 * dVar13);
  fVar3 = (float)(dVar14 * dVar13);
  fVar4 = (float)(dVar10 * param_1);
  fVar5 = (float)(dVar10 * param_2);
  fVar6 = (float)(dVar10 * -param_3);
  if (7 < uVar8) {
    uVar8 = 0;
  }
  uVar8 = (uVar8 & 0xfff) * 0x10 + 0x60a & 0xffff;
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 1U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0x10;
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 2U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 0;
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = 5;
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 2U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)(uVar8 >> 8);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)uVar8;
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 4U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar4 >> 0x18);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar4 >> 0x10);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar4 >> 8);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = SUB41(fVar4,0);
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 4U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar5 >> 0x18);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar5 >> 0x10);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar5 >> 8);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = SUB41(fVar5,0);
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 4U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar6 >> 0x18);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar6 >> 0x10);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar6 >> 8);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = SUB41(fVar6,0);
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 4U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar1 >> 0x18);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar1 >> 0x10);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar1 >> 8);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = SUB41(fVar1,0);
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 4U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar2 >> 0x18);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar2 >> 0x10);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar2 >> 8);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = SUB41(fVar2,0);
  if (*(u32 *)(*(int *)(u8 *)&lbl_80386AF0 + 0xc) <
      *(int *)(*(int *)(u8 *)&lbl_80386AF0 + 8) + 4U) {
    fn_8018199C();
  }
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar3 >> 0x18);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar3 >> 0x10);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = (char)((u32)fVar3 >> 8);
  puVar9 = *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8);
  *(u8 **)(*(int *)(u8 *)&lbl_80386AF0 + 8) = puVar9 + 1;
  *puVar9 = SUB41(fVar3,0);
  return;
}
