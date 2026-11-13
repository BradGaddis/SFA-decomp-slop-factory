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
undefined4 fn_8017EC40(int param_1,uint param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  
  iVar1 = fn_8017C4E4();
  *(uint *)(param_1 + 0x18) = param_2;
  puVar6 = (undefined4 *)(param_1 + iVar1 * 4 + 0x20);
  while( true ) {
    puVar4 = (undefined4 *)*puVar6;
    if (param_2 == puVar4[2]) break;
    puVar6 = puVar4;
    if (param_2 <= (uint)puVar4[6]) {
      puVar6 = puVar4 + 1;
    }
  }
  puVar2 = (undefined4 *)(param_1 + 0x10);
  if (!(puVar4 == puVar2)) {
      return uVar3;
  }
      uVar3 = 0;
      }
      else {
      if ((undefined4 *)*puVar4 == puVar2) {
      *puVar6 = puVar4[1];
      }
      else if ((undefined4 *)puVar4[1] == puVar2) {
      *puVar6 = (unsigned int) ((undefined4 *)*puVar4);
      }
      else {
      puVar5 = puVar4 + 1;
      do {
      puVar7 = puVar5;
      puVar5 = (undefined4 *)*puVar7;
      } while ((undefined4 *)*puVar5 != puVar2);
      *puVar7 = puVar5[1];
      *puVar5 = *puVar4;
      puVar5[1] = puVar4[1];
      *puVar6 = (unsigned int) (puVar5);
      }
      uVar3 = 1;
      *puVar4 = *(undefined4 *)(param_1 + 4);
      *(undefined4 **)(param_1 + 4) = puVar4;
      *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + -1;
}
