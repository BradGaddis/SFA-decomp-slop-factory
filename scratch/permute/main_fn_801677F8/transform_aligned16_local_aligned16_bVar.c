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
extern s32 LAB_80167b14;
extern u8 lbl_8038AC80;
extern u8 lbl_8038AC8C;
undefined4 fn_801677F8(int param_1,int param_2)

{
  byte *pbVar1;
  byte bVar2;
  byte __attribute__((aligned(16))) bVar3;
  char cVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  ushort *puVar7;
  undefined4 *puVar8;
  short sVar9;
  ushort uVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  byte *pbVar16;
  ushort uVar17;
  ushort uVar18;
  uint uVar19;
  uint uVar20;
  ushort local_1b8[196];
  
  puVar7 = local_1b8 + 4;
  iVar14 = *(int *)(param_1 + 0x24);
  iVar15 = *(int *)(param_1 + 0x60);
  pbVar16 = *(byte **)(iVar14 + 0x210);
  for (sVar9 = 0; sVar9 < 8; sVar9 = sVar9 + 1) {
    cVar4 = *(char *)(iVar14 + sVar9);
    if ((cVar4 < '\0') != 0) {
      uVar5 = *(undefined4 *)(&lbl_8038AC8C);
      uVar6 = *(undefined4 *)(&lbl_8038AC80);
      *(undefined4 *)puVar7 = uVar5;
      *(undefined4 *)(puVar7 + 2) = uVar6;
      *(undefined4 *)(puVar7 + 4) = uVar6;
      *(undefined4 *)(puVar7 + 6) = uVar6;
      *(undefined4 *)(puVar7 + 8) = uVar5;
      *(undefined4 *)(puVar7 + 10) = uVar6;
      *(undefined4 *)(puVar7 + 0xc) = uVar6;
      *(undefined4 *)(puVar7 + 0xe) = uVar6;
      *(undefined4 *)(puVar7 + 0x10) = uVar5;
      *(undefined4 *)(puVar7 + 0x12) = uVar6;
      *(undefined4 *)(puVar7 + 0x14) = uVar6;
      *(undefined4 *)(puVar7 + 0x16) = uVar6;
    }
    else {
      puVar11 = (undefined4 *)(param_2 + cVar4 * 0x40);
      *(undefined4 *)puVar7 = *puVar11;
      *(undefined4 *)(puVar7 + 2) = puVar11[9];
      *(undefined4 *)(puVar7 + 4) = puVar11[2];
      *(undefined4 *)(puVar7 + 6) = puVar11[4];
      *(undefined4 *)(puVar7 + 8) = puVar11[5];
      *(undefined4 *)(puVar7 + 10) = puVar11[6];
      *(undefined4 *)(puVar7 + 0xc) = puVar11[8];
      *(undefined4 *)(puVar7 + 0xe) = puVar11[9];
      *(undefined4 *)(puVar7 + 0x10) = puVar11[10];
      *(undefined4 *)(puVar7 + 0x12) = puVar11[0xc];
      *(undefined4 *)(puVar7 + 0x14) = puVar11[0xd];
      *(undefined4 *)(puVar7 + 0x16) = puVar11[0xe];
    }
    puVar7 = puVar7 + 0x18;
  }
  if (*(char *)(*(int *)(param_1 + 0x24) + 9) == '\0') {
    puVar8 = (undefined4 *)fn_8017528C();
    *(undefined4 **)(*(int *)(param_1 + 0x24) + 0x220) = puVar8;
    fn_80175298(puVar8 + (uint)*(ushort *)(param_1 + 100) * (uint)*(byte *)(param_1 + 0x67));
    fn_801818A4();
    puVar11 = puVar8;
  }
  else {
    puVar8 = *(undefined4 **)(*(int *)(param_1 + 0x24) + 0x220);
    puVar11 = puVar8;
  }
  do {
    if (*pbVar16 == 0) {
      DCFlushRange(puVar11,(uint)*(ushort *)(param_1 + 100) * (uint)*(byte *)(param_1 + 0x67) * 4);
      return 0x70000;
    }
    bVar2 = *pbVar16;
    sVar9 = 0;
    bVar3 = pbVar16[1];
    pbVar16 = pbVar16 + 2;
    uVar10 = (ushort)bVar2;
    if (bVar2 != 0) {
      if (8 < uVar10) {
        puVar7 = local_1b8;
        for (; sVar9 < (short)(uVar10 - 8); sVar9 = sVar9 + 8) {
          *puVar7 = (ushort)*pbVar16;
          puVar7[1] = (ushort)pbVar16[1];
          puVar7[2] = (ushort)pbVar16[2];
          puVar7[3] = (ushort)pbVar16[3];
          puVar7[4] = (ushort)pbVar16[4];
          puVar7[5] = (ushort)pbVar16[5];
          puVar7[6] = (ushort)pbVar16[6];
          pbVar1 = pbVar16 + 7;
          pbVar16 = pbVar16 + 8;
          puVar7[7] = (ushort)*pbVar1;
          puVar7 = puVar7 + 8;
        }
      }
      puVar7 = local_1b8 + sVar9;
      for (; sVar9 < (short)uVar10; sVar9 = sVar9 + 1) {
        bVar2 = *pbVar16;
        pbVar16 = pbVar16 + 1;
        *puVar7 = (ushort)bVar2;
        puVar7 = puVar7 + 1;
      }
    }
    uVar17 = (ushort)bVar3;
    uVar19 = 2;
    if (1 < (uint)(int)(short)uVar17) {
      uVar19 = (int)(short)uVar17;
    }
    uVar18 = (ushort)bVar3;
    if (uVar10 == 2) {
      fn_8016EF80(local_1b8 + (short)local_1b8[0] * 0x18 + 4,
                  local_1b8 + (short)local_1b8[1] * 0x18 + 4,pbVar16,iVar15,puVar8,uVar19);
      pbVar16 = pbVar16 + (short)uVar17 * 2;
    }
    else if ((uVar10 < 2) && (uVar10 != 0)) {
      fn_8016EE74(local_1b8 + (short)local_1b8[0] * 0x18 + 4,iVar15,puVar8,uVar19);
    }
    else {
      uVar13 = (short)uVar18 * 3;
      if (uVar13 != 0) {
        uVar20 = uVar13 >> 3;
        puVar12 = puVar8;
        if (uVar20 != 0) {
          do {
            *puVar12 = 0;
            puVar12[1] = 0;
            puVar12[2] = 0;
            puVar12[3] = 0;
            puVar12[4] = 0;
            puVar12[5] = 0;
            puVar12[6] = 0;
            puVar12[7] = 0;
            puVar12 = puVar12 + 8;
            uVar20 = uVar20 - 1;
          } while (uVar20 != 0);
          uVar13 = uVar13 & 7;
          if (uVar13 == 0) goto LAB_80167b14;
        }
        do {
          *puVar12 = 0;
          uVar13 = uVar13 - 1;
          puVar12 = puVar12 + 1;
        } while (uVar13);
      }
LAB_80167b14:
      puVar7 = local_1b8;
      for (sVar9 = 0; sVar9 < (short)uVar10; sVar9 = sVar9 + 1) {
        fn_8016F1AC(local_1b8 + (short)*puVar7 * 0x18 + 4,uVar19,iVar15,puVar8,pbVar16);
        pbVar16 = pbVar16 + uVar19;
        puVar7 = puVar7 + 1;
      }
    }
    iVar15 = iVar15 + (short)uVar18 * 0xc;
    puVar8 = puVar8 + (short)uVar18 * 3;
  } while( true );
}
