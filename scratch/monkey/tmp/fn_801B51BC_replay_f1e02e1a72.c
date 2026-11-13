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
undefined4 fn_801B51BC(int param_1,undefined4 param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  undefined1 auStack_38 [36];
  
  iVar3 = fn_801B73DC();
  if (iVar3 == 0) {
    fn_801DF934(auStack_38);
    fn_801BCF9C();
    fn_801B0760();
    if (*(int *)(param_1 + 0x358) == 2) {
      uVar4 = fn_801BE2D4(param_1,param_2,param_3);
    }
    else {
      iVar7 = *(int *)(param_1 + 0x25c);
      iVar3 = *(int *)(param_1 + 0x260);
      uVar4 = param_3[1];
      *(undefined4 *)(param_1 + 0x264) = *param_3;
      *(undefined4 *)(param_1 + 0x268) = uVar4;
      uVar4 = param_3[3];
      *(undefined4 *)(param_1 + 0x26c) = param_3[2];
      *(undefined4 *)(param_1 + 0x270) = uVar4;
      uVar4 = param_3[5];
      *(undefined4 *)(param_1 + 0x274) = param_3[4];
      *(undefined4 *)(param_1 + 0x278) = uVar4;
      uVar4 = param_3[7];
      *(undefined4 *)(param_1 + 0x27c) = param_3[6];
      *(undefined4 *)(param_1 + 0x280) = uVar4;
      uVar4 = param_3[9];
      *(undefined4 *)(param_1 + 0x284) = param_3[8];
      *(undefined4 *)(param_1 + 0x288) = uVar4;
      uVar4 = param_3[0xb];
      *(undefined4 *)(param_1 + 0x28c) = param_3[10];
      *(undefined4 *)(param_1 + 0x290) = uVar4;
      fn_801BCFC8(param_1);
      fn_801B2F90(param_1);
      fn_801B2F70(param_1);
      fn_801B2F6C(param_1);
      uVar4 = fn_801B57C8(param_1,param_2);
      fn_801BCFC4(param_1);
      puVar5 = (undefined4 *)(param_1 + 0x1cc);
      puVar6 = (undefined4 *)(param_3[9] + -4);
      iVar8 = 0x10;
      do {
        puVar1 = puVar5 + 1;
        puVar5 = puVar5 + 2;
        uVar2 = *puVar5;
        puVar6[1] = *puVar1;
        puVar6 = puVar6 + 2;
        *puVar6 = uVar2;
        iVar8 = iVar8 + -1;
      } while (iVar8 != 0);
      param_3[10] = *(int *)(param_1 + 0x25c) - iVar7;
      param_3[0xb] = *(int *)(param_1 + 0x260) - iVar3;
      fn_801DF900(auStack_38);
    }
  }
  else {
    uVar4 = fn_801B4FC4(0,0xff030209);
  }
  return uVar4;
}
