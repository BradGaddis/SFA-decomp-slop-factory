typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef int int3;
typedef unsigned int uint3;
typedef unsigned char undefined;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef int size_t;
typedef int ssize_t;
typedef unsigned char bool;
typedef unsigned char byte;
typedef int BOOL;
typedef int M2C_UNK;
typedef signed char M2C_UNK8;
typedef short M2C_UNK16;
typedef int M2C_UNK32;
typedef long long M2C_UNK64;
typedef void code;
#define true 1
#define false 0
#define NULL ((void *)0)
extern s32 lbl_8037F0B4;
extern s32 lbl_80380838;
extern s32 lbl_8038083C;
undefined4 fn_801E5780(undefined4 param_1)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  iVar1 = fn_801A4DEC();
  if (iVar1 == 1) {
    iVar1 = fn_801E420C();
    if (*(int *)(iVar1 + 0x10) == 1) {
      uVar3 = fn_801E557C(param_1);
    }
  }
  else {
    lbl_80380838 = lbl_80380838 + 1;
    lbl_8038083C = lbl_8038083C + 1;
    if (lbl_8037F0B4 == 1) {
      iVar1 = fn_801E420C();
      iVar2 = fn_801E05F4(iVar1 + 0x5c);
      if (iVar2 != 0) {
        if (lbl_8037F0B4 == 1) {
          fn_801D87AC();
        }
        *(undefined4 *)(iVar1 + 0x5c) = 0;
      }
    }
    uVar3 = fn_801E557C(param_1);
  }
  return uVar3;
}
