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
void fn_801DF4C0(undefined4 * __restrict param_1, undefined4 * __restrict param_2, uint param_3) {
    undefined4 *self = param_1;
  undefined4 *puVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  
  iVar3 = (param_3 & 0xf) + 1;
  while( true ) {
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) break;
    uVar2 = *param_2;
    param_2 = param_2 + 1;
    *self = uVar2;
    self = self + 1;
  }
  iVar3 = (param_3 >> 4) + 1;
  while( true ) {
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) break;
    uVar2 = param_2[1];
    uVar5 = param_2[3];
    uVar4 = param_2[2];
    *self = *param_2;
    self[1] = uVar2;
    self[2] = uVar4;
    self[3] = uVar5;
    uVar2 = param_2[5];
    uVar4 = param_2[6];
    uVar5 = param_2[7];
    self[4] = param_2[4];
    self[5] = uVar2;
    self[6] = uVar4;
    self[7] = uVar5;
    uVar2 = param_2[9];
    uVar4 = param_2[10];
    uVar5 = param_2[0xb];
    self[8] = param_2[8];
    self[9] = uVar2;
    self[10] = uVar4;
    self[0xb] = uVar5;
    puVar1 = param_2 + 0xc;
    uVar2 = param_2[0xd];
    uVar4 = param_2[0xe];
    uVar5 = param_2[0xf];
    param_2 = param_2 + 0x10;
    self[0xc] = *puVar1;
    self[0xd] = uVar2;
    self[0xe] = uVar4;
    self[0xf] = uVar5;
    self = self + 0x10;
  }
  return;
}
