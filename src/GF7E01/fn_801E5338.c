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

extern u32 fn_801A5440();
extern u32 fn_801E040C();
extern u32 fn_801E0410();
extern u32 fn_801E0514();
extern int fn_801E420C();
void fn_801E5338(int param_1)

{
  int iVar1;
  int iVar2;
  
  fn_801E0410();
  iVar1 = fn_801E420C();
  *(u32 *)(param_1 + 0x60) = 1;
  *(u32 *)(iVar1 + 0x24) = 1;
  fn_801E0514();
  iVar1 = fn_801E420C();
  *(u32 *)(param_1 + 0x60) = 0;
  *(u32 *)(iVar1 + 0x24) = 0;
  fn_801E040C();
  if (*(int *)(param_1 + 100) == 1) {
    iVar1 = 0;
    do {
      iVar2 = fn_801E420C();
      *(u32 *)(param_1 + 0x60) = 1;
      *(u32 *)(iVar2 + 0x24) = 1;
      fn_801A5440();
      iVar2 = fn_801E420C();
      *(u32 *)(param_1 + 0x60) = 0;
      *(u32 *)(iVar2 + 0x24) = 0;
      if (*(int *)(param_1 + 100) == 0) {
        return;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < 10);
  }
  return;
}
