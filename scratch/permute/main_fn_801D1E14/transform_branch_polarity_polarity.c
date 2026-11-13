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
extern s32 LAB_801d2118;
int fn_801D1E14(int param_1,undefined4 param_2)

{
  bool bVar1;
  undefined4 local_88;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  int local_90;
  int iVar9;
  undefined4 uVar10;
  undefined4 *puVar11;
  uint uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  int local_98;
  undefined4 local_94;
  undefined4 *puVar8;
  undefined4 local_8c;
  int iVar2;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined1 auStack_6c[44];
  int local_44;
  int local_40;
  
  puVar11 = *(undefined4 **)(param_1 + 0x1fb8);
  uVar10 = *puVar11;
  iVar4 = fn_801D1BA4(param_1,puVar11 + 0x23,auStack_6c,&local_90);
  if (!(iVar4 != 0)) {
      return iVar2;
  }
      return 0;
      }
      if (*(int *)(param_1 + 0x38) == 3) {
      iVar4 = puVar11[0x29];
      if (iVar4 == 2) {
      iVar9 = *(int *)(puVar11[0x58] + 0x40);
      iVar4 = *(int *)(puVar11[0x58] + 0x44);
      }
      else if ((iVar4 < 2) || (3 < iVar4)) {
      iVar9 = 0;
      iVar4 = 0;
      }
      else {
      iVar9 = *(int *)(puVar11[0x58] + 0x40) + *(int *)(puVar11[0x59] + 0x40);
      iVar4 = *(int *)(puVar11[0x58] + 0x44) + *(int *)(puVar11[0x59] + 0x44);
      }
      }
      else {
      iVar9 = 0;
      iVar4 = 0;
      }
      puVar8 = *(undefined4 **)(local_90 + 0x54);
      memcpy((void *)*puVar8,(void *)puVar11[0x3e3],puVar11[0x3e4]);
      puVar8[1] = puVar11[0x3e4];
      if (*(int *)(param_1 + 0xe40) == 0) {
      local_8c = *(undefined4 *)(param_1 + 0xdec);
      bVar1 = false;
      local_88 = *(undefined4 *)(param_1 + 0xdf0);
      local_84 = *(undefined4 *)(param_1 + 0xdf4);
      local_80 = *(undefined4 *)(param_1 + 0xdf8);
      local_7c = *(undefined4 *)(param_1 + 0xdfc);
      local_78 = *(undefined4 *)(param_1 + 0xe00);
      local_74 = *(undefined4 *)(param_1 + 0xe04);
      local_70 = *(undefined4 *)(param_1 + 0xe08);
      iVar2 = *(int *)(*(int *)(param_1 + 0x1fb8) + 0x74);
      if ((iVar2 != 4) && (iVar2 < 4)) {
      if (iVar2 == 2) {
      bVar1 = true;
      }
      else if (iVar2 > 1) {
      bVar1 = true;
      }
      }
      if ((!bVar1) && (*(int *)(param_1 + 0xa14) != 0)) {
      local_74 = 0;
      }
      fn_801DA1CC(&local_8c,&local_98,&local_94);
      *(undefined4 *)(param_1 + 0xe44) = local_8c;
      *(undefined4 *)(param_1 + 0xe48) = local_88;
      *(undefined4 *)(param_1 + 0xe4c) = local_84;
      *(undefined4 *)(param_1 + 0xe50) = local_80;
      *(undefined4 *)(param_1 + 0xe54) = local_7c;
      *(undefined4 *)(param_1 + 0xe58) = local_78;
      *(undefined4 *)(param_1 + 0xe5c) = local_74;
      *(undefined4 *)(param_1 + 0xe60) = local_70;
      *(int *)(param_1 + 0xe64) = local_98 - *(int *)(param_1 + 0xd88);
      *(undefined4 *)(param_1 + 0xe68) = local_94;
      *(undefined4 *)(param_1 + 0xe40) = 1;
      }
      uVar13 = fn_801DF824();
      iVar2 = fn_801A9744(param_2,0,1);
      iVar5 = fn_801B51BC(uVar10,param_2,auStack_6c);
      iVar6 = fn_801A9744(param_2,0,1);
      uVar12 = iVar6 - iVar2;
      uVar14 = fn_801DF824();
      uVar7 = (uint)uVar14;
      fn_801DBD24(param_1 + puVar11[0x29] * 0x20 + 0x34d8,uVar7,
      (int)((ulonglong)uVar14 >> 0x20) -
      ((int)((ulonglong)uVar13 >> 0x20) + (uint)(uVar7 < (uint)uVar13)),uVar7 - (uint)uVar13
      );
      *(int *)(param_1 + 0x9fc) = *(int *)(param_1 + 0x9fc) + local_44;
      *(int *)(param_1 + 0xa00) = *(int *)(param_1 + 0xa00) + local_40;
      if (iVar5 != -1) {
      if (iVar5 < -1) {
      if (iVar5 == -3) {
      if ((int)uVar12 < 1) {
      iVar2 = fn_801CEB3C(param_1,0xfffffffd);
      }
      else {
      iVar2 = 0;
      }
      goto LAB_801d2118;
      }
      if (-4 < iVar5) {
      if ((int)uVar12 < 1) {
      iVar2 = fn_801CEB3C(param_1,0xfffffffe);
      }
      else {
      iVar2 = 0;
      }
      goto LAB_801d2118;
      }
      }
      else if (iVar5 < 1) {
      iVar2 = 0;
      goto LAB_801d2118;
      }
      }
      iVar2 = fn_801CEB3C(param_1,0xff000f06);
      LAB_801d2118:
      fn_801CCAD8(param_1,*(undefined4 *)(param_1 + 0x1fc0),uVar12);
      uVar7 = *(uint *)(param_1 + 0x9a4);
      *(uint *)(param_1 + 0x9a4) = uVar7 + uVar12;
      *(uint *)(param_1 + 0x9a0) =
      *(int *)(param_1 + 0x9a0) + ((int)uVar12 >> 0x1f) + (uint)CARRY4(uVar7,uVar12);
      if (iVar2 == 0) {
      if ((int)uVar12 < 1) {
      if (puVar11[0x5a] == 0) {
      fn_801D6414(local_90);
      }
      }
      else {
      fn_801D654C(param_1,0);
      uVar3 = *(undefined4 *)(param_1 + 0xdec);
      *(undefined4 *)(local_90 + 0xc) = *(undefined4 *)(param_1 + 0xde8);
      *(undefined4 *)(local_90 + 0x10) = uVar3;
      uVar3 = *(undefined4 *)(param_1 + 0xdf4);
      *(undefined4 *)(local_90 + 0x14) = *(undefined4 *)(param_1 + 0xdf0);
      *(undefined4 *)(local_90 + 0x18) = uVar3;
      uVar3 = *(undefined4 *)(param_1 + 0xdfc);
      *(undefined4 *)(local_90 + 0x1c) = *(undefined4 *)(param_1 + 0xdf8);
      *(undefined4 *)(local_90 + 0x20) = uVar3;
      uVar3 = *(undefined4 *)(param_1 + 0xe04);
      *(undefined4 *)(local_90 + 0x24) = *(undefined4 *)(param_1 + 0xe00);
      *(undefined4 *)(local_90 + 0x28) = uVar3;
      uVar3 = *(undefined4 *)(param_1 + 0xe0c);
      *(undefined4 *)(local_90 + 0x2c) = *(undefined4 *)(param_1 + 0xe08);
      *(undefined4 *)(local_90 + 0x30) = uVar3;
      *(undefined4 *)(local_90 + 0x34) = *(undefined4 *)(param_1 + 0xe10);
      *(undefined4 *)(local_90 + 0x3c) = *(undefined4 *)(local_90 + 0x34);
      *(int *)(local_90 + 0x38) =
      *(int *)(param_1 + 0xe8c) + (*(int *)(local_90 + 0x30) - *(int *)(param_1 + 0xe64));
      *(undefined4 *)(local_90 + 0x4c) = *(undefined4 *)(local_90 + 0x30);
      *(int *)(local_90 + 0x50) = *(int *)(local_90 + 0x30) + *(int *)(param_1 + 0xe8c);
      if (*(int *)(param_1 + 0xfac) < *(int *)(local_90 + 0x38)) {
      *(int *)(param_1 + 0xfac) = *(int *)(local_90 + 0x38);
      *(undefined4 *)(param_1 + 0xfb0) = *(undefined4 *)(local_90 + 0x3c);
      }
      *(undefined4 *)(local_90 + 0x48) = puVar11[0x22];
      *(int *)(local_90 + 0x40) = local_44 + iVar9 + puVar11[0x5d];
      *(int *)(local_90 + 0x44) = local_40 + iVar4;
      if ((puVar11[0x31] == 3) || (puVar11[0x5a] != 0)) {
      puVar11[0x5a] = 0;
      }
      else {
      puVar11[0x5a] = local_90;
      }
      puVar11[0x5b] = 0;
      puVar11[0x5c] = 0;
      if (puVar11[0x5a] == 0) {
      if ((*(int *)(param_1 + 0x38) == 3) && ((puVar11[0x29] == 1 || (puVar11[0x29] == 2)))) {
      fn_801D63EC(local_90);
      }
      else {
      fn_801D6400(local_90);
      }
      fn_801B765C(uVar10,param_1 + 0x958,param_1 + 0x95c);
      puVar11[0x21] = 0;
      }
      fn_801D7394(param_1,1,puVar11[0x29]);
      }
      iVar2 = 0;
      }
      else {
      fn_801D6414(local_90);
}
