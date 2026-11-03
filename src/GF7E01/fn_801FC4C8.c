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

extern u32 lbl_80386BE8;
extern u32 fn_8012D674();
extern int fn_80139184();
extern int fn_801391F4();
extern u32 fn_801EE440();
u32 fn_801FC4C8(u32 param_1,u32 param_2,u32 *param_3,u32 param_4)

{
  u32 uVar1;
  int iVar2;
  int unaff_r13;
  
  uVar1 = fn_8012D674();
  if ((uVar1 & 0x20000000) == 0) {
    iVar2 = 0;
    if ((*(int *)(u8 *)&lbl_80386BE8 == 0) && (iVar2 = fn_80139184(0xe100), iVar2 == 0)) {
      *(u32 *)(u8 *)&lbl_80386BE8 = 1;
    }
    if (iVar2 != 0) {
      return 1;
    }
    iVar2 = fn_801391F4(param_2,*param_3);
    if (iVar2 != 0) {
      *param_3 = 0;
      return 1;
    }
  }
  fn_801EE440(param_1,param_2,param_3,param_4);
  return 0;
}
