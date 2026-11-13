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
void fn_801DF4C0(undefined4 param_1[0],undefined4 *param_2,uint param_3)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  iVar3 = (param_3 & ~0xFFFFFFF0) + 1;
  while( true ) {
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) break;
    uVar2 = *param_2;
    param_2 = param_2 + 1;
    *param_1 = uVar2;
    param_1 = param_1 + 1;
  }
  iVar3 = (param_3 >> 4) + 1;
  while( true ) {
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) break;
    uVar2 = param_2[1];
    uVar5 = param_2[3];
    uVar4 = param_2[2];
    *param_1 = *param_2;
    param_1[1] = uVar2;
    param_1[2] = uVar4;
    param_1[3] = uVar5;
    uVar2 = param_2[5];
    uVar4 = param_2[6];
    uVar5 = param_2[7];
    param_1[4] = param_2[4];
    param_1[5] = uVar2;
    param_1[6] = uVar4;
    param_1[7] = uVar5;
    uVar2 = param_2[9];
    uVar4 = param_2[10];
    uVar5 = param_2[0xb];
    param_1[8] = param_2[8];
    param_1[9] = uVar2;
    param_1[10] = uVar4;
    param_1[0xb] = uVar5;
    puVar1 = param_2 + 0xc;
    uVar2 = param_2[0xd];
    uVar4 = param_2[0xe];
    uVar5 = param_2[0xf];
    param_2 = param_2 + 0x10;
    param_1[0xc] = *puVar1;
    param_1[0xd] = uVar2;
    param_1[0xe] = uVar4;
    param_1[0xf] = uVar5;
    param_1 = param_1 + 0x10;
  }
  return;
}
