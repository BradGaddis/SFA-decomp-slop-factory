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
extern u8 lbl_80350B80[];
void fn_801A48D4(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_1 + 0xc) == 1) {
    *(undefined4 *)(param_1 + 0xc) = 2;
  }
  if (*(int *)(param_1 + 0xc) == 2) {
    if (*(int *)(param_1 + 0x14) == 1) {
      uVar2 = fn_801A5CA4(*(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                          *(undefined4 *)(param_1 + 0x20),param_1 + 0x28,
                          (int)*(short *)(param_1 + 0x30),(int)*(short *)(param_1 + 0x32),
                          param_1 + 0x34,(int)*(short *)(param_1 + 0x36),
                          (int)*(short *)(param_1 + 0x38));
      *(undefined4 *)(param_1 + 0x10) = uVar2;
    }
    else {
      uVar2 = fn_801A56F0(*(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1c),
                          *(undefined4 *)(param_1 + 0x20),param_1 + 0x28,
                          *(undefined4 *)(param_1 + 0x24),param_1 + 0x2c,
                          (int)*(short *)(param_1 + 0x30),(int)*(short *)(param_1 + 0x32),
                          param_1 + 0x34,(int)*(short *)(param_1 + 0x36),
                          (int)*(short *)(param_1 + 0x38));
      *(undefined4 *)(param_1 + 0x10) = uVar2;
      iVar1 = *(uint *)(param_1 + 0x10) >> 0x1f;
      if ((s32)((*(uint *)(param_1 + 0x10) & 1) ^ iVar1) - iVar1 == 1) {
        *(s32 *)lbl_80350B80 = 1;
      }
    }
    *(undefined4 *)(param_1 + 0xc) = 3;
  }
  return;
}

