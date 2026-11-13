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
void fn_801F201C(undefined4 * __restrict param_1, int * __restrict param_2) {
    undefined4 *self = param_1;
  int *piVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint *puVar5;
  uint uVar6;
  bool bVar7;
  uint uVar8;
  uint *puVar9;
  
  puVar9 = (uint *)(param_2 + -2);
  uVar8 = param_2[-2] & 0xfffffff8;
  *puVar9 = param_2[-2] & 0xfffffffd;
  puVar5 = (uint *)((int)uVar8 + puVar9);
  piVar1 = (int *)(param_2[-1] & 0xfffffffe);
  *puVar5 = *puVar5 & 0xfffffffb;
  puVar5[-1] = uVar8;
  iVar2 = (piVar1[3] & 0xfffffff8U) - 4;
  if (*(int *)((int)piVar1 + iVar2) == 0) {
    *(uint **)((int)piVar1 + iVar2) = puVar9;
    *param_2 = (int)puVar9;
    param_2[9] = (int)puVar9;
  }
  else {
    *param_2 = *(int *)(*(int *)((int)piVar1 + iVar2) + 8);
    *(uint **)(*param_2 + 0xc) = puVar9;
    param_2[1] = *(int *)((int)piVar1 + iVar2);
    *(uint **)(*(int *)((int)piVar1 + iVar2) + 8) = puVar9;
    *(uint **)((int)piVar1 + iVar2) = puVar9;
    puVar5 = *(uint **)((int)piVar1 + iVar2);
    if (((puVar5[0] & 4) == 0) && (uVar8 = puVar5[-1], (uVar8 & 2) == 0)) {
      puVar9 = (uint *)((int)puVar5 - uVar8);
      *puVar9 = puVar9[0] & 7;
      *puVar9 = *puVar9 | uVar8 + (*puVar5 & 0xfffffff8) & 0xfffffff8;
      if ((*puVar9 & 2) == 0) {
        iVar4 = uVar8 + (*puVar5 & 0xfffffff8);
        *(int *)((int)puVar9 + iVar4 + -4) = iVar4;
      }
      if (*(uint **)((int)piVar1 + iVar2) == puVar5) {
        *(uint *)((int)piVar1 + iVar2) = (*(uint **)((int)piVar1 + iVar2))[3];
      }
      *(uint *)(puVar5[3] + 8) = puVar5[2];
      *(uint *)(*(int *)(puVar5[3] + 8) + 0xc) = puVar5[3];
      puVar5 = puVar9;
    }
    *(uint **)((int)piVar1 + iVar2) = puVar5;
    puVar9 = *(uint **)((int)piVar1 + iVar2);
    uVar8 = *puVar9 & 0xfffffff8;
    puVar5 = (uint *)((int)puVar9 + uVar8);
    uVar6 = *puVar5;
    if ((uVar6 & 2) == 0) {
      *puVar9 = *puVar9 & 7;
      uVar8 = uVar8 + (uVar6 & 0xfffffff8);
      *puVar9 = *puVar9 | uVar8;
      if ((*puVar9 & 2) == 0) {
        *(uint *)((int)puVar9 + (uVar8 - 4)) = uVar8;
      }
      if ((*puVar9 & 2) == 0) {
        *(uint *)((int)puVar9 + uVar8) = *(uint *)((int)puVar9 + uVar8) & 0xfffffffb;
      }
      else {
        *(uint *)((int)puVar9 + uVar8) = *(uint *)((int)puVar9 + uVar8) | 4;
      }
      if (*(uint **)((int)piVar1 + iVar2) == puVar5) {
        *(uint *)((int)piVar1 + iVar2) = (*(uint **)((int)piVar1 + iVar2))[3];
      }
      if (*(uint **)((int)piVar1 + iVar2) == puVar5) {
        *(undefined4 *)((int)piVar1 + iVar2) = 0;
      }
      *(uint *)(puVar5[3] + 8) = puVar5[2];
      *(uint *)(puVar5[2] + 0xc) = puVar5[3];
    }
  }
  uVar8 = **(uint **)((int)piVar1 + iVar2) & 0xfffffff8;
  if ((uint)piVar1[2] < uVar8) {
    piVar1[2] = uVar8;
  }
  *((s32 *) &bVar7) = false;
  if (((piVar1[4] & 2U) == 0) && ((piVar1[4] & 0xfffffff8U) == (piVar1[3] & 0xfffffff8U) - 0x18)) {
    bVar7 = true;
  }
  if (bVar7) {
    piVar3 = (int *)piVar1[1];
    if (piVar3 == piVar1) {
      piVar3 = (int *)0x0;
    }
    if ((int *)*self == piVar1) {
      *self = (unsigned int) (piVar3);
    }
    if (piVar3 != (int *)0x0) {
      *piVar3 = *piVar1;
      *(int **)(*piVar3 + 4) = piVar3;
    }
    piVar1[1] = 0;
    *piVar1 = 0;
    fn_801F1760(piVar1);
  }
  return;
}
