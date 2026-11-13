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
extern u32 LAB_80190888;
undefined4 fn_801907F8(int param_1,undefined4 param_2)

{
  int iVar1;
  size_t sVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  char *__s;
  
  __s = (char *)(param_1 + 0x1400);
  iVar5 = param_1 + *(int *)(param_1 + 0x1600) * 0x28;
  fn_8019094C(param_1,param_2,0,__s);
  sVar2 = strlen(__s);
  if (sVar2 == 0) {
    uVar3 = 0;
  }
  else {
    *((s32 *) &iVar1) = param_1;
    for (iVar6 = 0; iVar6 < *(int *)(param_1 + 0x1600); iVar6 = iVar6 + 1) {
      iVar4 = fn_801FA700(iVar1,__s);
      if (iVar4 == 0) {
        iVar1 = param_1 + iVar6 * 0x28;
        goto LAB_80190888;
      }
      iVar1 = iVar1 + 0x28;
    }
    iVar1 = 0;
LAB_80190888:
    if (iVar1 == 0) {
      fn_801FA8E4(iVar5,__s);
      *(undefined4 *)(iVar5 + 0x20) = param_2;
      fn_8019094C(param_1,param_2,1,__s);
      if ((*__s == '=') && (*(char *)(param_1 + 0x1401) == '\0')) {
        *(undefined4 *)(iVar5 + 0x24) = 0;
        while (iVar1 = fn_8019094C(param_1,param_2,*(int *)(iVar5 + 0x24) + 2,__s), iVar1 != 0) {
          *(int *)(iVar5 + 0x24) = *(int *)(iVar5 + 0x24) + 1;
        }
        *(int *)(param_1 + 0x1600) = *(int *)(param_1 + 0x1600) + 1;
        if (*(int *)(param_1 + 0x1600) == 0x80) {
          exit(-1);
        }
        uVar3 = 0;
      }
      else {
        uVar3 = 2;
      }
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}
