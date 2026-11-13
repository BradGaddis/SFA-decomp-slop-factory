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

extern u32 lbl_80385B10;
extern u32 lbl_80385B14;
extern f32 lbl_803861C0;
extern u32 lbl_80386288;
extern u32 lbl_8038628C;
extern f32 lbl_803899B0;
extern f32 lbl_803899DC;
extern int fn_8001DB04();
extern u32 fn_800D6B68();
extern u32 fn_800D6CA0();
extern u32 fn_800D6D7C();
extern u32 fn_800D6DB4();
extern u32 fn_800F194C();


void fn_800F2170(u32 param_1)

{
  u32 iVar3;
  float *pfVar4;
  float f0;
  float f1;
  float f2;
  float fVar1;
  if (*(u32 *)(param_1 + 0x1c) == 0) {
    fVar1 = lbl_803899B0;
    if (fVar1 == lbl_803861C0) {
      return;
    }
    pfVar4 = (float *)(*(u32 *)(param_1 + 4) + 0x6c +
                      (u32)*(u8 *)(*(u32 *)(*(u32 *)(param_1 + 4) + 0x6c) + 8));
    if (lbl_80385B10 == 0) {
      *pfVar4 = fVar1;
      pfVar4[1] = fVar1;
      pfVar4[2] = fVar1;
    }
    else {
      iVar3 = fn_8001DB04(lbl_80385B14);
      if ((iVar3 != 0) && (*(u32 *)(iVar3 + 0xf0) == 0)) {
        f2 = *(float *)(iVar3 + 0x78);
        f1 = *(float *)(iVar3 + 0x74);
        f0 = *(float *)(iVar3 + 0x70);
        *pfVar4 = f0;
        pfVar4[1] = f1;
        pfVar4[2] = f2;
      }
      else {
        iVar3 = lbl_80385B10;
        f2 = *(float *)(iVar3 + 0x48);
        f1 = *(float *)(iVar3 + 0x44);
        f0 = *(float *)(iVar3 + 0x40);
        *pfVar4 = f0;
        pfVar4[1] = f1;
        pfVar4[2] = f2;
      }
    }
    fn_800D6DB4(param_1);
    fn_800D6D7C(param_1,lbl_80386288,lbl_8038628C);
    fn_800D6CA0(param_1);
    fn_800F194C(param_1);
    fn_800D6B68(lbl_803899DC,param_1);
  }
  return;
}
