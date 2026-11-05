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
int fn_8019D790(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  short local_18 [8];
  
  *(undefined2 *)(param_1 + 2) = 1;
  iVar1 = fn_8019D87C(param_2,param_3,local_18,param_1 + 0xc,param_1 + 0xd,param_1 + 0xf,
                      param_1 + 0xe,param_1 + 0x14,param_1 + 0x18,param_1 + 0x10,param_1 + 0x9c);
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  else {
    *(undefined2 *)(param_1 + 0x1c) = 0;
    *(undefined2 *)(param_1 + 0x26) = 0;
    *(undefined2 *)(param_1 + 0x24) = 0;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x30) = 0;
    *(undefined4 *)(param_1 + 0x2c) = 0;
    *(undefined4 *)(param_1 + 0x28) = 0;
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(int *)(param_1 + 0x50) = (int)*(char *)(param_1 + 0xe);
    *(int *)(param_1 + 0x54) = (int)*(char *)(param_1 + 0xf);
    *(undefined4 *)(param_1 + 0x58) = *(undefined4 *)(param_1 + 0x10);
    *(undefined4 *)(param_1 + 0x5c) = *(undefined4 *)(param_1 + 0x3c);
    *(undefined4 *)(param_1 + 0x60) = *(undefined4 *)(param_1 + 0x40);
    *(undefined4 *)(param_1 + 100) = *(undefined4 *)(param_1 + 0x44);
    *(undefined4 *)(param_1 + 0x8c) = 0;
    *(undefined4 *)(param_1 + 0x88) = 0;
    *(undefined2 *)(param_1 + 0x98) = 2;
    iVar1 = (int)local_18[0];
  }
  return iVar1;
}
