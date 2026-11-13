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

extern u32 __StringRead();
extern f64 lbl_80385AB0;
extern f64 lbl_80385AB8;
extern u32 lbl_80386BE0;
extern f64 lbl_8038B118;
extern u32 __StringRead();
extern u32 fn_801FAB00();
void fn_801FAA44(int param_1, int * __restrict param_2) {
    int *self = param_2;
  int unaff_r2;
  int unaff_r13;
  double dVar1;
  int local_18;
  int local_14;
  int local_10 [2];
  
  local_10[1] = 0;
  local_10[0] = param_1;
  dVar1 = (double)fn_801FAB00(0x7fffffff,__StringRead,local_10,&local_14,&local_18);
  if (self != (int *)0x0) {
    *self = param_1 + local_14;
  }
  if ((local_18 != 0) ||
     ((lbl_8038B118 != dVar1 &&
      ((ABS(dVar1) < lbl_80385AB0 || (lbl_80385AB8 < ABS(dVar1))))))) {
    *(u32 *)(u8 *)&lbl_80386BE0 = 0x22;
  }
  return;
}
