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

extern int fn_801DB13C();
void fn_801D950C(int param_1,int param_2,int param_3)

{
  bool bVar1;
  int iVar2;
  
  if (((param_2 == 6) && (param_3 == 1)) && (iVar2 = fn_801DB13C(param_1,3), iVar2 == 0)) {
    bVar1 = false;
  }
  else if (((param_2 == 5) && (param_3 == 1)) && (iVar2 = fn_801DB13C(param_1,2), iVar2 == 0)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    ((int *)(param_1  + 0xa04))[param_2] = param_3;
  }
  return;
}
