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
undefined4 fn_801D5984(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int *piVar4;
  
  iVar1 = fn_801CEA44();
  if (iVar1 == 0) {
    iVar1 = *(int *)(param_1 + 0x1fb8);
    piVar4 = (int *)(iVar1 + 0xf80);
    if (((param_2 == 0) || (param_3 == 0)) || (param_4 == 0)) {
      uVar2 = 0;
      *piVar4 = 0;
      *(undefined4 *)(iVar1 + 0xf84) = 0;
      *(undefined4 *)(iVar1 + 0xf88) = 0;
      *(undefined4 *)(iVar1 + 0xf8c) = 0;
      *(undefined4 *)(iVar1 + 0xf90) = 0;
      *(undefined4 *)(iVar1 + 0xf94) = 0;
      *(undefined4 *)(iVar1 + 0xf98) = 0;
      *(undefined4 *)(iVar1 + 0xf9c) = 0;
      *(undefined4 *)(iVar1 + 4000) = 0;
      *(undefined4 *)(iVar1 + 0xfa4) = 0;
      *(undefined4 *)(iVar1 + 0xfa8) = 0;
      *(undefined4 *)(iVar1 + 0xfac) = 0;
      *(undefined4 *)(iVar1 + 0xfb0) = 0;
      *(undefined4 *)(iVar1 + 0xfb4) = 0;
      *(undefined4 *)(iVar1 + 0xfb8) = 0;
      *(undefined4 *)(iVar1 + 0xfbc) = 0;
      *(undefined4 *)(iVar1 + 0xfc0) = 0;
      *(undefined4 *)(iVar1 + 0xfc4) = 0;
      *(undefined4 *)(iVar1 + 0xfc8) = 0;
      *(undefined4 *)(iVar1 + 0xfcc) = 0;
      *(undefined4 *)(iVar1 + 0xfd0) = 0;
      *(undefined4 *)(iVar1 + 0xfd4) = 0;
      *(undefined4 *)(iVar1 + 0xfd8) = 0;
      *(undefined4 *)(iVar1 + 0xfdc) = 0;
      *(undefined4 *)(iVar1 + 0xfe0) = 0;
      *(undefined4 *)(iVar1 + 0xfe4) = 0;
      *(undefined4 *)(iVar1 + 0xfe8) = 0;
      *(undefined4 *)(iVar1 + 0xfec) = 0;
      *(undefined4 *)(iVar1 + 0xff0) = 0;
      *(undefined4 *)(iVar1 + 0xff4) = 0;
      *(undefined4 *)(iVar1 + 0xff8) = 0;
      *(undefined4 *)(iVar1 + 0xffc) = 0;
      *(undefined4 *)(iVar1 + 0x1000) = 0;
      *(undefined4 *)(iVar1 + 0x1004) = 0;
      *(undefined4 *)(iVar1 + 0x1008) = 0;
      *(undefined4 *)(iVar1 + 0x100c) = 0;
      *(undefined4 *)(iVar1 + 0x1010) = 0;
    }
    else if (param_3 < *(int *)(param_1 + 0x2c) + 3) {
      uVar2 = fn_801CEB3C(param_1,0xff000f1d);
    }
    else {
      *piVar4 = param_2;
      iVar3 = 0;
      *(int *)(iVar1 + 0xf84) = param_3;
      *(int *)(iVar1 + 0xf88) = param_4;
      *(int *)(iVar1 + 0xf8c) = param_2;
      *(undefined4 *)(iVar1 + 0xf90) = 0;
      while( true ) {
        param_2 = param_2 + param_4;
        iVar1 = 0x10;
        if (param_3 + -1 < 0x10) {
          iVar1 = param_3 + -1;
        }
        if ((iVar1 <= iVar3) != 0) break;
        piVar4[5] = param_2;
        iVar3 = iVar3 + 1;
        piVar4[6] = 0;
        piVar4 = piVar4 + 2;
      }
      uVar2 = 0;
    }
  }
  else {
    uVar2 = fn_801CEB3C(0,0xff000185);
  }
  return uVar2;
}
