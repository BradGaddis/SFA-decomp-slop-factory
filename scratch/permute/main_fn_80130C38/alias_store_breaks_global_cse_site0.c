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
extern u32 LAB_80130d9c;
void fn_80130C38(undefined4 param_1,undefined4 param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int iVar4;
  int unaff_r13;
  uint uVar5;
  uint uVar6;
  undefined4 local_2c;
  undefined4 local_28;
  undefined1 auStack_24 [24];
  
  fn_80134600(&local_28,&local_2c);
  fn_801F7320(auStack_24,unaff_r13 + -0x7978,param_1);
  uVar5 = 0;
  *((s32 *) &piVar2) = param_3;
  if (param_3 != (int *)0x0) {
    for (; *piVar2 != 0; piVar2 = piVar2 + 1) {
      uVar5 = uVar5 + 1;
    }
  }
  piVar2 = (int *)fn_8012EE04((uVar5 + 2) * 4,1);
  *piVar2 = (int)auStack_24;
  param_3 = param_3 + 1;
  piVar3 = piVar2 + 1;
  iVar4 = uVar5 + 1;
  if (1 < iVar4) {
    uVar6 = uVar5 >> 3;
    if (uVar6 != 0) {
      do {
        *piVar3 = param_3[-1];
        piVar3[1] = *param_3;
        piVar3[2] = param_3[1];
        piVar3[3] = param_3[2];
        piVar3[4] = param_3[3];
        piVar3[5] = param_3[4];
        piVar3[6] = param_3[5];
        piVar1 = param_3 + 6;
        param_3 = param_3 + 8;
        piVar3[7] = *piVar1;
        piVar3 = piVar3 + 8;
        uVar6 = uVar6 - 1;
      } while (uVar6 != 0);
      uVar5 = uVar5 & 7;
      if (uVar5 == 0) goto LAB_80130d9c;
    }
    do {
      piVar1 = param_3 + -1;
      param_3 = param_3 + 1;
      *piVar3 = *piVar1;
      piVar3 = piVar3 + 1;
      uVar5 = uVar5 - 1;
    } while (uVar5 != 0);
  }
LAB_80130d9c:
  fn_801307B4(0xffffffff,param_2,local_28,local_2c,0,iVar4,piVar2);
  return;
}
