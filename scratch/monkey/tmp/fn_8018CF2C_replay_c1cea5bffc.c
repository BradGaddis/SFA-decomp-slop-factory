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

extern u32 fn_8018D624();
extern u8 lbl_80216038[];
extern u16 lbl_80326960;
extern u32 lbl_80326A60;
extern u32 lbl_80385A54;
extern u32 lbl_80386B18;
extern u32 lbl_80386B24;
extern u32 DCFlushRangeNoSync();
extern u32 fn_80136388();
extern u32 fn_80145DD8();
extern u32 fn_8018CE8C();
extern int fn_8018D354();
extern u32 fn_8018D624();
int fn_8018CF2C(int param_1,u32 param_2,u16 *param_3)

{
  int iVar1;
  int unaff_r13;
  
  if (lbl_80386B18 <
      (u32)(lbl_80385A54 + *(int *)(param_1 + 0xc))) {
    iVar1 = -0x7fffffe1;
  }
  else if (param_3 == (u16 *)0x0) {
    iVar1 = -0x80000000;
  }
  else {
    iVar1 = fn_8018D354(param_1,lbl_80385A54);
    iVar1 = -(iVar1 >> 0x1f);
    if (iVar1 == 0) {
      *(u32 *)(u8 *)&lbl_80386B24 = 1;
      (&lbl_80326960)[*param_3] = 2;
      DCFlushRangeNoSync(param_2,*(u32 *)(param_1 + 0xc));
      fn_80145DD8(&lbl_80326A60 + (u32)*param_3 * 0x20,(u32)*param_3,0,1,param_2,
                  *(u32 *)(u8 *)&lbl_80385A54,*(u32 *)(param_1 + 0xc),fn_8018D624);
      lbl_80385A54 = lbl_80385A54 + *(int *)(param_1 + 0xc);
      while (lbl_80386B24 != 0) {
        fn_80136388();
      }
      fn_8018CE8C(lbl_80216038,*(u32 *)(u8 *)&lbl_80385A54);
      iVar1 = 0;
    }
  }
  return iVar1;
}
