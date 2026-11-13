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
int * fn_8017F250(int param_1,undefined4 param_2,int param_3)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  
  piVar6 = *(int **)(param_1 + 0x44);
  piVar5 = piVar6;
  if (*(int *)(param_1 + 0x88) != *(int *)(param_1 + 0x84)) {
    piVar5 = *(int **)(param_1 + 4);
    *(int *)piVar5[1] = *piVar5;
    *(int *)(*piVar5 + 4) = piVar5[1];
    *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + 1;
  }
  if (piVar5 == (int *)0x0) {
    piVar5 = (int *)(param_1 + 0x44);
  }
  else {
    iVar3 = *(int *)(param_3 + 8);
    piVar5[3] = *(int *)(param_3 + 4);
    uVar1 = *(undefined2 *)(param_3 + 0xc);
    piVar5[4] = iVar3;
    uVar2 = *(undefined2 *)(param_3 + 0xe);
    *(undefined2 *)(piVar5 + 5) = uVar1;
    iVar3 = *(int *)(param_3 + 0x10);
    *(undefined2 *)((int)piVar5 + 0x16) = uVar2;
    iVar4 = *(int *)(param_3 + 0x14);
    piVar5[6] = iVar3;
    iVar3 = *(int *)(param_3 + 0x18);
    piVar5[7] = iVar4;
    iVar4 = *(int *)(param_3 + 0x1c);
    piVar5[8] = iVar3;
    uVar1 = *(undefined2 *)(param_3 + 0x20);
    piVar5[9] = iVar4;
    uVar2 = *(undefined2 *)(param_3 + 0x22);
    *(undefined2 *)(piVar5 + 10) = uVar1;
    iVar3 = *(int *)(param_3 + 0x24);
    *(undefined2 *)((int)piVar5 + 0x2a) = uVar2;
    iVar4 = *(int *)(param_3 + 0x28);
    piVar5[0xb] = iVar3;
    iVar3 = *(int *)(param_3 + 0x2c);
    piVar5[0xc] = iVar4;
    iVar4 = *(int *)(param_3 + 0x30);
    piVar5[0xd] = iVar3;
    iVar3 = *(int *)(param_3 + 0x34);
    piVar5[0xe] = iVar4;
    piVar5[0xf] = iVar3;
    *piVar5 = (int)piVar6;
    piVar5[1] = piVar6[1];
    *(int **)piVar6[1] = piVar5;
    piVar6[1] = (int)piVar5;
  }
  iVar3 = fn_8017EE04(param_1 + 0x90,param_2,piVar5 + 2);
  if (iVar3 == 0) {
    if (*(int *)(param_1 + 0x88) != 0) {
      *(int *)piVar5[1] = *piVar5;
      *(int *)(*piVar5 + 4) = piVar5[1];
      iVar3 = *(int *)(param_1 + 4);
      *piVar5 = iVar3;
      piVar5[1] = *(int *)(iVar3 + 4);
      **(undefined4 **)(iVar3 + 4) = (unsigned int) (piVar5);
      *(int **)(iVar3 + 4) = piVar5;
      *(int *)(param_1 + 0x88) = *(int *)(param_1 + 0x88) + -1;
    }
    piVar5 = (int *)0x0;
  }
  else {
    piVar5 = piVar5 + 2;
  }
  return piVar5;
}
