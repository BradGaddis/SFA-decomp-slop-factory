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

extern u32 lbl_802C0370;
extern u16 lbl_80385EE4;
extern u32 lbl_80385EEC;
u32 fn_8008D454(u16 *param_1)

{
    u16 s0;
  int unaff_r13;
  
  *param_1 = *(u16 *)(u8 *)&lbl_80385EE4;
  param_1[1] = *(u16 *)(u8 *)&lbl_80385EE4 + 0x2;
  param_1[2] = *(u16 *)(u8 *)&lbl_80385EE4 + 0x4;
  return 0;
}
u32 fn_8008D478(u32 *param_1,u32 *param_2,u32 *param_3)

{
  u32 uVar1;
  
  uVar1 = *(u32 *)((u8 *)&lbl_802C0370 + 0x264);
  *param_1 = *(u32 *)((u8 *)&lbl_802C0370 + 0x260);
  param_1[1] = uVar1;
  param_1[2] = *(u32 *)((u8 *)&lbl_802C0370 + 0x268);
  uVar1 = *(u32 *)((u8 *)&lbl_802C0370 + 0x270);
  param_1[3] = *(u32 *)((u8 *)&lbl_802C0370 + 0x26c);
  param_1[4] = uVar1;
  param_1[5] = *(u32 *)((u8 *)&lbl_802C0370 + 0x274);
  *param_2 = *(u32 *)((u8 *)&lbl_802C0370 + 0x278);
  param_2[1] = *(u32 *)((u8 *)&lbl_802C0370 + 0x27c);
  param_2[2] = *(u32 *)((u8 *)&lbl_802C0370 + 0x280);
  *param_3 = *(u32 *)((u8 *)&lbl_802C0370 + 0x290);
  param_3[1] = *(u32 *)((u8 *)&lbl_802C0370 + 0x294);
  param_3[2] = *(u32 *)((u8 *)&lbl_802C0370 + 0x298);
  param_3[3] = *(u32 *)((u8 *)&lbl_802C0370 + 0x29c);
  return 0;
}
void fn_8008D4FC(int param_1,u8 param_2)

{
  int iVar1;
  int iVar2;
  int unaff_r13;
  
  if (lbl_80385EEC == 0) {
    return;
  }
  iVar1 = *(int *)(lbl_80385EEC + 0x18);
  for (iVar2 = 0; iVar2 < (int)(u32)*(u16 *)(lbl_80385EEC + 8);
      iVar2 = iVar2 + 1) {
    if (*(int *)(iVar1 + 0xc0) == param_1) {
      *(u8 *)(iVar1 + 0x100) = *(u8 *)(iVar1 + 0x100) & 0xfe;
      *(u8 *)(iVar1 + 0x100) = *(u8 *)(iVar1 + 0x100) | param_2 & 1;
    }
    iVar1 = *(int *)(iVar1 + 0x18);
  }
  return;
}
