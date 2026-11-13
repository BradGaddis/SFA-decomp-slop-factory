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
extern u32 LAB_801f1278;
extern u32 LAB_801f131c;
undefined4 fn_801F10E0(int param_1, undefined4 * __restrict param_2) {
    undefined4 *self = param_2;
  undefined8 *puVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  undefined8 *puVar7;
  int iVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  int iVar11;
  uint uVar12;
  
  iVar11 = **(int **)(param_1 + 0x284);
  uVar6 = *(ushort *)*self >> 6 & 0x1f;
  if ((*(ushort *)*self >> 1 & 1) == 0) {
    puVar9 = (undefined8 *)(iVar11 + uVar6 * -8);
    iVar4 = 0x20 - uVar6;
    uVar6 = 0x20 - iVar4;
    puVar10 = (undefined8 *)(param_1 + iVar4 * 0x10);
    if (iVar4 < 0x20) {
      uVar12 = uVar6 >> 3;
      puVar7 = puVar9;
      if (uVar12 != 0) {
        do {
          *puVar10 = *puVar7;
          puVar10[2] = puVar7[1];
          puVar10[4] = puVar7[2];
          puVar10[6] = puVar7[3];
          puVar10[8] = puVar7[4];
          puVar10[10] = puVar7[5];
          puVar10[0xc] = puVar7[6];
          puVar1 = puVar7 + 7;
          puVar7 = puVar7 + 8;
          puVar10[0xe] = *puVar1;
          puVar10 = puVar10 + 0x10;
          uVar12 = uVar12 - 1;
        } while (uVar12 != 0);
        uVar6 = uVar6 & 7;
        if (uVar6 == 0) goto LAB_801f1278;
      }
      do {
        *puVar10 = *puVar7;
        puVar10 = puVar10 + 2;
        uVar6 = uVar6 - 1;
        puVar7 = puVar7 + 1;
      } while (uVar6 != 0);
    }
  }
  else {
    puVar9 = (undefined8 *)(iVar11 + uVar6 * -0x10);
    iVar4 = 0x20 - uVar6;
    uVar6 = 0x20 - iVar4;
    puVar10 = (undefined8 *)(param_1 + iVar4 * 0x10);
    if (iVar4 < 0x20) {
      uVar12 = uVar6 >> 2;
      puVar7 = puVar9;
      if (uVar12 != 0) {
        do {
          *(undefined4 *)(puVar10 + 1) = *(undefined4 *)(puVar7 + 1);
          *(undefined4 *)((int)puVar10 + 0xc) = *(undefined4 *)((int)puVar7 + 0xc);
          *puVar10 = *puVar7;
          *(undefined4 *)(puVar10 + 3) = *(undefined4 *)(puVar7 + 3);
          *(undefined4 *)((int)puVar10 + 0x1c) = *(undefined4 *)((int)puVar7 + 0x1c);
          puVar10[2] = puVar7[2];
          *(undefined4 *)(puVar10 + 5) = *(undefined4 *)(puVar7 + 5);
          *(undefined4 *)((int)puVar10 + 0x2c) = *(undefined4 *)((int)puVar7 + 0x2c);
          puVar10[4] = puVar7[4];
          *(undefined4 *)(puVar10 + 7) = *(undefined4 *)(puVar7 + 7);
          *(undefined4 *)((int)puVar10 + 0x3c) = *(undefined4 *)((int)puVar7 + 0x3c);
          puVar1 = puVar7 + 6;
          puVar7 = puVar7 + 8;
          puVar10[6] = *puVar1;
          puVar10 = puVar10 + 8;
          uVar12 = uVar12 - 1;
        } while (uVar12 != 0);
        uVar6 = uVar6 & 3;
        if (uVar6 == 0) goto LAB_801f1278;
      }
      do {
        *(undefined4 *)(puVar10 + 1) = *(undefined4 *)(puVar7 + 1);
        *(undefined4 *)((int)puVar10 + 0xc) = *(undefined4 *)((int)puVar7 + 0xc);
        *puVar10 = *puVar7;
        puVar10 = puVar10 + 2;
        uVar6 = uVar6 - 1;
        puVar7 = puVar7 + 2;
      } while (uVar6 != 0);
    }
  }
LAB_801f1278:
  iVar4 = 0x20 - ((int)(uint)*(ushort *)*self >> 0xb);
  puVar5 = (undefined4 *)((int)puVar9 + ((int)(uint)*(ushort *)*self >> 0xb) * -4);
  uVar6 = 0x20 - iVar4;
  iVar8 = param_1 + iVar4 * 4;
  if (iVar4 < 0x20) {
    uVar12 = uVar6 >> 3;
    if (uVar12 != 0) {
      do {
        *(undefined4 *)(iVar8 + 0x200) = *puVar5;
        *(undefined4 *)(iVar8 + 0x204) = puVar5[1];
        *(undefined4 *)(iVar8 + 0x208) = puVar5[2];
        *(undefined4 *)(iVar8 + 0x20c) = puVar5[3];
        *(undefined4 *)(iVar8 + 0x210) = puVar5[4];
        *(undefined4 *)(iVar8 + 0x214) = puVar5[5];
        *(undefined4 *)(iVar8 + 0x218) = puVar5[6];
        puVar2 = puVar5 + 7;
        puVar5 = puVar5 + 8;
        *(undefined4 *)(iVar8 + 0x21c) = *puVar2;
        iVar8 = iVar8 + 0x20;
        uVar12 = uVar12 - 1;
      } while (uVar12 != 0);
      uVar6 = uVar6 & 7;
      if (uVar6 == 0) goto LAB_801f131c;
    }
    do {
      uVar3 = *puVar5;
      puVar5 = puVar5 + 1;
      *(undefined4 *)(iVar8 + 0x200) = uVar3;
      iVar8 = iVar8 + 4;
      uVar6 = uVar6 - 1;
    } while (uVar6 != 0);
  }
LAB_801f131c:
  *(int *)(param_1 + 0x284) = iVar11;
  return *(undefined4 *)(iVar11 + 4);
}
