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

extern f32 lbl_8038A9B0;
extern u32 PSQUATDotProduct();
extern u32 fn_8013B2EC();
void fn_8013B38C(float * __restrict param_1, u32 param_2, float * __restrict param_3) {
    u16 s0;
    float *self = param_1;
    u16 s0;
  float fVar1;
  int unaff_r2;
  double dVar2;
  float local_24;
  float local_20;
  float local_1c;
  float local_18;
  float local_14;
  float local_10;
  
  local_18 = -*self;
  local_14 = -self[1];
  local_10 = -self[2];
  fn_8013B2EC(&local_18,&local_18);
  fn_8013B2EC(param_2,&local_24);
  dVar2 = (double)PSQUATDotProduct(&local_18,&local_24);
  fVar1 = *(float *)(u8 *)&lbl_8038A9B0;
  *param_3 = (float)((double)(fVar1 * local_24) * dVar2) - local_18;
  param_3[1] = (float)((double)(fVar1 * local_20) * dVar2) - local_14;
  param_3[2] = (float)((double)(fVar1 * local_1c) * dVar2) - local_10;
  fn_8013B2EC(param_3,param_3);
  return;
}
