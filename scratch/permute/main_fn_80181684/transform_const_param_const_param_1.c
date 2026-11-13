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
int * fn_80181684(int const *param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int *piVar5;
  
  piVar5 = (int *)*param_1;
  uVar1 = param_2 + 0x20;
  while( true ) {
    if (piVar5 == param_1) {
      return (int *)0x0;
    }
    if (uVar1 <= (uint)piVar5[2]) break;
    piVar5 = (int *)*piVar5;
  }
  if (param_2 + 0x40U < (uint)piVar5[2]) {
    iVar4 = *piVar5;
    *(int *)((int)piVar5 + param_2 + 0x20) = iVar4;
    *(undefined4 *)((int)piVar5 + param_2 + 0x24) = *(undefined4 *)(iVar4 + 4);
    iVar2 = (int)piVar5 + param_2 + 0x20;
    **(int **)(iVar4 + 4) = iVar2;
    *(int *)(iVar4 + 4) = iVar2;
    *(uint *)((int)piVar5 + param_2 + 0x28) = piVar5[2] - uVar1;
    piVar5[2] = uVar1;
  }
  *(int *)piVar5[1] = *piVar5;
  *(int *)(*piVar5 + 4) = piVar5[1];
  for (piVar3 = (int *)param_1[8]; (piVar3 != param_1 + 8 && (piVar3 <= piVar5));
      piVar3 = (int *)*piVar3) {
  }
  *piVar5 = (int)piVar3;
  piVar5[1] = piVar3[1];
  *(int **)piVar3[1] = piVar5;
  piVar3[1] = (int)piVar5;
  return piVar5 + 8;
}
