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
extern u32 DAT_8037eeec;
extern volatile $s32 $lbl_8037EEE0;
extern s32 lbl_8037EEE8;
undefined4 fn_801DA92C(int param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 extraout_r4;
  uint uVar2;
  uint uVar3;
  
  uVar3 = *(uint *)(param_1 + 0x158);
  uVar2 = *(uint *)(param_1 + 0x15c);
  if ((uVar3 ^ 0x80000000) < 0x80000000) {
    uVar1 = 0xffffffff;
  }
  else {
    __div2i((int)((ulonglong)uVar2 * (ulonglong)param_2 >> 0x20) + uVar3 * param_2 +
            uVar2 * ((int)param_2 >> 0x1f),uVar2 * param_2,0,90000);
    uVar1 = extraout_r4;
    lbl_8037EEE0 = extraout_r4;
    lbl_8037EEE8 = uVar3;
    DAT_8037eeec = uVar2;
  }
  return uVar1;
}
