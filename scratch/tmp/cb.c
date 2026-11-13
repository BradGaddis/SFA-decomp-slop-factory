/* Ghidra emitter builtins (x is the high part, y the low part). A raw decompiler body
 * names these but the lifting scaffold's prefix is not stored with it, so MWCC emitted a
 * CALL to an undefined function - `bl CONCAT11` - in a body the factory ranked best
 * (lane121 #293). Definitions use plain C types, so they cannot clash with a body's own
 * typedefs. */
#ifndef CONCAT11
#define CONCAT11(x, y) ((unsigned short)(((unsigned short)(unsigned char)(x) << 8) | (unsigned char)(y)))
#define CONCAT12(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 16) | (unsigned short)(y)))
#define CONCAT13(x, y) ((unsigned int)(((unsigned int)(unsigned char)(x) << 24) | (unsigned int)(y)))
#define CONCAT21(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 8) | (unsigned char)(y)))
#define CONCAT22(x, y) ((unsigned int)(((unsigned int)(unsigned short)(x) << 16) | (unsigned short)(y)))
#define CONCAT31(x, y) ((unsigned int)(((unsigned int)(x) << 8) | (unsigned char)(y)))
#define CONCAT44(x, y) ((unsigned long long)(((unsigned long long)(unsigned int)(x) << 32) | (unsigned int)(y)))
#define SUB41(x, y) ((unsigned char)((unsigned char)(x) - (unsigned char)(y)))
#define SUB42(x, y) ((unsigned short)((unsigned short)(x) - (unsigned short)(y)))
#define SUB84(x, y) ((unsigned int)((unsigned long long)(x) - (unsigned int)(y)))
#define CARRY4(x, y) ((unsigned int)(((unsigned long long)(unsigned int)(x) + (unsigned int)(y)) >> 32) & 1)
#endif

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
extern u32 DAT_802dd5bc;
extern u32 DAT_802dd5c0;
extern s32 lbl_802DD5B8;
extern u8 lbl_8038A930;
extern u8 lbl_8038A934;
extern u8 lbl_8038A938;
extern u8 lbl_8038A93C;
extern u8 lbl_8038A940;
extern u8 lbl_8038A944;
extern u8 lbl_8038A948;
extern u8 lbl_8038A94C;
extern u8 lbl_8038A950;
extern u8 lbl_8038A954;
extern u8 lbl_8038A958;
extern u8 lbl_8038A95C;
extern u8 lbl_8038A960;
extern u8 lbl_8038A968;
void fn_80131484(void)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  size_t sVar9;
  void *__dest;
  int iVar10;
  undefined4 uVar11;
  undefined1 *puVar12;
  undefined1 *puVar13;
  int iVar14;
  int unaff_r13;
  int iVar15;
  double dVar16;
  int local_70;
  int local_6c;
  int local_64;
  uint local_60;
  int local_5c;
  undefined8 local_58;
  undefined4 local_50;
  uint uStack_4c;
  undefined4 local_48;
  uint uStack_44;
  undefined4 local_40;
  uint uStack_3c;
  undefined4 local_38;
  uint uStack_34;
  undefined4 local_30;
  uint uStack_2c;
  undefined4 local_28;
  uint uStack_24;
  undefined4 local_20;
  uint uStack_1c;
  undefined4 local_18;
  uint uStack_14;
  
  OSEnableInterrupts();
  sVar9 = strlen(DAT_802dd5c0);
  __dest = (void *)fn_8012EE04(sVar9 + 1,0x20);
  DAT_802dd5c0 = memmove(__dest,DAT_802dd5c0,sVar9 + 1);
  iVar10 = fn_8012EE04(0xa1004,0x20);
  uVar11 = OSGetArenaLo();
  fn_801320D4(iVar10,uVar11);
  puVar12 = (undefined1 *)fn_8012EE04(0x96000,0x20);
  dVar16 = *(double *)(&lbl_8038A968);
  local_60 = DAT_802dd5bc;
  uStack_44 = DAT_802dd5bc >> 0x18;
  uStack_4c = DAT_802dd5bc >> 0x10 & 0xff;
  uStack_2c = DAT_802dd5bc >> 8 & 0xff;
  local_20 = 0x43300000;
  local_28 = 0x43300000;
  local_18 = 0x43300000;
  local_38 = 0x43300000;
  local_40 = 0x43300000;
  local_48 = 0x43300000;
  local_50 = 0x43300000;
  local_58 = (double)CONCAT44(0x43300000,uStack_2c);
  local_30 = 0x43300000;
  fVar1 = *(float *)(&lbl_8038A934);
  fVar2 = *(float *)(&lbl_8038A930);
  fVar4 = fVar2 + fVar1 + *(float *)(&lbl_8038A938) *
                          (float)((double)CONCAT44(0x43300000,uStack_2c) - dVar16) +
                          *(float *)(&lbl_8038A93C) *
                          (float)((double)CONCAT44(0x43300000,uStack_44) - dVar16) +
                          *(float *)(&lbl_8038A940) *
                          (float)((double)CONCAT44(0x43300000,uStack_4c) - dVar16);
  fVar3 = *(float *)(&lbl_8038A95C);
  fVar5 = fVar2 + *(float *)(&lbl_8038A944) +
                  *(float *)(&lbl_8038A948) *
                  (float)((double)CONCAT44(0x43300000,uStack_2c) - dVar16) +
                  (*(float *)(&lbl_8038A94C) *
                   (float)((double)CONCAT44(0x43300000,uStack_44) - dVar16) -
                  *(float *)(&lbl_8038A950) *
                  (float)((double)CONCAT44(0x43300000,uStack_4c) - dVar16));
  fVar2 = fVar2 + *(float *)(&lbl_8038A944) +
                  ((*(float *)(&lbl_8038A948) *
                    (float)((double)CONCAT44(0x43300000,uStack_44) - dVar16) -
                   *(float *)(&lbl_8038A954) *
                   (float)((double)CONCAT44(0x43300000,uStack_4c) - dVar16)) -
                  *(float *)(&lbl_8038A958) * (float)(local_58 - dVar16));
  if ((fVar4 <= fVar3) && (fVar3 = fVar4, fVar4 < fVar1)) {
    fVar3 = fVar1;
  }
  fVar1 = *(float *)(&lbl_8038A960);
  uVar6 = (undefined1)(int)fVar3;
  if ((fVar5 <= fVar1) && (fVar1 = fVar5, fVar5 < *(float *)(&lbl_8038A934))) {
    fVar1 = *(float *)(&lbl_8038A934);
  }
  fVar3 = *(float *)(&lbl_8038A960);
  uVar7 = (undefined1)(int)fVar1;
  if ((fVar2 <= fVar3) && (fVar3 = fVar2, fVar2 < *(float *)(&lbl_8038A934))) {
    fVar3 = *(float *)(&lbl_8038A934);
  }
  local_58 = (double)(longlong)(int)fVar3;
  iVar14 = 0;
  uVar8 = (undefined1)(int)fVar3;
  local_70 = (uint)CONCAT21(CONCAT11(uVar6,uVar7),uVar8) << 8;
  local_5c = local_70;
  puVar13 = puVar12;
  do {
    iVar15 = 0x28;
    do {
      *puVar13 = uVar6;
      puVar13[1] = uVar7;
      puVar13[2] = uVar6;
      puVar13[3] = uVar8;
      puVar13[4] = uVar6;
      puVar13[5] = uVar7;
      puVar13[6] = uVar6;
      puVar13[7] = uVar8;
      puVar13[8] = uVar6;
      puVar13[9] = uVar7;
      puVar13[10] = uVar6;
      puVar13[0xb] = uVar8;
      puVar13[0xc] = uVar6;
      puVar13[0xd] = uVar7;
      puVar13[0xe] = uVar6;
      puVar13[0xf] = uVar8;
      puVar13[0x10] = uVar6;
      puVar13[0x11] = uVar7;
      puVar13[0x12] = uVar6;
      puVar13[0x13] = uVar8;
      puVar13[0x14] = uVar6;
      puVar13[0x15] = uVar7;
      puVar13[0x16] = uVar6;
      puVar13[0x17] = uVar8;
      puVar13[0x18] = uVar6;
      puVar13[0x19] = uVar7;
      puVar13[0x1a] = uVar6;
      puVar13[0x1b] = uVar8;
      puVar13[0x1c] = uVar6;
      puVar13[0x1d] = uVar7;
      puVar13[0x1e] = uVar6;
      puVar13[0x1f] = uVar8;
      puVar13 = puVar13 + 0x20;
      iVar15 = iVar15 + -1;
    } while (iVar15 != 0);
    iVar14 = iVar14 + 1;
  } while (iVar14 < 0x1e0);
  uStack_3c = uStack_4c;
  uStack_34 = uStack_44;
  uStack_24 = uStack_4c;
  uStack_1c = uStack_44;
  uStack_14 = uStack_2c;
  fn_80141704(puVar12);
  fn_801311B0(0x280,0x1e0);
  fn_801415D4();
  iVar14 = fn_801417EC();
  do {
    iVar15 = fn_801417EC();
  } while (iVar15 - iVar14 < 2);
  dVar16 = *(double *)(&lbl_8038A968);
  uStack_4c = lbl_802DD5B8 >> 0x18;
  uStack_44 = lbl_802DD5B8 >> 0x10 & 0xff;
  uStack_3c = lbl_802DD5B8 >> 8 & 0xff;
  local_50 = 0x43300000;
  local_48 = 0x43300000;
  local_58 = (double)CONCAT44(0x43300000,uStack_3c);
  local_38 = 0x43300000;
  local_30 = 0x43300000;
  local_28 = 0x43300000;
  local_20 = 0x43300000;
  local_18 = 0x43300000;
  local_40 = 0x43300000;
  fVar1 = *(float *)(&lbl_8038A934);
  fVar2 = *(float *)(&lbl_8038A930);
  fVar4 = fVar2 + fVar1 + *(float *)(&lbl_8038A938) * (float)(local_58 - dVar16) +
                          *(float *)(&lbl_8038A93C) *
                          (float)((double)CONCAT44(0x43300000,uStack_4c) - dVar16) +
                          *(float *)(&lbl_8038A940) *
                          (float)((double)CONCAT44(0x43300000,uStack_44) - dVar16);
  fVar3 = *(float *)(&lbl_8038A95C);
  fVar5 = fVar2 + *(float *)(&lbl_8038A944) +
                  *(float *)(&lbl_8038A948) *
                  (float)((double)CONCAT44(0x43300000,uStack_3c) - dVar16) +
                  (*(float *)(&lbl_8038A94C) *
                   (float)((double)CONCAT44(0x43300000,uStack_4c) - dVar16) -
                  *(float *)(&lbl_8038A950) *
                  (float)((double)CONCAT44(0x43300000,uStack_44) - dVar16));
  fVar2 = fVar2 + *(float *)(&lbl_8038A944) +
                  ((*(float *)(&lbl_8038A948) *
                    (float)((double)CONCAT44(0x43300000,uStack_4c) - dVar16) -
                   *(float *)(&lbl_8038A954) *
                   (float)((double)CONCAT44(0x43300000,uStack_44) - dVar16)) -
                  *(float *)(&lbl_8038A958) *
                  (float)((double)CONCAT44(0x43300000,uStack_3c) - dVar16));
  if ((fVar4 <= fVar3) && (fVar3 = fVar4, fVar4 < fVar1)) {
    fVar3 = fVar1;
  }
  fVar1 = *(float *)(&lbl_8038A960);
  if ((fVar5 <= fVar1) && (fVar1 = fVar5, fVar5 < *(float *)(&lbl_8038A934))) {
    fVar1 = *(float *)(&lbl_8038A934);
  }
  fVar4 = *(float *)(&lbl_8038A960);
  if ((fVar2 <= fVar4) && (fVar4 = fVar2, fVar2 < *(float *)(&lbl_8038A934))) {
    fVar4 = *(float *)(&lbl_8038A934);
  }
  local_58 = (double)(longlong)(int)fVar4;
  local_6c = (uint)CONCAT21(CONCAT11((char)(int)fVar3,(char)(int)fVar1),(char)(int)fVar4) << 8;
  local_64 = local_6c;
  uStack_34 = uStack_4c;
  uStack_2c = uStack_44;
  uStack_24 = uStack_4c;
  uStack_1c = uStack_44;
  uStack_14 = uStack_3c;
  fn_80130DD4(puVar12,0x280,0x1e0,&local_64,0x30,100,*(undefined2 *)(iVar10 + 0xe),DAT_802dd5c0);
  DCFlushRange(puVar12,0x96000);
  fn_80141770(0);
  fn_801415D4();
  iVar10 = fn_801417EC();
  do {
    iVar14 = fn_801417EC();
  } while (iVar14 - iVar10 < 1);
  OSDisableInterrupts();
  OSReport(unaff_r13 + -0x7970,DAT_802dd5c0);
  PPCHalt();
  return;
}
