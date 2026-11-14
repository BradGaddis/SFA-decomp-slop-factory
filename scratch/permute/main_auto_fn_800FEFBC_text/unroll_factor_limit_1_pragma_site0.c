#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef unsigned int size_t;
typedef int ssize_t;
typedef int ptrdiff_t;
typedef int intptr_t;
typedef unsigned int uintptr_t;
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef signed short int16_t;
typedef unsigned short uint16_t;
typedef signed int int32_t;
typedef unsigned int uint32_t;
typedef signed long long int64_t;
typedef unsigned long long uint64_t;
typedef int bool;
typedef void (*code_t)();
#define true 1
#define false 0

extern u32 lbl_8025B960;
extern u32 lbl_8029A8B0;
extern u32 lbl_802A2B60;
extern u8 lbl_802A2E40;
extern u8 lbl_802A2E54;
extern u16 lbl_802BD0A0;
extern u32 lbl_802D7DF8;
extern f32 lbl_802D80D0;
extern u32 lbl_802D94D0;
extern f32 lbl_80385AA8;
extern f32 lbl_80385B08;
extern u32 lbl_80385B14;
extern f32 lbl_803862F0;
extern f32 lbl_803862F4;
extern f32 lbl_803862F8;
extern f32 lbl_803862FC;
extern f32 lbl_80386300;
extern f32 lbl_80386304;
extern f32 lbl_80386308;
extern f32 lbl_8038630C;
extern f32 lbl_80386310;
extern f32 lbl_80386314;
extern u16 lbl_80386318;
extern u32 lbl_8038631C;
extern f32 lbl_80386320;
extern f32 lbl_80386324;
extern u32 lbl_80386328;
extern u8 lbl_8038632C;
extern f32 lbl_80389D40;
extern f64 lbl_80389D48;
extern f32 lbl_80389D50;
extern f32 lbl_80389D54;
extern f32 lbl_80389D58;
extern f32 lbl_80389D5C;
extern f32 lbl_80389D60;
extern f32 lbl_80389D64;
extern f32 lbl_80389D70;
extern f32 lbl_80389D74;
extern f32 lbl_80389D78;
extern f32 lbl_80389D80;
extern f32 lbl_80389D84;
extern f64 lbl_80389D88;
extern f64 lbl_80389D90;
extern f32 lbl_80389D98;
extern f32 lbl_80389D9C;
extern f64 lbl_80389DA0;
extern f32 lbl_80389DA8;
extern f32 lbl_80389DB0;
extern f32 lbl_80389DB4;
extern f32 lbl_80389DB8;
extern f32 lbl_80389DBC;
extern f32 lbl_80389DC8;
extern f32 lbl_80389DCC;
extern f32 lbl_80389DD0;
extern f32 lbl_80389DD4;
extern f32 lbl_80389DD8;
extern f32 lbl_80389DDC;
extern f32 lbl_80389DE0;
extern f32 lbl_80389DE4;
extern f32 lbl_80389DE8;
extern f32 lbl_80389DEC;
extern f32 lbl_80389DF0;
extern f32 lbl_80389DF4;
extern f32 lbl_80389DF8;
extern f32 lbl_80389DFC;
extern f32 lbl_80389E00;
extern f32 lbl_80389E04;
extern f32 lbl_80389E0C;
extern f32 lbl_80389E10;
extern f32 lbl_80389E14;
extern f32 lbl_80389E18;
extern u32 fn_8003A1A4();
extern void fn_800FADE0(float,float,float,float,float,int,int,int);
extern void fn_800FAE3C(float,float,float,float,float,float,float,int,int,int,int,int);
extern u32 fn_800FAF2C();
extern u32 fn_800FE4A0();
extern void fn_801012D4(float,float,float,float,float,float,int,u8 *,int,int);
extern u32 fn_80101A0C();
extern u32 fn_8015D1C4();
extern u32 fn_8015D214();
extern u32 fn_8015D25C();
extern u32 fn_8015D660();
extern void fn_8015D840(float,float,float);
extern void fn_8015D8DC(float,float,float);
extern u32 fn_8015EA1C();
extern u32 fn_8016F89C();
void fn_800FEFBC(int param_1,int param_2)

{
  u32 uVar1;
  u32 uVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  short sVar9;
  float fVar10;
  char cVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int unaff_r2;
  int iVar15;
  u32 uVar16;
  int iVar17;
  int unaff_r13;
  int iVar18;
  float *pfVar19;
  int iVar20;
  u8 *puVar21;
  float *pfVar22;
  float *pfVar23;
  bool bVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  float fStack_158;
  float fStack_154;
  float fStack_150;
  float fStack_14c;
  u32 uStack_148;
  float fStack_140;
  float fStack_13c;
  u32 uStack_138;
  float afStack_130[4];
  float __attribute__((aligned(16))) fStack_110;
  float fStack_10c;
  float fStack_108;
  float fStack_104;
  float fStack_100;
  float fStack_fc;
  float fStack_f8;
  float fStack_f4;
  u8 auStack_f0[68];
  u8 auStack_b0 [64];
  f32 fT_uVar1;
  f32 fT_uVar2;
  u32 uStack_70;
  u32 uStack_6c;
  u32 uStack_68;
  u32 uStack_64;
  u32 uStack_60;
  u32 uStack_5c;
  u32 uStack_58;
  u32 uStack_54;
  
  iVar12 = *(int *)(u8 *)&lbl_80385B14;
  if (*(int *)(u8 *)&lbl_80386328 == 0) {
    return;
  }
  if ((*(u32 *)((u8 *)&lbl_802A2B60 + 0x14a) & 0x10) != 0) {
    return;
  }
  if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x168) != '\0') {
    return;
  }
  if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13f) == '\x01') {
    return;
  }
  if (3 < iVar12) {
    return;
  }
  if ((*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) == '\x01') && (*(u8 *)((u8 *)&lbl_802A2E40 + 0x8) == '\0')) {
    return;
  }
  uVar16 = (u32)(((u32 *)((u8 *)&lbl_802A2B60 + 0x13))[iVar12 * 0x48] == '\x01');
  if (param_2 != 0) {
    param_1 = *(int *)(u8 *)&lbl_80386328;
  }
  iVar17 = iVar12 * 0x38;
   pfVar19 = (float *)(&lbl_802D94D0 + iVar17);
  if (((u32 *)((u8 *)&lbl_802D94D0 + 0x28))[iVar17] == '\0') {
    return;
  }
  if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) != '\0') goto LAB_800ff114;
  if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13e) != 6) {
    if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13e) < 6) {
      if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13e) != 1) goto LAB_800ff114;
    }
    else if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13e) != 10) goto LAB_800ff114;
  }
  if (((&lbl_802BD0A0)[iVar12] & 0x800) == 0) {
    fn_80101A0C(*(u32 *)((u8 *)&lbl_802A2B60 + 0x13e),0);
  }
  else {
    fn_80101A0C(*(u32 *)((u8 *)&lbl_802A2B60 + 0x13e),1);
  }
LAB_800ff114:
  iVar13 = iVar12 * 4;
  if (*(u32 *)(param_1 + iVar13 + 0x140) != uVar16) {
    fn_800FE4A0(iVar12,((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c]);
  }
  *(u32 *)(param_1 + iVar13 + 0x140) = uVar16;
  fT_uVar1 = *(float *)(u8 *)&lbl_80389DC8;
  fT_uVar2 = *(float *)(u8 *)&lbl_80389DCC;
  fVar3 = *(float *)(u8 *)&lbl_80389DD0;
  fVar8 = *(float *)(&lbl_802D7DF8 + *(int *)(u8 *)&lbl_80385B14 * 4);
  *(float *)(u8 *)&lbl_80386300 = fT_uVar1;
  sVar9 = ((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[*(int *)(u8 *)&lbl_80385B14 * 0x1c];
  *(float *)(u8 *)&lbl_80386304 = fT_uVar1;
  *(float *)(u8 *)&lbl_80386308 = fT_uVar2;
  *(float *)(u8 *)&lbl_8038630C = fT_uVar2;
  *(float *)(u8 *)&lbl_80386310 = fVar3;
  *(float *)(u8 *)&lbl_80386314 = fVar3 * fVar8;
  if (sVar9 == 1) {
    if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) == '\0') {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D5C;
      *(float *)(u8 *)&lbl_80386320 = fT_uVar1;
      *(float *)(u8 *)&lbl_80386324 = fT_uVar1;
    }
    else {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D5C;
      *(float *)(u8 *)&lbl_80386320 = fT_uVar1;
      *(float *)(u8 *)&lbl_80386324 = fT_uVar1;
    }
    fVar3 = *(float *)(u8 *)&lbl_80389DD8;
    *(float *)(u8 *)&lbl_803862F8 = *(float *)(u8 *)&lbl_80389DD4;
    *(float *)(u8 *)&lbl_803862FC = fVar3 * fVar8;
  }
  else {
    if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) == '\0') {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D78;
      *(float *)(u8 *)&lbl_80386320 = fT_uVar1;
      *(float *)(u8 *)&lbl_80386324 = fT_uVar1;
    }
    else {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D78;
      *(float *)(u8 *)&lbl_80386320 = *(float *)(u8 *)&lbl_80389D5C;
      *(float *)(u8 *)&lbl_80386324 = fT_uVar1;
    }
    fVar3 = *(float *)(u8 *)&lbl_80389DC8 * *(float *)(u8 *)&lbl_80386320;
    fVar4 = *(float *)(u8 *)&lbl_80389DDC - fVar3;
    fVar5 = fVar3 * *(float *)(u8 *)&lbl_80389DA8;
    fVar3 = -(fVar3 * fVar8 -
             -(*(float *)(u8 *)&lbl_80389DE4 * fVar8 - *(float *)(u8 *)&lbl_80389DE0));
    *(float *)(u8 *)&lbl_803862F0 = fVar4;
    *(float *)(u8 *)&lbl_803862F4 = fVar3;
    *(float *)(u8 *)&lbl_803862F8 = fVar4 + fVar5;
    *(float *)(u8 *)&lbl_803862FC = fVar5 * fVar8 + fVar3;
  }
  fT_uVar1 = *(float *)(u8 *)&lbl_80389D5C;
  *(float *)(param_1 + 0x60) = fT_uVar1;
  *(float *)(param_1 + 100) = fT_uVar1;
  if (*(int *)(param_1 + 0x3c) == 0) {
    fn_80101A0C(*(u32 *)(param_1 + 0x38),1);
    iVar20 = 0;
    puVar21 = (unsigned char *) (&lbl_802D94D0);
    do {
      cVar11 = *(u32 *)((u8 *)&lbl_802A2B60 + 0x13f);
      puVar21[0x28] = 1;
      if (cVar11 != '\x01') {
        fn_800FE4A0(iVar20,3);
      }
      iVar20 = iVar20 + 1;
      puVar21 = puVar21 + 0x38;
    } while (iVar20 < 4);
    if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) == '\x01') {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D5C;
    }
    else {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D78;
    }
    *(float *)(u8 *)&lbl_80386320 = fT_uVar1;
    *(u16 *)(u8 *)&lbl_80386318 = 0;
    *(u32 *)(param_1 + 0x3c) = 1;
  }
  fn_8015D1C4();
  iVar20 = param_1 + 0x40;
  if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 3) {
    fn_800FADE0(*(float *)(u8 *)&lbl_803862F8,*(float *)(u8 *)&lbl_803862FC,
                *(float *)(u8 *)&lbl_80389DE8,*(float *)(u8 *)&lbl_80386308,
                *(float *)(u8 *)&lbl_8038630C,iVar20,4,0x10000ec1);
    fn_800FAF2C(iVar20,param_1 + 0x44,param_1 + 0x60,param_1 + 100);
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * *(float *)(u8 *)&lbl_80386320;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * *(float *)(u8 *)&lbl_80386320;
    fn_8016F89C(iVar20);
    *(float *)(param_1 + 0x48) = *(float *)(u8 *)&lbl_80389DA8;
  }
  uStack_6c = (u32)*(u16 *)((u32 *)((u8 *)&lbl_802D94D0 + 0x1e) + iVar17);
  uStack_64 = (u32)*(u16 *)((u32 *)((u8 *)&lbl_802D94D0 + 0x20) + iVar17);
  iVar14 = uVar16 * 4;
  pfVar23 = &fStack_110;
  pfVar22 = afStack_130;
  iVar18 = 0;
  fStack_104 = *(float *)(*(int *)(u8 *)&lbl_8038631C + iVar14 + 0x30);
  fStack_100 = ((float)uStack_6c *
               *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x24) + iVar17)) / fStack_104;
  fStack_104 = ((float)uStack_64 *
               *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x24) + iVar17)) / fStack_104;
  fStack_110 = -fStack_100 * *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x2c) + iVar17);
  fStack_100 = fStack_100 * (*(float *)(u8 *)&lbl_80389D5C - *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x2c) + iVar17));
  fStack_10c = -fStack_104 * *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x30) + iVar17);
  fStack_104 = fStack_104 * (*(float *)(u8 *)&lbl_80389D5C - *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x30) + iVar17));
  fStack_108 = fStack_110;
  fStack_fc = fStack_10c;
  *((s32 *) &fStack_f8) = fStack_100;
  fStack_f4 = fStack_104;
  do {
    fn_8003A1A4(pfVar22,pfVar23,-*(int *)((u32 *)((u8 *)&lbl_802D94D0 + 0x14) + iVar17));
    iVar18 = iVar18 + 1;
    iVar15 = iVar14 + *(int *)(u8 *)&lbl_8038631C;
    pfVar23 = pfVar23 + 2;
    fVar3 = *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x8) + iVar17);
    *pfVar22 = *(float *)(iVar15 + 0x20) * ((*pfVar19 + *pfVar22) - *(float *)(iVar15 + 0x10));
    pfVar22[1] = *(float *)(iVar15 + 0x20) * ((fVar3 + pfVar22[1]) - *(float *)(iVar15 + 0x18));
    pfVar22 = pfVar22 + 2;
  } while (iVar18 < 4);
  if (*(char *)(u8 *)&lbl_8038632C == '\0') {
    uStack_64 = *(u32 *)((u8 *)&lbl_8025B960 + 0x1424) ^ 0x80000000;
    uStack_6c = *(u32 *)((u8 *)&lbl_8025B960 + 0x1428) ^ 0x80000000;
    uStack_5c = *(u32 *)((u8 *)&lbl_8025B960 + 0x142c) ^ 0x80000000;
    uStack_54 = *(u32 *)((u8 *)&lbl_8025B960 + 0x1430) ^ 0x80000000;
      fVar3 = *(float *)(u8 *)&lbl_80389DEC;
      *(float *)((u8 *)&lbl_8025B960 + 0x1434) = (float)uStack_64 / fVar3;
    *(float *)((u8 *)&lbl_8025B960 + 0x1438) = (float)uStack_6c / fVar3;
    *(u8 *)(u8 *)&lbl_8038632C = 1;
    *(float *)((u8 *)&lbl_8025B960 + 0x143c) = (float)uStack_5c / fVar3;
    *(float *)((u8 *)&lbl_8025B960 + 0x1440) = (float)uStack_54 / fVar3;
  }
  fT_uVar1 = *(float *)(u8 *)&lbl_80389DB0;
  *(float *)(param_1 + 0xa0) = *(float *)(u8 *)&lbl_80389D50;
  fT_uVar2 = *(float *)(u8 *)&lbl_80389DB4;
  *(float *)(param_1 + 0xa4) = fT_uVar1;
  fT_uVar1 = *(float *)(u8 *)&lbl_80389D5C;
  *(float *)(param_1 + 0xa8) = fT_uVar2;
  *(float *)(param_1 + 0xac) = fT_uVar1;
  if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 1) {
    if (((*(u16 *)(param_1 + 0x160) & 1) != 0) && ((((u32 *)((u8 *)&lbl_8029A8B0 + 0x8))[iVar12 * 0x26] & 0x100) != 0)
       ) {
      *(u32 *)(param_1 + 0x164) = 1;
    }
    uVar16 = ((u32 *)((u8 *)&lbl_8029A8B0 + 0x8))[iVar12 * 0x26];
    if ((uVar16 & ~0xFFFFFEFF) == 0) {
      if (uVar16 == 0) {
        *(u32 *)(param_1 + 0x164) = 0;
        if (((((short)((u32 *)((u8 *)&lbl_8029A8B0 + 0x5a))[iVar12 * 0x4c] >> 4 != 0) ||
             ((short)((u32 *)((u8 *)&lbl_8029A8B0 + 0x5c))[iVar12 * 0x4c] >> 4 != 0)) ||
            ((short)((u32 *)((u8 *)&lbl_8029A8B0 + 0x56))[iVar12 * 0x4c] >> 4 != 0)) ||
           ((((short)((u32 *)((u8 *)&lbl_8029A8B0 + 0x58))[iVar12 * 0x4c] >> 4 != 0 ||
             ((short)((u32 *)((u8 *)&lbl_8029A8B0 + 0x70))[iVar12 * 0x4c] >> 4 != 0)) ||
            ((short)((u32 *)((u8 *)&lbl_8029A8B0 + 0x6e))[iVar12 * 0x4c] >> 4 != 0)))) {
          *(float *)(param_1 + iVar13 + 0x90) = *(float *)(u8 *)&lbl_80389D64;
        }
      }
      else if ((((uVar16 & 0x1000) == 0) && ((uVar16 & 1) == 0)) && ((uVar16 & 2) == 0)) {
        *(float *)(param_1 + iVar13 + 0x90) = *(float *)(u8 *)&lbl_80389D64;
      }
    }
    else if (*(int *)(param_1 + 0x164) == 0) {
      *(float *)(param_1 + iVar13 + 0x90) = *(float *)(u8 *)&lbl_80389D64;
    }
    iVar18 = param_1 + iVar13;
    fVar3 = *(float *)(u8 *)&lbl_80389D50;
    *(short *)(param_1 + 0x160) = *(u32 *)((u8 *)&lbl_802A2B60 + 0x148);
    *(float *)(iVar18 + 0x90) = *(float *)(iVar18 + 0x90) - *(float *)(u8 *)&lbl_80385B08;
    bVar24 = *(float *)(iVar18 + 0x90) < fVar3;
    if (bVar24) {
      *(float *)(iVar18 + 0x90) = fVar3;
    }
    if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x148) == 0) {
      if (bVar24) {
        fVar3 = *(float *)(u8 *)&lbl_80389DF0;
        iVar18 = param_1 + iVar12 * 0x10;
        *(float *)(iVar18 + 0xcc) =
             fVar3 * *(float *)(u8 *)&lbl_80385B08 + *(float *)(iVar18 + 0xcc);
        *(float *)(iVar18 + 0x10c) =
             fVar3 * *(float *)(u8 *)&lbl_80385B08 + *(float *)(iVar18 + 0x10c);
        fVar3 = *(float *)(iVar18 + 0xcc);
        if (*(float *)(param_1 + 0xac) < fVar3) {
          fVar3 = *(float *)(param_1 + 0xac);
        }
        *(float *)(iVar18 + 0xcc) = fVar3;
        fVar3 = *(float *)(iVar18 + 0x10c);
        if (*(float *)(param_1 + 0xbc) < fVar3) {
          fVar3 = *(float *)(param_1 + 0xbc);
        }
        *(float *)(iVar18 + 0x10c) = fVar3;
      }
      else {
        fVar3 = *(float *)(u8 *)&lbl_80389DF0;
        iVar18 = param_1 + iVar12 * 0x10;
        fVar8 = *(float *)(u8 *)&lbl_80389DF4;
        *(float *)(iVar18 + 0xcc) =
             -(fVar3 * *(float *)(u8 *)&lbl_80385B08 - *(float *)(iVar18 + 0xcc));
        *(float *)(iVar18 + 0x10c) =
             -(fVar3 * *(float *)(u8 *)&lbl_80385B08 - *(float *)(iVar18 + 0x10c));
        fVar3 = *(float *)(iVar18 + 0xcc);
        fVar8 = *(float *)(param_1 + 0xac) * fVar8;
        if ((fVar3 < fVar8) != 0) {
          fVar3 = fVar8;
        }
        *(float *)(iVar18 + 0xcc) = fVar3;
        fVar3 = *(float *)(iVar18 + 0x10c);
        fVar8 = *(float *)(param_1 + 0xbc) * *(float *)(u8 *)&lbl_80389DF4;
        if (fVar8 > fVar3) {
          fVar3 = fVar8;
        }
        *(float *)(iVar18 + 0x10c) = fVar3;
      }
    }
    iVar18 = *(int *)(u8 *)&lbl_8038631C + iVar14;
    fn_800FAE3C(*(float *)(u8 *)&lbl_803862F8,*(float *)(u8 *)&lbl_803862FC,
                *(float *)(u8 *)&lbl_80389E00,*(float *)(u8 *)&lbl_80389E04,
                *(float *)(u8 *)&lbl_80389E04,*(float *)(u8 *)&lbl_80389D50,
                *(float *)(u8 *)&lbl_80389D50,iVar20,4,0x10000f7e,0,0x1020004);
    if (param_2 == 0) {
      iVar18 = param_1 + iVar12 * 0x10;
      *(float *)(param_1 + 0x70) = *(float *)(iVar18 + 0x100);
      *(float *)(param_1 + 0x74) = *(float *)(iVar18 + 0x104);
      *(float *)(param_1 + 0x78) = *(float *)(iVar18 + 0x108);
      *(float *)(param_1 + 0x7c) = *(float *)(iVar18 + 0x10c);
    }
    else {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389DB8;
      *(float *)(param_1 + 0x70) = *(float *)(u8 *)&lbl_80389D50;
      fT_uVar2 = *(float *)(u8 *)&lbl_80389DBC;
      *(float *)(param_1 + 0x74) = fT_uVar1;
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D74;
      *(float *)(param_1 + 0x78) = fT_uVar2;
      *(float *)(param_1 + 0x7c) = fT_uVar1;
    }
    fStack_158 = *(float *)(u8 *)&lbl_80389D5C;
    fStack_154 = fStack_158;
    fn_800FAF2C(iVar20,param_1 + 0x44,&fStack_154,&fStack_158);
    fVar7 = *(float *)(u8 *)&lbl_80389E0C;
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * fStack_154;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * fStack_158;
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * *(float *)(u8 *)&lbl_80386320;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * *(float *)(u8 *)&lbl_80386320;
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * fVar7;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * fVar7;
    fn_8016F89C(iVar20);
    iVar18 = *(int *)(u8 *)&lbl_8038631C + iVar14;
    dVar29 = (double)(*(float *)(u8 *)&lbl_80389DD0 / *(float *)(iVar18 + 0x30));
    fVar3 = *pfVar19;
    fVar8 = *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x8) + iVar17);
    fVar4 = *(float *)(iVar18 + 0x38);
    fVar10 = (*(float *)(u8 *)&lbl_80389D5C / *(float *)(iVar18 + 0x20)) *
             *(float *)(u8 *)&lbl_80389DFC;
    fVar5 = *(float *)(iVar18 + 0x40);
    fVar6 = *(float *)(u8 *)&lbl_80389DF8;
    fn_800FAE3C(*(float *)(u8 *)&lbl_803862F8,*(float *)(u8 *)&lbl_803862FC,
                *(float *)(u8 *)&lbl_80389DE8,dVar29,dVar29,
                -(double)(float)(dVar29 * *(float *)(u8 *)&lbl_80389DA8 -
                                (double)(fVar4 + fVar6 + fVar3 / fVar10)),
                -(double)(float)(dVar29 * *(float *)(u8 *)&lbl_80389DA8 -
                                (double)(fVar5 + fVar6 + fVar8 / fVar10)),iVar20,4,
                *(u32 *)(iVar18 + 0x28),0,0x1020014);
    if (param_2 == 0) {
      iVar18 = param_1 + iVar12 * 0x10;
      *(float *)(param_1 + 0x70) = *(float *)(iVar18 + 0xc0);
      *(float *)(param_1 + 0x74) = *(float *)(iVar18 + 0xc4);
      *(float *)(param_1 + 0x78) = *(float *)(iVar18 + 200);
      *(float *)(param_1 + 0x7c) = *(float *)(iVar18 + 0xcc);
    }
    else {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389DB0;
      *(float *)(param_1 + 0x70) = *(float *)(u8 *)&lbl_80389D50;
      fT_uVar2 = *(float *)(u8 *)&lbl_80389DB4;
      *(float *)(param_1 + 0x74) = fT_uVar1;
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D5C;
      *(float *)(param_1 + 0x78) = fT_uVar2;
      *(float *)(param_1 + 0x7c) = fT_uVar1;
    }
    fStack_158 = *(float *)(u8 *)&lbl_80389D5C;
    fStack_154 = fStack_158;
    fn_800FAF2C(iVar20,param_1 + 0x44,&fStack_154,&fStack_158);
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * fStack_154;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * fStack_158;
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * *(float *)(u8 *)&lbl_80386320;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * *(float *)(u8 *)&lbl_80386320;
    fn_8016F89C(iVar20);
  }
  if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 1) {
    *(u32 *)((u32 *)((u8 *)&lbl_802D94D0 + 0x14) + iVar17) = 0;
  }
  fn_8015D1C4();
  fVar3 = *(float *)(u8 *)&lbl_80389D5C / *(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x24) + iVar17);
  fn_8015D8DC(fVar3,fVar3,*(float *)(u8 *)&lbl_80389D5C);
  fVar3 = *(float *)(*(int *)(u8 *)&lbl_8038631C + iVar14 + 0x30);
  fn_8015D8DC(fVar3,fVar3,*(float *)(u8 *)&lbl_80389D5C);
  fn_8015D8DC(*(float *)(u8 *)&lbl_80386320,*(float *)(u8 *)&lbl_80386320,
              *(float *)(u8 *)&lbl_80389D50);
  if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 1) {
    fn_8015D660(*(u32 *)((u32 *)((u8 *)&lbl_802D94D0 + 0x14) + iVar17));
  }
  else {
    fn_8015D660(*(int *)((u32 *)((u8 *)&lbl_802D94D0 + 0x14) + iVar17) + 0x8000);
  }
  fn_8015D840(-*pfVar19,-*(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x8) + iVar17),
              *(float *)(u8 *)&lbl_80389D50);
  fn_8015D25C(auStack_b0);
  fn_8015D1C4();
  if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] != 1) {
    fn_8015D660(*(int *)((u32 *)((u8 *)&lbl_802D94D0 + 0x14) + iVar17) + 0x8000);
  }
  fn_8015D840(-*pfVar19,-*(float *)((u32 *)((u8 *)&lbl_802D94D0 + 0x8) + iVar17),
              *(float *)(u8 *)&lbl_80389D50);
  fn_8015D25C(auStack_f0);
  if (*(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x2a) + iVar17) != 1) {
    fn_8015D214(auStack_b0);
    uStack_138 = *(u32 *)(u8 *)&lbl_80389D5C;
    fStack_140 = (float)(&lbl_802D80D0)[*(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x34) + iVar17) * 10];
    fStack_13c = (float)((f32 *)((u8 *)&lbl_802D80D0 + 0x8))[*(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x34) + iVar17) * 10];
    fn_8015EA1C(&fStack_140,&fStack_140);
    fn_800FADE0((fStack_140 + *(float *)(u8 *)&lbl_803862F8),
                (fStack_13c * *(float *)(&lbl_802D7DF8 + iVar13) +
                        *(float *)(u8 *)&lbl_803862FC),*(float *)(u8 *)&lbl_80389D50,
                *(float *)(u8 *)&lbl_80389D54,*(float *)(u8 *)&lbl_80389D54,iVar20
                ,4,((f32 *)((u8 *)&lbl_802D80D0 + 0x20))[*(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x34) + iVar17) * 10]);
    if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 3) {
      *(float *)(param_1 + 0x48) = *(float *)(u8 *)&lbl_80389D60;
      *(int *)(param_1 + 0x68) =
           (*(int *)((u32 *)((u8 *)&lbl_802D94D0 + 0x14) + iVar17) -
           ((f32 *)((u8 *)&lbl_802D80D0 + 0x14))[*(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x34) + iVar17) * 10]) + 0x10000;
    }
    else if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 1) {
      *(float *)(param_1 + 0x48) = *(float *)(u8 *)&lbl_80389D70;
      *(int *)(param_1 + 0x68) =
           *(int *)((u32 *)((u8 *)&lbl_802D94D0 + 0x14) + iVar17) +
           (0x18000 - ((f32 *)((u8 *)&lbl_802D80D0 + 0x14))[*(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x34) + iVar17) * 10]);
    }
    if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) == '\x01') {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D40;
      *(float *)(param_1 + 0x60) = fT_uVar1;
      *(float *)(param_1 + 100) = fT_uVar1;
    }
    else {
      fT_uVar1 = *(float *)(u8 *)&lbl_80389D5C;
      *(float *)(param_1 + 0x60) = fT_uVar1;
      *(float *)(param_1 + 100) = fT_uVar1;
    }
    fStack_158 = *(float *)(u8 *)&lbl_80389D5C;
    fStack_154 = fStack_158;
    fn_800FAF2C(iVar20,param_1 + 0x44,&fStack_154,&fStack_158);
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * fStack_154;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * fStack_158;
    *(float *)(param_1 + 0x60) = *(float *)(param_1 + 0x60) * *(float *)(u8 *)&lbl_80386324;
    *(float *)(param_1 + 100) = *(float *)(param_1 + 100) * *(float *)(u8 *)&lbl_80386324;
    if ((*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) != '\x01') && (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 3)) {
      *(u32 *)(param_1 + 0x84) = 0x10003214;
    }
    if (*(u8 *)((u8 *)&lbl_802A2E54 + 0x5) == '\a') {
      iVar13 = ((f32 *)((u8 *)&lbl_802D80D0 + 0x18))[*(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x34) + iVar17) * 10];
      if ((iVar13 == 7) && (*(u8 *)((u8 *)&lbl_802A2E54 + 0x8) == '\0')) {
        *(u32 *)(param_1 + 0x84) = *(u32 *)((u8 *)&lbl_8025B960 + 0x68);
      }
      else if ((iVar13 == 8) && (*(u8 *)((u8 *)&lbl_802A2E54 + 0x8) == '\x01')) {
        *(u32 *)(param_1 + 0x84) = *(u32 *)((u8 *)&lbl_8025B960 + 0x6c);
      }
      else if ((iVar13 == 9) && (*(u8 *)((u8 *)&lbl_802A2E54 + 0x8) == '\x02')) {
        *(u32 *)(param_1 + 0x84) = *(u32 *)((u8 *)&lbl_8025B960 + 0x70);
      }
      else if ((iVar13 == 10) && (*(u8 *)((u8 *)&lbl_802A2E54 + 0x8) == '\x03')) {
        *(u32 *)(param_1 + 0x84) = *(u32 *)((u8 *)&lbl_8025B960 + 0x74);
      }
    }
    fn_8016F89C(iVar20);
  }
  pfVar19 = (float *)&lbl_802D80D0;
  iVar13 = 0;
  do {
    if (*(short *)(u8 *)&lbl_80386318 <= iVar13) {
      if (((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c] == 1) {
        if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) == '\x01') {
          fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x1e,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x11,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x12,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x13,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D98,*(float *)(u8 *)&lbl_80389D98,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x14,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x15,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x16,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x17,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x18,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,5,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,6,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,4,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x10,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xf,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xb,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xe,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xd,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xc,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,10,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,9,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,8,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,7,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,3,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,1,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x19,0);
        }
        else {
          fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x1e,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x11,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x12,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x13,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D9C,*(float *)(u8 *)&lbl_80389D9C,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x14,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x15,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x16,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x17,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x18,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,5,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,6,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,4,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x10,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xf,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xb,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xe,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xd,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xc,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,10,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,9,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,8,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,7,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,3,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,1,0);
          fn_801012D4(*(float *)(u8 *)&lbl_80389D58,*(float *)(u8 *)&lbl_80389D58,
                      *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x19,0);
        }
      }
      else if (*(u32 *)((u8 *)&lbl_802A2B60 + 0x13d) == '\x01') {
        fn_801012D4(*(float *)(u8 *)&lbl_80389E10,*(float *)(u8 *)&lbl_80389E10,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x1e,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x11,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x12,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,2,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x13,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D98,*(float *)(u8 *)&lbl_80389D98,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x14,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x15,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x16,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x17,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x18,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D98,*(float *)(u8 *)&lbl_80389D98,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,6,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D98,*(float *)(u8 *)&lbl_80389D98,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,4,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D98,*(float *)(u8 *)&lbl_80389D98,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,5,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xc,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xd,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xe,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xf,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x10,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,7,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,8,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,9,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,10,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xb,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,3,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,1,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E14,*(float *)(u8 *)&lbl_80389E14,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x19,0);
      }
      else {
        fn_801012D4(*(float *)(u8 *)&lbl_80389D80,*(float *)(u8 *)&lbl_80389D80,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x1e,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x11,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x12,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,2,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x13,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389E18,*(float *)(u8 *)&lbl_80389E18,
                    *(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x14,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x15,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x16,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x17,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x18,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,6,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,4,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,5,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xc,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xd,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xe,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xf,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0x10,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,7,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,8,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,9,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,10,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,0xb,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,3,0);
        fn_801012D4(*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,*(float *)(u8 *)&lbl_80389D5C,iVar20,auStack_b0,1,0);
      }
      return;
    }
    if ((iVar13 != *(short *)((u32 *)((u8 *)&lbl_802D94D0 + 0x34) + iVar17)) && (*(char *)(pfVar19 + 7) == '\0')) {
      fn_8015D214(auStack_f0);
      fStack_150 = *pfVar19;
      fStack_14c = pfVar19[2];
      uStack_148 = *(u32 *)(u8 *)&lbl_80389D50;
      fn_8015EA1C(&fStack_150,&fStack_150);
      sVar9 = ((u32 *)((u8 *)&lbl_802D94D0 + 0x18))[iVar12 * 0x1c];
      pfVar19[3] = fStack_150;
      pfVar19[4] = fStack_14c;
      if (sVar9 == 1) {
        if ((((fStack_110 <= fStack_150) && (fStack_150 <= fStack_f8)) && (fStack_10c <= fStack_14c)
            ) && (fStack_14c <= fStack_f4)) {
LAB_80100050:
          fVar3 = *(float *)(u8 *)&lbl_80389D50;
          pfVar19[3] = fVar3;
          pfVar19[4] = fVar3;
        }
      }
      else {
        fVar3 = *(float *)(u8 *)&lbl_80389D84 * fStack_110;
        fVar3 = fVar3 * fVar3;
        fVar3 = fVar3 + fVar3;
        dVar29 = (double)fVar3;
        if (dVar29 <= *(float *)(u8 *)&lbl_80389D50) {
          if (*(float *)(u8 *)&lbl_80389D50 <= dVar29) {
            uVar16 = (u32)fVar3 & 0x7f800000;
            if (uVar16 == 0x7f800000) {
              if (((u32)fVar3 & 0x7fffff) == 0) {
                iVar14 = 2;
              }
              else {
                iVar14 = 1;
              }
            }
            else if ((uVar16 < 0x7f800000) && (!uVar16)) {
              if (((u32)fVar3 & 0x7fffff) == 0) {
                iVar14 = 3;
              }
              else {
                iVar14 = 5;
              }
            }
            else {
              iVar14 = 4;
            }
            if (iVar14 == 1) {
              dVar29 = (double)lbl_80385AA8;
            }
          }
          else {
            dVar29 = (double)lbl_80385AA8;
          }
        }
        else {
          dVar25 = (double)__frsqrte(dVar29);
          dVar27 = *(double *)(u8 *)&lbl_80389D88;
          dVar26 = *(double *)(u8 *)&lbl_80389D90;
          dVar25 = dVar27 * dVar25 * -(dVar29 * dVar25 * dVar25 - dVar26);
          dVar25 = dVar27 * dVar25 * -(dVar29 * dVar25 * dVar25 - dVar26);
          dVar29 = (double)(float)(dVar29 * dVar27 * dVar25 * -(dVar29 * dVar25 * dVar25 - dVar26));
        }
        fVar3 = fStack_150 * fStack_150 + fStack_14c * fStack_14c;
        dVar25 = (double)fVar3;
        if (dVar25 <= *(float *)(u8 *)&lbl_80389D50) {
          if (*(float *)(u8 *)&lbl_80389D50 <= dVar25) {
            uVar16 = (u32)fVar3 & 0x7f800000;
            if (uVar16 == 0x7f800000) {
              if (((u32)fVar3 & 0x7fffff) == 0) {
                iVar14 = 2;
              }
              else {
                iVar14 = 1;
              }
            }
            else if ((uVar16 < 0x7f800000) && (uVar16 == 0)) {
              if (((u32)fVar3 & 0x7fffff) == 0) {
                iVar14 = 3;
              }
              else {
                iVar14 = 5;
              }
            }
            else {
              iVar14 = 4;
            }
            if (iVar14 == 1) {
              dVar25 = (double)lbl_80385AA8;
            }
          }
          else {
            dVar25 = (double)lbl_80385AA8;
          }
        }
        else {
          dVar26 = (double)__frsqrte(dVar25);
          dVar28 = *(double *)(u8 *)&lbl_80389D88;
          dVar27 = *(double *)(u8 *)&lbl_80389D90;
          dVar26 = dVar28 * dVar26 * -(dVar25 * dVar26 * dVar26 - dVar27);
          dVar26 = dVar28 * dVar26 * -(dVar25 * dVar26 * dVar26 - dVar27);
          dVar25 = (double)(float)(dVar25 * dVar28 * dVar26 * -(dVar25 * dVar26 * dVar26 - dVar27));
        }
        if ((*(u32 *)((u8 *)&lbl_802A2B60 + 0x13c) == '\x14') && (*(s32 *)(pfVar19 + 6) == 1)) {
          dVar29 = (double)(float)(dVar29 * *(float *)(u8 *)&lbl_80389D80);
        }
        if (dVar25 <= dVar29) goto LAB_80100050;
      }
    }
    pfVar19 = pfVar19 + 10;
    iVar13 = iVar13 + 1;
  } while( true );
}
