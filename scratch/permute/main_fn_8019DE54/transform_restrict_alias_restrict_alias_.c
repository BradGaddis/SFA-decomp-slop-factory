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
int fn_8019DE54(short * __restrict param_1, int param_2, int * __restrict param_3, short * __restrict param_4, undefined2 * __restrict param_5, undefined4 * __restrict param_6, undefined4 * __restrict param_7, undefined4 * __restrict param_8, undefined4 * __restrict param_9) {
    short *self = param_1;
  int iVar1;
  int iVar2;
  uint in_r12;
  
  iVar2 = 0;
  *param_4 = 0;
  if (param_2 < 0x14) {
    iVar2 = -1;
  }
  else if (*self == -0x8000) {
    if (self[1] < 0x10) {
      iVar2 = -1;
    }
    else {
      in_r12 = (uint)*(byte *)(self + 9);
    }
  }
  else {
    iVar2 = -2;
  }
  if (iVar2 == 0) {
    iVar2 = 0x30;
    if (in_r12 == 4) {
      iVar2 = 0x3c;
    }
    if (param_2 < iVar2) {
      iVar2 = -1;
    }
    else if (*self == -0x8000) {
      if ((int)self[1] < iVar2 + -4) {
        iVar2 = -1;
      }
      else {
        iVar1 = 0x14;
        if (in_r12 == 4) {
          iVar1 = 0x20;
        }
        *param_3 = (int)*(short *)((int)iVar1 + self);
        *param_4 = *(short *)((int)self + iVar1 + 2);
        if (*param_4 == 1) {
          iVar2 = 0;
          *param_5 = *(undefined2 *)((int)self + iVar1 + 6);
          *param_6 = *(undefined4 *)((int)self + iVar1 + 8);
          *param_7 = *(undefined4 *)((int)self + iVar1 + 0xc);
          *param_8 = *(undefined4 *)((int)self + iVar1 + 0x10);
          *param_9 = *(undefined4 *)((int)self + iVar1 + 0x14);
        }
        else {
          iVar2 = -2;
        }
      }
    }
    else {
      iVar2 = -2;
    }
  }
  return iVar2;
}
