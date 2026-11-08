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

extern u32 lbl_80386B48;
extern u32 fn_8018B710();
u32 fn_801941C8(int param_1)

{
  int *piVar1;
  int unaff_r13;
  int iVar2;
  int iVar4;
  int iVar5;
  int *piVar3;
  
  iVar2 = 0;
  piVar3 = *(int **)((u8 *)&lbl_80386B48);
  for (iVar4 = 0; iVar4 < piVar3[1]; iVar4 = iVar4 + 1) {
    piVar1 = (int *)(*piVar3 + iVar2);
    if (*piVar1 != -1) {
      iVar5 = param_1 - piVar1[6];
      if (iVar5 <= 0) {
        piVar1[6] = 0;
        *(u32 *)(*piVar3 + iVar2 + 8) = *(u32 *)(*piVar3 + iVar2 + 0x24);
        fn_8018B710(*(u16 *)(*piVar3 + iVar2 + 6),*(u16 *)(*piVar3 + iVar2 + 4));
        *(u32 *)(*piVar3 + iVar2) = 0xffffffff;
      }
      else {
        piVar1[6] = piVar1[6] - param_1;
      }
    }
    iVar2 = iVar2 + 0x28;
  }
  return 0;
}
