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

extern u32 lbl_80386A60;
extern u32 lbl_80386A64;
extern u32 OSGetArenaHi();
extern u32 OSGetArenaLo();
extern u32 OSSetArenaLo();
extern u32 fn_8012E820();
extern u32 fn_8012E998();
extern int fn_8012E9A8();
extern u32 fn_8012EA18();
void fn_80177750(u32 param_1)

{
  u32 uVar1;
  u32 uVar2;
  int iVar3;
  int unaff_r13;
  
  if (*(int *)(u8 *)&lbl_80386A60 == 0) {
    if (*(int *)(u8 *)&lbl_80386A60 == 0) {
      uVar1 = OSGetArenaLo();
      uVar2 = OSGetArenaHi();
      iVar3 = fn_8012E9A8(uVar1,uVar2,1);
      OSSetArenaLo();
      iVar3 = (iVar3 + 0x1fU) & 0xffffffe0;
      uVar2 = uVar2 & 0xffffffe0;
      uVar1 = fn_8012EA18(iVar3,uVar2);
      *(u32 *)(u8 *)&lbl_80386A64 = uVar1;
      fn_8012E998();
      OSSetArenaLo(uVar2);
      *(u32 *)(u8 *)&lbl_80386A60 = 1;
    }
  }
  fn_8012E820(0,param_1);
  return;
}
