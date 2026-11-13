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

extern u32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80387620;
extern f32 lbl_80387628;
extern f32 lbl_8038762C;
extern u32 fn_80012900();
extern u32 fn_8001295C();
extern u32 fn_800131C4();
extern u32 fn_8003BF68();
extern u32 fn_8003C180();
extern u32 fn_8003C754();
extern u32 fn_80040028();
extern u32 fn_8004059C();
extern u32 fn_80040898();
extern u32 fn_80040BC0();
extern u32 fn_80040D80();
extern int fn_80040EE0();
void fn_80042504(int param_1)

{
  float fVar1;
  float fVar2;
  int unaff_r2;
  int iVar3;
  u32 uVar4;
  int unaff_r13;
  double dVar5;
  short sStack_e0;
  short sStack_de;
  u16 uStack_dc;
  u8 auStack_d8 [12];
  u8 auStack_cc [12];
  u8 auStack_c0 [12];
  u8 auStack_b4 [12];
  float fStack_a8;
  float fStack_a4;
  float fStack_a0;
  float fStack_9c;
  float fStack_98;
  float fStack_94;
  u8 auStack_90 [16];
  u32 uStack_80;
  u32 uStack_7c;
  float fStack_70;
  float fStack_6c;
  u8 auStack_40 [56];
  float fStack_68;
  u8 auStack_64 [36];
  
  iVar3 = fn_80040EE0();
  if (iVar3 != 0) {
    if (*(int *)(param_1 + 0x7c) == 0) {
      if (**(int **)(param_1 + 0x88) < 0x901) {
        fVar1 = *(float *)(u8 *)&lbl_80387620;
        *(float *)(param_1 + 0x2e4) =
             -(*(float *)(u8 *)&lbl_80387628 * *(float *)(u8 *)&lbl_80385B00 -
              *(float *)(param_1 + 0x2e4));
        fVar2 = *(float *)(param_1 + 0x2e4);
        if (fVar1 > fVar2) {
          fVar2 = fVar1;
        }
        *(float *)(param_1 + 0x2e4) = fVar2;
      }
      else {
        fVar1 = *(float *)(u8 *)&lbl_8038762C;
        *(float *)(param_1 + 0x2e4) =
             *(float *)(u8 *)&lbl_80387628 * *(float *)(u8 *)&lbl_80385B00 +
             *(float *)(param_1 + 0x2e4);
        fVar2 = *(float *)(param_1 + 0x2e4);
        if ((fVar1 < fVar2) != 0) {
          fVar2 = fVar1;
        }
        *(float *)(param_1 + 0x2e4) = fVar2;
      }
      dVar5 = (double)fn_8003C180((double)*(float *)(param_1 + 0x2d8),
                                  (double)*(float *)(param_1 + 0x2dc),
                                  (double)*(float *)(param_1 + 0x2e4),1);
      *(float *)(param_1 + 0x134) = (float)dVar5;
      /* add `extern f32 fn_8003BF68(s32);` at file scope if retail shows a bare `bl` with no conversion */
      uVar4 = fn_8003BF68((double)*(float *)(param_1 + 0x2e4),(int)*(short *)(param_1 + 0x2e0),
                          (int)*(short *)(param_1 + 0x2e2),1);
      *(u32 *)(param_1 + 0x140) = uVar4;
    }
    fn_80040BC0(param_1 + 0x110,1);
    fn_8004059C(param_1 + 0x17c,0);
    fn_8004059C(*(int *)(param_1 + 0x2e8) + 0x38,0);
    sStack_e0 = (short)-(short)**(u32 **)(param_1 + 0x88) >> 1;
    uStack_dc = 0;
    sStack_de = (short)(*(u32 **)(param_1 + 0x88))[1] + -0x8000;
    fn_8001295C(auStack_40,&sStack_e0,4);
    fn_80012900(auStack_64,&sStack_e0,4);
    fn_800131C4(&fStack_9c,param_1 + 0x110,auStack_40);
    fn_8003C754(auStack_90,param_1 + 0x11c);
    fn_800131C4(&fStack_a8,auStack_90,auStack_40);
    *(float *)(param_1 + 0x2c4) = **(float **)(param_1 + 0x84) + fStack_9c;
    *(float *)(param_1 + 0x2c8) = *(float *)(*(int *)(param_1 + 0x84) + 4) + fStack_98;
    *(float *)(param_1 + 0x2cc) = *(float *)(*(int *)(param_1 + 0x84) + 8) + fStack_94;
    fStack_70 = *(float *)(param_1 + 0x2c4) + fStack_a8;
    fStack_6c = *(float *)(param_1 + 0x2c8) + fStack_a4;
    fStack_68 = *(float *)(param_1 + 0x2cc) + fStack_a0;
    fn_800131C4(auStack_b4,param_1 + 0x2b8,auStack_64);
    fn_800131C4(auStack_c0,param_1 + 0x2c4,auStack_64);
    fn_80040898(auStack_c0,auStack_b4,auStack_c0,param_1 + 0x17c);
    fn_800131C4(param_1 + 0x2b8,auStack_c0,auStack_40);
    iVar3 = *(int *)(*(int *)(param_1 + 0x2e8) + 0x38);
    fn_800131C4(auStack_cc,param_1 + 0x40,auStack_64);
    fn_800131C4(auStack_d8,&fStack_70,auStack_64);
    fn_80040898(auStack_d8,auStack_cc,auStack_d8,*(int *)(param_1 + 0x2e8) + 0x38);
    fn_800131C4(param_1 + 0x40,auStack_d8,auStack_40);
    fn_80040D80(&uStack_80,param_1 + 0x40,param_1 + 0x2b8);
    if (iVar3 == 0) {
      *(int *)(param_1 + 0x2d4) =
           *(int *)(param_1 + 0x2d4) +
           (int)(short)((short)*(u32 *)(param_1 + 0x2d0) - (short)uStack_7c);
    }
    *(int *)(param_1 + 0x2d4) =
         *(int *)(param_1 + 0x2d4) -
         ((*(int *)(param_1 + 0x2d4) >> 6) * *(int *)(u8 *)&lbl_80385AFC >> 8);
    *(u32 *)(param_1 + 0x2d0) = uStack_7c;
    *(u32 *)(param_1 + 0x50) = uStack_80;
    *(u32 *)(param_1 + 0x54) = uStack_7c;
    *(int *)(param_1 + 0x58) = -*(int *)(param_1 + 0x2d4) >> 2;
    *(u32 *)(param_1 + 0x5c) = *(u32 *)(param_1 + 0x128);
    *(u32 *)(param_1 + 0x60) = *(u32 *)(param_1 + 300);
    fn_80040028(param_1,0);
  }
  return;
}
