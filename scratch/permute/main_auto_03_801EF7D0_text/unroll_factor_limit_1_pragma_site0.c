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

u32 fn_801EF7D0(int *param_1)

{
  u32 uVar1;
  
  uVar1 = 1;
  if (*param_1 != 0) {
    return uVar1;
  }
  if (param_1[1] != 0) {
    return uVar1;
  }
  if (param_1[2] != 0) {
    return uVar1;
  }
  return 0;
}
void __ptmf_scall(int param_1)

{
  int *in_r12;
  code_t *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code_t *)in_r12[2];
  if (0 <= in_r12[1]) {
    UNRECOVERED_JUMPTABLE =
         *(code_t **)(*(int *)(UNRECOVERED_JUMPTABLE + param_1 + *in_r12) + in_r12[1]);
  }
                    (*UNRECOVERED_JUMPTABLE)();
  return;
}
void fn_801EF828(u32 param_1,int param_2)

{
  int *in_r12;
  code_t *UNRECOVERED_JUMPTABLE;
  
  UNRECOVERED_JUMPTABLE = (code_t *)in_r12[2];
  if (0 <= in_r12[1]) {
    UNRECOVERED_JUMPTABLE =
         *(code_t **)(*(int *)(UNRECOVERED_JUMPTABLE + param_2 + *in_r12) + in_r12[1]);
  }
                    (*UNRECOVERED_JUMPTABLE)();
  return;
}
