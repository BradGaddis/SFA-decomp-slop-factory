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

extern u32 lbl_8020B818;
extern u32 lbl_80385190;
extern u32 lbl_803887A0;
extern u16 lbl_803887A4;
extern f32 lbl_803887A8;
extern f32 lbl_803887AC;
extern f32 lbl_803887B4;
extern f32 lbl_803887C8;
extern f64 lbl_803887E0;
extern f32 lbl_803887EC;
extern f32 lbl_803887F0;
extern f32 lbl_803887F4;
extern f32 lbl_803887F8;
extern f32 lbl_803887FC;
extern f32 lbl_80388800;
extern f32 lbl_80388804;
extern f32 lbl_80388808;
extern f32 lbl_8038880C;
extern f32 lbl_80388810;
extern f32 lbl_80388814;
extern u32 fn_800134B4();
extern u32 fn_800139B8();
extern u32 fn_8001475C();
extern u32 fn_80014854();
extern u32 fn_80016D70();
extern u32 fn_80070B80();
extern u32 fn_80070C78();
extern u32 fn_8008ABB4();
extern u32 fn_8008ABF4();
extern u32 fn_8015EFD0();
extern u32 fn_8015F068();
extern u32 fn_80162610();
void fn_80098934(int param_1)

{
  u32 *puVar1;
  float fVar2;
  u32 uVar3;
  int unaff_r2;
  u32 *puVar4;
  u32 uVar5;
  u32 *puVar6;
  int unaff_r13;
  int iVar7;
  double dVar8;
  double dVar9;
  u32 local_e8;
  u16 local_e4;
  u16 local_e0;
  u16 local_de;
  u16 local_dc;
  u32 local_d8;
  u32 local_d4;
  u32 local_d0;
  float local_cc;
  float local_c8;
  float local_c4;
  float local_c0;
  float local_bc;
  float local_b8;
  float local_b4;
  float local_b0;
  float local_ac;
  float local_a8;
  float local_a4;
  float local_a0;
  float local_9c[16];
  float local_8c;
  float local_7c;
  u32 uStack_70;
  u32 local_6c [3];
  u8 auStack_60 [64];
  u32 local_20;
  u32 uStack_1c;
    u32 b0;
  
  local_e8 = *(u32 *)(u8 *)&lbl_803887A0;
  local_e4 = *(u16 *)(u8 *)&lbl_803887A4;
  puVar6 = &uStack_70;
  puVar4 = (u32 *)((u8 *)&lbl_8020B818 + 0x8);
  local_d8 = lbl_8020B818;
  local_d4 = *(u32 *)((u8 *)&lbl_8020B818 + 0x4);
  local_d0 = *(u32 *)((u8 *)&lbl_8020B818 + 0x8);
  iVar7 = 9;
  do {
    puVar1 = puVar4 + 1;
    puVar4 = puVar4 + 2;
    uVar3 = *puVar4;
    puVar6[1] = *puVar1;
    puVar6 = puVar6 + 2;
    *puVar6 = uVar3;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  if (*(short *)(param_1 + 0x17a) < 7) {
    fn_80070C78((double)*(float *)(u8 *)&lbl_803887EC,(double)*(float *)(u8 *)&lbl_803887F0,
                param_1 + 0x100);
    dVar8 = (double)fn_80070B80();
    if (*(short *)(param_1 + 0x17a) == 6) {
      local_20 = 0x43300000;
      uStack_1c = *(u32 *)(param_1 + 0x16c) ^ 0x80000000;
      dVar8 = (double)(float)(dVar8 * (double)((float)((double)CONCAT44(0x43300000,uStack_1c) -
                                                      *(double *)(u8 *)&lbl_803887E0) /
                                              *(float *)(u8 *)&lbl_803887F4));
    }
    if ((double)*(float *)(u8 *)&lbl_803887B4 < dVar8) {
      fn_80162610(1);
      if (0 < *(short *)(param_1 + 0x174)) {
        dVar9 = (double)*(float *)(u8 *)&lbl_803887A8;
        fn_8008ABF4(dVar9,dVar9,dVar9,(double)*(float *)(u8 *)&lbl_803887F8,param_1 + 0x148);
        dVar8 = (double)(float)(dVar8 * (double)*(float *)(u8 *)&lbl_803887FC);
      }
      fn_80014854(local_9c);
      dVar9 = (double)fn_8015F068(*(int *)(param_1 + 0x170) << 4);
      local_9c[0] = (float)((double)*(float *)(u8 *)&lbl_803887B4 * dVar9 +
                           (double)*(float *)(u8 *)&lbl_80388800);
      dVar9 = (double)fn_8015EFD0(*(int *)(param_1 + 0x170) << 4);
      local_8c = (float)((double)*(float *)(u8 *)&lbl_80388804 * dVar9 +
                        (double)*(float *)(u8 *)&lbl_80388800);
      dVar9 = (double)fn_8015F068(*(int *)(param_1 + 0x170) << 3);
      local_7c = -(float)((double)*(float *)(u8 *)&lbl_803887C8 * dVar9 -
                         (double)*(float *)(u8 *)&lbl_80388800);
      fn_800134B4(local_9c,local_9c,param_1 + 0x124);
      if (*(short *)(param_1 + 0x17a) == 0) {
        fn_8001475C(&local_cc,local_9c);
        fn_800134B4(&local_cc,&local_cc,*(int *)(u8 *)&lbl_80385190 + 0x5c);
        fVar2 = *(float *)(u8 *)&lbl_80388808;
        local_cc = local_cc * fVar2;
        local_c8 = local_c8 * fVar2;
        local_c4 = local_c4 * fVar2;
        local_c0 = local_c0 * fVar2;
        local_bc = local_bc * fVar2;
        local_b8 = local_b8 * fVar2;
        local_b4 = local_b4 * fVar2;
        local_b0 = local_b0 * fVar2;
        local_ac = local_ac * fVar2;
        local_a8 = local_a8 * fVar2;
        local_a4 = local_a4 * fVar2;
        local_a0 = local_a0 * fVar2;
        fn_800134B4(&local_cc,&local_cc,*(int *)(u8 *)&lbl_80385190 + 0x2c);
        uVar5 = *(u32 *)(param_1 + 0x16c);
        *((s32 *) &dVar9) = dVar8;
        if ((-1 < (int)uVar5) && ((int)uVar5 < 0x25800)) {
          uStack_1c = uVar5 ^ 0x80000000;
          local_20 = 0x43300000;
          dVar9 = (double)(float)(dVar8 * (double)(*(float *)(u8 *)&lbl_80388810 *
                                                   ((float)((double)CONCAT44(0x43300000,
                                                                             uVar5 ^ 0x80000000) -
                                                           *(double *)(u8 *)&lbl_803887E0) /
                                                   *(float *)(u8 *)&lbl_80388814) +
                                                  *(float *)(u8 *)&lbl_8038880C));
        }
        fn_80016D70(dVar9,(int)*(short *)((int)&local_e8 + *(short *)(param_1 + 0x176) * 2),
                    &local_cc);
        uVar5 = *(u32 *)(param_1 + 0x16c);
        if (((int)uVar5 < 0) || (0x257ff < (int)uVar5)) {
          dVar8 = (double)*(float *)(u8 *)&lbl_803887AC;
        }
        else {
          uStack_1c = uVar5 ^ 0x80000000;
          local_20 = 0x43300000;
          dVar8 = (double)(float)(dVar8 * (double)(*(float *)(u8 *)&lbl_803887A8 -
                                                  (float)((double)CONCAT44(0x43300000,uStack_1c) -
                                                         *(double *)(u8 *)&lbl_803887E0) /
                                                  *(float *)(u8 *)&lbl_80388814));
        }
      }
      if ((double)*(float *)(u8 *)&lbl_803887B4 < dVar8) {
        local_e0 = 0;
        local_de = 0;
        local_dc = 0;
        fn_800139B8(&local_cc,&local_e0,4,local_6c + *(short *)(param_1 + 0x176) * 6);
        fn_800134B4(&local_cc,&local_cc,local_9c);
        fn_80016D70(dVar8,(int)*(short *)(&local_d8 + *(short *)(param_1 + 0x176)),&local_cc);
        local_e0 = *(u16 *)(param_1 + 0x182);
        fn_800139B8(&local_cc,&local_e0,4,auStack_60 + *(short *)(param_1 + 0x176) * 0x18);
        fn_800134B4(&local_cc,&local_cc,local_9c);
        fn_80016D70(dVar8,(int)*(short *)((int)&local_d8 + *(short *)(param_1 + 0x176) * 4 + 2),
                    &local_cc);
      }
      if (0 < *(short *)(param_1 + 0x174)) {
        fn_8008ABB4();
      }
    }
  }
  return;
}
