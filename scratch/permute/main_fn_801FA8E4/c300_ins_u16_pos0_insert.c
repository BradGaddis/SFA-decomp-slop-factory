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
void fn_801FA8E4(int *param_1,int *param_2)

{
    u16 s0;
  char cVar1;
  uint uVar2;
  int *piVar3;
  int iVar4;
  
  uVar2 = (uint)param_2 & 3;
  if (((uint)param_1 & 3) == uVar2) {
    if (uVar2 != 0) {
      cVar1 = *(char *)param_2;
      *(char *)param_1 = cVar1;
      if (cVar1 == '\0') {
        return;
      }
      for (iVar4 = 3 - uVar2; iVar4 != 0; iVar4 = iVar4 + -1) {
        param_2 = (int *)((int)param_2 + 1);
        cVar1 = *(char *)param_2;
        param_1 = (int *)((int)param_1 + 1);
        *(char *)param_1 = cVar1;
        if (cVar1 == '\0') {
          return;
        }
      }
      param_1 = (int *)((int)param_1 + 1);
      param_2 = (int *)((int)param_2 + 1);
    }
    iVar4 = *param_2;
    if ((iVar4 + 0xfefefeffU & 0x80808080) == 0) {
      piVar3 = param_1 + -1;
      do {
        param_1 = piVar3;
        piVar3 = param_1 + 1;
        *piVar3 = iVar4;
        param_2 = param_2 + 1;
        iVar4 = *param_2;
      } while ((iVar4 + 0xfefefeffU & 0x80808080) == 0);
      param_1 = param_1 + 2;
    }
  }
  cVar1 = *(char *)param_2;
  *(char *)param_1 = cVar1;
  if (cVar1 != '\0') {
    do {
      param_2 = (int *)((int)param_2 + 1);
      cVar1 = *(char *)param_2;
      param_1 = (int *)((int)param_1 + 1);
      *(char *)param_1 = cVar1;
    } while (cVar1 != '\0');
    return;
  }
  return;
}
