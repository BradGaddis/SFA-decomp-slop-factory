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

extern u32 fn_80185370();
extern u32 fn_801855BC();
void fn_8016AB60(int param_1)

{
  if (*(int *)(param_1 + 8) == 0) {
    ((u32 *)(param_1 + 0xb4))[*(int *)(param_1 + 0x70)] = 0xff;
    ((u32 *)(param_1 + 0x104))[*(int *)(param_1 + 0x70)] = 0xff;
    ((u32 *)(param_1 + 0x154))[*(int *)(param_1 + 0x70)] = 4;
    fn_80185370(*(u32 *)(param_1 + 0x70),0xf,0,10,0xf,0,0,
                *(u32 *)(*(int *)(param_1 + 0x8c) + 0x10) >> 0x1a & 3,1,0);
    fn_801855BC(*(u32 *)(param_1 + 0x70),7,0,5,7,0,0,0,1,0,0,0);
    *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x70) + 1;
  }
  if (*(u32 *)(param_1 + 0xc) == 0) {
    *(u32 *)(param_1 + 0x6c) = 1;
    *(u32 *)(param_1 + 0x60) = 3;
  }
  else {
    *(u32 *)(param_1 + 0x6c) = 2;
    *(u32 *)(param_1 + 0x60) = 2;
    ((u32 *)(param_1 + 0xb4))[*(int *)(param_1 + 0x70)] = 0xff;
    ((u32 *)(param_1 + 0x104))[*(int *)(param_1 + 0x70)] = 0xff;
    ((u32 *)(param_1 + 0x154))[*(int *)(param_1 + 0x70)] = 5;
    fn_80185370(*(u32 *)(param_1 + 0x70),0xf,0xf,0xf,0,0,0,0,1,0);
    fn_801855BC(*(u32 *)(param_1 + 0x70),7,0,5,7,0,0,0,1,0,0,0);
    *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x70) + 1;
  }
  if (*(char *)(*(int *)(*(int *)(param_1 + 0x8c) + 0x20) + 0x1e) == '\x01') {
    ((u32 *)(param_1 + 0xb4))[*(int *)(param_1 + 0x70)] = 0xff;
    ((u32 *)(param_1 + 0x104))[*(int *)(param_1 + 0x70)] = 0xff;
    ((u32 *)(param_1 + 0x154))[*(int *)(param_1 + 0x70)] = 0xff;
    fn_80185370(*(u32 *)(param_1 + 0x70),0xf,0,1,0xf,0,0,0,1,0);
    fn_801855BC(*(u32 *)(param_1 + 0x70),7,7,7,0,0,0,0,1,0,0,0);
    *(int *)(param_1 + 0x70) = *(int *)(param_1 + 0x70) + 1;
  }
  return;
}
