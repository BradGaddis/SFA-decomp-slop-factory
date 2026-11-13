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

extern u32 lbl_802FA458;
extern u32 lbl_802FA5EC;
extern u32 lbl_80386958;
u32 fn_80169430(u32 param_1)

{
  u32 *puVar1;
  u32 uVar2;
  u32 *puVar3;
  int unaff_r13;
  u32 *puVar4;
    u32 b0;
  
  lbl_802FA5EC = param_1;
  puVar3 = &lbl_802FA458 + param_1 % 0x65;
  while( true ) {
    puVar1 = (u32 *)*puVar3;
    if (param_1 == *puVar1) break;
    if (param_1 > *puVar1) {
      puVar3 = puVar1 + 1;
    }
    else {
      puVar3 = puVar1 + 2;
    }
  }
  if (puVar1 == &lbl_802FA5EC) {
    return 0xffffffff;
  }
  if ((u32 *)puVar1[1] == &lbl_802FA5EC) {
    *puVar3 = puVar1[2];
  }
  else if ((u32 *)puVar1[2] == &lbl_802FA5EC) {
    *puVar3 = puVar1[1];
  }
  else {
    puVar4 = puVar1 + 2;
    while (uVar2 = *puVar4, *(u32 **)(uVar2 + 4) != &lbl_802FA5EC) {
      puVar4 = puVar1 + 1;
    }
    *puVar4 = *(u32 *)(uVar2 + 8);
    *(u32 *)(uVar2 + 4) = puVar1[1];
    *(u32 *)(uVar2 + 8) = puVar1[2];
    *puVar3 = uVar2;
  }
  puVar1[1] = *(u32 *)(u8 *)&lbl_80386958;
  *(u32 **)((u8 *)&lbl_80386958) = puVar1;
  return 0;
}
