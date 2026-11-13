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
extern u32 DAT_80335924;
extern u32 DAT_80335928;
extern u32 DAT_80335930;
extern u32 DAT_8033593c;
extern u32 DAT_80335940;
extern s32 lbl_803358E8;
undefined4 fn_80194BD4(int param_1,int param_2,int param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  if ((param_1 < 0) || (0xf < param_1)) {
    uVar1 = 0xffffffff;
  }
  else if ((&DAT_80335924)[param_1 * 0x17] == -1) {
    uVar1 = 0xffffffff;
  }
  else {
    if (!(param_3 == 1)) {
      return uVar1;
  }
      iVar2 = param_2 + (&DAT_80335930)[param_1 * 0x17];
      }
      else if (param_3 < 1) {
      iVar2 = param_2;
      if (param_3 < 0) {
      iVar2 = 0;
      }
      }
      else {
      iVar2 = 0;
      if (param_3 < 3) {
      iVar2 = fn_801952E4();
      iVar2 = param_2 + iVar2;
      }
      }
      if ((*(int *)(&DAT_80335940 + param_1 * 0x5c) < 2) &&
      (-1 < *(int *)(&DAT_80335940 + param_1 * 0x5c))) {
      if ((&DAT_8033593c)[param_1 * 0x17] == 1) {
      return 0xffffffff;
      }
      (&DAT_8033593c)[param_1 * 0x17] = 1;
      iVar3 = fn_8013C994(&lbl_803358E8 + param_1 * 0x5c,iVar2,(&DAT_80335928)[param_1 * 0x17]);
      (&DAT_8033593c)[param_1 * 0x17] = 0;
      if (iVar3 < 0) {
      return 0xffffffff;
      }
      }
      (&DAT_80335930)[param_1 * 0x17] = iVar2;
      uVar1 = (&DAT_80335930)[param_1 * 0x17];
}
