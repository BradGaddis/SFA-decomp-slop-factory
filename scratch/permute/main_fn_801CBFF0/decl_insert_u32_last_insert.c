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

extern f32 lbl_8021A374;
extern f32 lbl_8021A378;
extern f32 lbl_8021A37C;
extern f64 lbl_8021A380;
extern u32 fn_801A2404();
extern u32 fn_801FFD20();
void fn_801CBFF0(int param_1,u32 param_2)

{
  float fVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  double dVar5;
    u32 b0;
  
  iVar4 = **(int **)(param_1 + 0x1ffc);
  if (iVar4 != 0) {
    if (param_2 == 1000) {
      iVar3 = 0;
      iVar2 = 0;
    }
    else {
      dVar5 = (double)fn_801FFD20((double)(float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000)
                                                 - lbl_8021A380));
      fVar1 = lbl_8021A374 * ((float)dVar5 - lbl_8021A378);
      iVar2 = (int)(lbl_8021A37C * fVar1);
      iVar3 = (int)fVar1 + iVar2 * -100;
    }
    fn_801A2404(iVar4,iVar2,iVar3);
  }
  return;
}
