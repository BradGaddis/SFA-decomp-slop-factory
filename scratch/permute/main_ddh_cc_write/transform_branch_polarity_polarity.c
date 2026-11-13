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

extern u32 lbl_8021C6B0;
extern u32 lbl_80386BB0;
extern u32 MWTRACE();
extern int fn_80200028();
u32 ddh_cc_write(int param_1,int param_2)

{
  u16 uVar1;
  int iVar2;
  int unaff_r13;
  
  if (!(lbl_80386BB0 == 0)) {
      return uVar1;
  }
      MWTRACE(8,lbl_8021C6B0);
      uVar1 = 0xffffd8ef;
      }
      else {
      MWTRACE(8,((u8 *)&lbl_8021C6B0 + 0x14),param_1,param_2);
      for (; 0 < param_2; param_2 = param_2 - iVar2) {
      MWTRACE(1,((u8 *)&lbl_8021C6B0 + 0x40),param_2);
      iVar2 = fn_80200028(param_1,param_2);
      if (iVar2 == 0) break;
      param_1 = param_1 + iVar2;
      }
      uVar1 = 0;
}
