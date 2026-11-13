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

extern u32 fn_801CE62C();
extern int fn_801CEF48();
void fn_801CE680(int param_1)

{
  u32 *puVar1;
  u32 *puVar2;
  u32 uVar3;
  int iVar4;
  u32 *puVar5;
  u32 *puVar6;
  int iVar7;
    u32 b0;
  
  if (*(int *)(param_1 + 0x34c8) == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = fn_801CEF48();
    if (iVar4 < 1) {
      iVar4 = *(int *)(param_1 + 0x34c8) + 0xc;
    }
    else {
      iVar4 = 0;
    }
  }
  if (iVar4 != 0) {
    iVar7 = 0x112;
    puVar1 = (u32 *)(iVar4 + -4);
    puVar2 = (u32 *)(param_1 + 0x74);
    do {
      puVar6 = puVar2;
      puVar5 = puVar1;
      uVar3 = puVar5[2];
      puVar6[1] = puVar5[1];
      puVar6[2] = uVar3;
      iVar7 = iVar7 + -1;
      puVar1 = puVar5 + 2;
      puVar2 = puVar6 + 2;
    } while (iVar7 != 0);
    puVar6[3] = puVar5[3];
    fn_801CE62C(param_1 + 0x78);
    *(u32 *)(param_1 + 0x930) = *(u32 *)(param_1 + 0x9c);
    *(u32 *)(param_1 + 0x934) = *(u32 *)(param_1 + 0xa0);
    *(u32 *)(param_1 + 0x938) = *(u32 *)(param_1 + 0xa4);
  }
  return;
}
