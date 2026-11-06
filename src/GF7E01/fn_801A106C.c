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

extern char lbl_802172E0[];
extern u32 fn_8019E988();
extern u32 fn_801A1274();
extern int fn_801A6DF4();
extern u32 fn_801A7528();
extern int fn_801A75E8();
extern void fn_801A76A8(u32);
extern u32 fn_801A7764();
extern u32 fn_801AB594();
extern u32 fn_801AB624();
void fn_801A106C(int param_1)

{
  int iVar1;
  int iVar2;
  u32 handle;
  
  if (*(char *)(param_1 + 2) == '\0') {
    if ((*(char *)(param_1 + 0x48) == '\x01') &&
       (*(u8 *)(param_1 + 0x48) = 0, *(char *)(param_1 + 0x47) == '\0')) {
      *(u8 *)(param_1 + 1) = 1;
    }
    if (*(char *)(param_1 + 0x46) == '\x01') {
      if (*(u32 *)(param_1 + 8) != 0) {
        u32 h = *(u32 *)(param_1 + 8);
        *(u32 *)(param_1 + 8) = 0;
        fn_801A76A8(h);
      }
      *(u8 *)(param_1 + 0x46) = 0;
      *(u8 *)(param_1 + 0x49) = 0;
    }
    fn_801AB624();
    if (*(char *)(param_1 + 0x45) == '\x01') {
      *(u8 *)(param_1 + 0x49) = 1;
      fn_801AB594();
      if (*(u32 *)(param_1 + 8) == 0) {
        handle = fn_801A7764(*(u32 *)(param_1 + 0x50),*(u32 *)(param_1 + 0x54),0);
        *(u32 *)(param_1 + 8) = handle;
        if (handle == 0) {
          fn_8019E988(lbl_802172E0,*(u32 *)(param_1 + 0x50));
          *(u8 *)(param_1 + 1) = 4;
          *(u8 *)(param_1 + 0x49) = 0;
          *(u8 *)(param_1 + 0x45) = 0;
          return;
        }
        fn_801A7528(*(u32 *)(param_1 + 8),0,2);
        iVar1 = fn_801A75E8(*(u32 *)(param_1 + 8));
        if (*(u32 *)(param_1 + 0x54) == 0) {
          iVar2 = fn_801A6DF4(*(u32 *)(param_1 + 0x50));
        }
        else {
          iVar2 = iVar1 << 0xb;
        }
        fn_801A7528(*(u32 *)(param_1 + 8),0,0);
        if (*(int *)(param_1 + 0x10) == 0x7ffff800) {
          *(int *)(param_1 + 0x10) = iVar2;
          *(int *)(param_1 + 0x14) = iVar1;
        }
        else {
          if (*(int *)(param_1 + 0xc) > iVar1) {
            *(int *)(param_1 + 0xc) = iVar1;
          }
          if (*(int *)(param_1 + 0x14) + *(int *)(param_1 + 0xc) > iVar1) {
            *(int *)(param_1 + 0x14) = iVar1 - *(int *)(param_1 + 0xc);
            *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x14) << 0xb;
          }
        }
        *(u32 *)(param_1 + 0x58) = 0;
        if (*(int *)(param_1 + 0x58) > *(int *)(param_1 + 0x14)) {
          *(int *)(param_1 + 0x58) = *(int *)(param_1 + 0x14);
        }
        *(u8 *)(param_1 + 0x45) = 0;
      }
    }
    else {
      fn_801AB594();
    }
    if (*(char *)(param_1 + 0x47) == '\x01') {
      *(u8 *)(param_1 + 0x47) = 0;
    }
  }
  if ((*(char *)(param_1 + 1) == '\x02') && (*(char *)(param_1 + 0x49) == '\x01')) {
    fn_801A1274(param_1);
  }
  return;
}
