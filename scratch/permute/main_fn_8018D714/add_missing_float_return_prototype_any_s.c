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
extern u32 lbl_8021617C;
extern u16 lbl_80326960;
extern u32 lbl_80326A60;
extern u32 lbl_80327A60;
extern u32 lbl_80385A50;
extern u32 lbl_80385A54;
extern u32 lbl_80386B18;
extern u32 lbl_80386B24;
extern u32 ARAlloc();
extern u32 ARQInit();
extern u32 DCFlushRangeNoSync();
extern u32 fn_80136388();
extern u32 fn_80144230();
extern u32 fn_801442F4();
extern u32 fn_80145DD8();
extern u32 fn_8018CE8C();
extern u32 fn_8018D624();
void fn_8018D714(int param_1)

{
  u32 uVar1;
  u32 *puVar2;
  int unaff_r13;
  u16 *puVar3;
  int iVar4;
    u32 b0;
  
  puVar3 = &lbl_80326960;
  fn_80144230(unaff_r13 + -0x6604,2);
  ARAlloc(param_1);
  ARQInit();
  puVar2 = &lbl_80327A60;
  iVar4 = 0x10;
  do {
    *puVar2 = 0xffffffff;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0xffffffff;
    puVar2[4] = 0;
    puVar2[5] = 0;
    puVar2[6] = 0xffffffff;
    puVar2[7] = 0;
    puVar2[8] = 0;
    puVar2[9] = 0xffffffff;
    puVar2[10] = 0;
    puVar2[0xb] = 0;
    puVar2[0xc] = 0xffffffff;
    puVar2[0xd] = 0;
    puVar2[0xe] = 0;
    puVar2[0xf] = 0xffffffff;
    *puVar3 = 0;
    puVar2[0x10] = 0;
    puVar3[1] = 0;
    puVar2[0x11] = 0;
    puVar3[2] = 0;
    puVar2[0x12] = 0xffffffff;
    puVar3[3] = 0;
    puVar2[0x13] = 0;
    puVar3[4] = 0;
    puVar2[0x14] = 0;
    puVar3[5] = 0;
    puVar2[0x15] = 0xffffffff;
    puVar3[6] = 0;
    puVar2[0x16] = 0;
    puVar2[0x17] = 0;
    puVar2 = puVar2 + 0x18;
    puVar3[7] = 0;
    puVar3 = puVar3 + 8;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  lbl_80385A54 = lbl_80385A50;
  lbl_80386B18 = lbl_80385A50 + param_1;
  *(u32 *)(u8 *)&lbl_80386B24 = 1;
  puVar2 = (u32 *)((u8 *)&lbl_80327A60 + 0x600);
  iVar4 = 8;
  do {
    *puVar2 = 0;
    puVar2[1] = 0;
    puVar2[2] = 0;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = 0;
    puVar2[6] = 0;
    puVar2[7] = 0;
    puVar2[8] = 0;
    puVar2[9] = 0;
    puVar2[10] = 0;
    puVar2[0xb] = 0;
    puVar2[0xc] = 0;
    puVar2[0xd] = 0;
    puVar2[0xe] = 0;
    puVar2[0xf] = 0;
    puVar2[0x10] = 0;
    puVar2[0x11] = 0;
    puVar2[0x12] = 0;
    puVar2[0x13] = 0;
    puVar2[0x14] = 0;
    puVar2[0x15] = 0;
    puVar2[0x16] = 0;
    puVar2[0x17] = 0;
    puVar2[0x18] = 0;
    puVar2[0x19] = 0;
    puVar2[0x1a] = 0;
    puVar2[0x1b] = 0;
    puVar2[0x1c] = 0;
    puVar2[0x1d] = 0;
    puVar2[0x1e] = 0;
    puVar2[0x1f] = 0;
    puVar2 = puVar2 + 0x20;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  DCFlushRangeNoSync((u32 *)((u8 *)&lbl_80327A60 + 0x600),0x100);
  uVar1 = fn_801442F4();
  fn_80145DD8(&lbl_80326A60,0,0,1,(u32 *)((u8 *)&lbl_80327A60 + 0x600),uVar1,0x100,fn_8018D624);
  /* add `extern f32 fn_801442F4(s32);` at file scope if retail shows a bare `bl` with no conversion */
  uVar1 = fn_801442F4();
  fn_8018CE8C(lbl_8021617C,uVar1);
  while (lbl_80386B24 != 0) {
    fn_80136388();
  }
  return;
}
