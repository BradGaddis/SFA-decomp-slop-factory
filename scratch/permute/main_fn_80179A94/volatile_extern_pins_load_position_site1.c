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

extern f32 lbl_8038AE28;
extern volatile $f32 $lbl_8038AE2C;
extern f64 lbl_8038AE30;
extern f64 lbl_8038AE38;
extern u32 fn_801781FC();
extern u32 fn_8017886C();
extern u32 fn_80178E98();
extern int fn_801EFB1C();
void fn_80179A94(float *param_1,int *param_2,u32 *param_3)

{
  u16 uVar1;
  short sVar2;
  u16 uVar3;
  float fVar4;
  float fVar5;
  u32 uVar6;
  short sVar7;
  int unaff_r2;
  u8 *puVar8;
  u16 *puVar9;
  int iVar10;
  u32 uVar11;
  float *pfVar12;
  u32 uVar13;
  short sVar14;
  short sVar15;
  int iVar16;
  float *pfVar17;
  int iVar18;
  double dVar19;
  double dVar20;
  u32 local_3fe8;
  u32 local_3fe4;
  u32 local_3fe0;
  u32 local_3fd0;
  u32 local_3fbc;
  u32 local_3fb4;
  u32 local_3fa0;
  short local_3f98;
  short sStack_3f96;
  float local_3f88 [6];
  short local_3f70 [7988];
  u64 local_108;
  double local_100;
  double local_f8;
  u32 local_f0;
  u32 uStack_ec;
  u32 local_e8;
  u32 uStack_e4;
  u32 local_e0;
  u32 uStack_dc;
  u32 local_a4;
  u32 local_9c;
  short local_98;
  
  puVar9 = (u16 *)*param_2;
  if ((*puVar9 & 0x100) == 0) {
    uVar11 = *(u8 *)((int)puVar9 + 0xf) & 0xf;
    if (uVar11 < 2) {
      uVar13 = (u32)(float)param_2[7];
      local_108 = (double)(s64)(int)uVar13;
      iVar16 = uVar13 + 1;
      if ((int)(u32)puVar9[2] <= iVar16) {
        iVar16 = fn_801EFB1C();
        param_2[6] = iVar16;
        fn_801781FC(param_1,param_2,param_3);
        return;
      }
      local_108 = (double)CONCAT44(0x43300000,uVar13 ^ 0x80000000);
      fVar4 = (float)param_2[7] - (float)(local_108 - lbl_8038AE38);
      if (lbl_8038AE2C == fVar4) {
        iVar16 = fn_801EFB1C();
        param_2[6] = iVar16;
        for (iVar16 = 0; iVar16 < (int)(u32)*(u16 *)(*param_2 + 2); iVar16 = iVar16 + 1) {
          fn_8017886C(param_1,param_2,param_3,iVar16);
          param_1 = param_1 + 8;
        }
        return;
      }
      if (lbl_8038AE28 == fVar4) {
        param_2[6] = iVar16;
        for (iVar16 = 0; iVar16 < (int)(u32)*(u16 *)(*param_2 + 2); iVar16 = iVar16 + 1) {
          fn_8017886C(param_1,param_2,param_3,iVar16);
          param_1 = param_1 + 8;
        }
        return;
      }
    }
    else {
      local_108 = (double)CONCAT44(0x43300000,uVar11 ^ 0x80000000);
      dVar19 = lbl_8038AE38;
      uVar6 = puVar9[2] / uVar11;
      fVar4 = (float)param_2[7] / (float)(local_108 - dVar19);
      uVar13 = (u32)fVar4;
      local_100 = (double)(s64)(int)uVar13;
      iVar16 = uVar13 + 1;
      if ((int)uVar6 < iVar16) {
        iVar18 = (int)(float)param_2[7];
        local_f8 = (double)(s64)iVar18;
        local_f0 = 0x43300000;
        uStack_e4 = (u32)puVar9[2] - uVar6 * uVar11 ^ 0x80000000;
        local_e8 = 0x43300000;
        uStack_ec = iVar18 - (iVar18 / (int)uVar11) * uVar11 ^ 0x80000000;
        fVar4 = (float)((double)CONCAT44(0x43300000,uStack_ec) - dVar19) /
                (float)((double)CONCAT44(0x43300000,uStack_e4) - dVar19);
      }
      else {
        uStack_dc = uVar13 ^ 0x80000000;
        local_e0 = 0x43300000;
        fVar4 = fVar4 - (float)((double)CONCAT44(0x43300000,uStack_dc) - dVar19);
      }
      if (lbl_8038AE2C == fVar4) {
        param_2[6] = uVar13;
        for (iVar16 = 0; iVar16 < (int)(u32)*(u16 *)(*param_2 + 2); iVar16 = iVar16 + 1) {
          fn_8017886C(param_1,param_2,param_3,iVar16);
          param_1 = param_1 + 8;
        }
        return;
      }
      if (lbl_8038AE28 == fVar4) {
        param_2[6] = iVar16;
        for (iVar16 = 0; iVar16 < (int)(u32)*(u16 *)(*param_2 + 2); iVar16 = iVar16 + 1) {
          fn_8017886C(param_1,param_2,param_3,iVar16);
          param_1 = param_1 + 8;
        }
        return;
      }
    }
    param_2[6] = uVar13;
    pfVar12 = param_1;
    for (iVar18 = 0; iVar18 < (int)(u32)*(u16 *)(*param_2 + 2); iVar18 = iVar18 + 1) {
      fn_8017886C(pfVar12,param_2,param_3,iVar18);
      pfVar12 = pfVar12 + 8;
    }
    pfVar17 = local_3f88;
    param_2[6] = iVar16;
    pfVar12 = pfVar17;
    for (iVar16 = 0; iVar16 < (int)(u32)*(u16 *)(*param_2 + 2); iVar16 = iVar16 + 1) {
      fn_8017886C(pfVar12,param_2,param_3,iVar16);
      pfVar12 = pfVar12 + 8;
    }
    dVar19 = lbl_8038AE38;
    dVar20 = lbl_8038AE30;
    for (iVar16 = 0; iVar16 < (int)(u32)*(u16 *)(*param_2 + 2); iVar16 = iVar16 + 1) {
      *param_1 = fVar4 * (*pfVar17 - *param_1) + *param_1;
      param_1[1] = fVar4 * (pfVar17[1] - param_1[1]) + param_1[1];
      param_1[2] = fVar4 * (pfVar17[2] - param_1[2]) + param_1[2];
      uVar3 = *(u16 *)(param_1 + 6);
      fVar5 = param_1[6];
      uVar1 = *(u16 *)(param_1 + 7);
      sVar2 = *(short *)(pfVar17 + 6);
      local_3fa0 = CONCAT22(uVar1,sVar2);
      sVar7 = sVar2 - uVar3;
      sVar15 = *(short *)((int)pfVar17 + 0x1a) - *(short *)((int)param_1 + 0x1a);
      sVar14 = *(short *)(pfVar17 + 7) - uVar1;
      local_f8 = (double)(CONCAT44(0x43300000,(int)sVar7) ^ 0x80000000);
      uVar13 = (int)sVar14 ^ 0x80000000;
      local_100 = (double)(CONCAT44(0x43300000,(int)sVar15) ^ 0x80000000);
      local_108 = (double)(CONCAT44(0x43300000,(int)sVar15) ^ 0x80000000);
      local_3fd0 = CONCAT22(sVar7,sVar15);
      sVar2 = (sVar2 + -0x8000) - uVar3;
      sVar15 = (-0x8000 - *(short *)((int)pfVar17 + 0x1a)) - *(short *)((int)param_1 + 0x1a);
      local_98 = (*(short *)(pfVar17 + 7) + -0x8000) - uVar1;
      uVar6 = (int)sVar2 ^ 0x80000000;
      uVar11 = (int)sVar15 ^ 0x80000000;
      local_3fbc = (u32)uVar1 << 0x10;
      local_3fb4 = CONCAT22(sVar2,sVar15);
      if ((float)((double)CONCAT44(0x43300000,(int)local_98 ^ 0x80000000U) - dVar19) *
          (float)((double)CONCAT44(0x43300000,(int)local_98 ^ 0x80000000U) - dVar19) +
          (float)((double)CONCAT44(0x43300000,uVar6) - dVar19) *
          (float)((double)CONCAT44(0x43300000,uVar6) - dVar19) +
          (float)((double)CONCAT44(0x43300000,uVar11) - dVar19) *
          (float)((double)CONCAT44(0x43300000,uVar11) - dVar19) <=
          (float)((double)CONCAT44(0x43300000,uVar13) - dVar19) *
          (float)((double)CONCAT44(0x43300000,uVar13) - dVar19) +
          (float)((double)CONCAT44(0x43300000,(int)sVar7 ^ 0x80000000) - dVar19) *
          (float)(local_f8 - dVar19) + (float)(local_100 - dVar19) * (float)(local_108 - dVar19)) {
        local_a4 = local_3fbc;
        local_9c = local_3fb4;
      }
      else {
        local_a4 = local_3fa0;
        local_9c = local_3fd0;
        local_98 = sVar14;
      }
      pfVar17 = pfVar17 + 8;
      local_3f98 = (short)((u32)local_9c >> 0x10);
      sStack_3f96 = (short)local_9c;
      *(short *)(param_1 + 6) =
           (short)(int)(fVar4 * (float)((double)CONCAT44(0x43300000,(int)local_3f98 ^ 0x80000000) -
                                       dVar19) +
                       (float)((double)CONCAT44(0x43300000,(u32)uVar3) - dVar20));
      *(short *)((int)param_1 + 0x1a) =
           (short)(int)(fVar4 * (float)((double)CONCAT44(0x43300000,(int)sStack_3f96 ^ 0x80000000) -
                                       dVar19) +
                       (float)((double)CONCAT44(0x43300000,(u32)fVar5 & 0xffff) - dVar20));
      *(short *)(param_1 + 7) =
           (short)(int)(fVar4 * (float)((double)CONCAT44(0x43300000,(int)local_98 ^ 0x80000000) -
                                       dVar19) +
                       (float)((double)CONCAT44(0x43300000,local_a4 >> 0x10) - dVar20));
      param_1 = param_1 + 8;
    }
    return;
  }
  if ((*(u16 *)*param_3 & 0x100) != 0) {
    return;
  }
  iVar18 = 0;
  iVar16 = 0;
  do {
    if ((int)(u32)*(u16 *)(*param_2 + 2) <= iVar18) {
      return;
    }
    fn_80178E98(param_2,param_1,iVar18);
    if ((param_3 != (u32 *)0x0) && (*(char *)(param_2[2] + iVar16 + 4) == '\a')) {
      iVar10 = param_3[6];
      uVar3 = *(u16 *)*param_3;
      if (((uVar3 & 2) == 0) || ((*(u8 *)(param_3[2] + iVar16 + 7) & 2) == 0)) {
        if (((uVar3 & 4) != 0) && (iVar10 != 0)) {
          if ((*(u8 *)(param_3[2] + iVar16 + 7) & 4) == 0) {
            puVar8 = (u8 *)
                     (*(int *)(param_3[1] + 0xc) +
                     (iVar10 + -1) * (u32)((u16 *)*param_3)[3] +
                     *(int *)(param_3[2] + iVar16 + 8) + param_3[4]);
            goto LAB_80179bc4;
          }
          iVar10 = 0;
        }
        puVar8 = (u8 *)
                 (*(int *)(param_3[2] + iVar16 + 0xc) +
                 iVar10 * *(int *)(param_3[1] + 0xc) + param_3[4]);
      }
      else {
        puVar8 = (u8 *)0x0;
      }
LAB_80179bc4:
      local_3fe0 = (float)CONCAT13(puVar8[3],CONCAT12(puVar8[2],CONCAT11(puVar8[1],*puVar8)));
      *param_1 = local_3fe0;
      local_3fe4 = (float)CONCAT13(puVar8[7],CONCAT12(puVar8[6],CONCAT11(puVar8[5],puVar8[4])));
      param_1[1] = local_3fe4;
      local_3fe8 = (float)CONCAT13(puVar8[0xb],CONCAT12(puVar8[10],CONCAT11(puVar8[9],puVar8[8])));
      param_1[2] = local_3fe8;
    }
    param_1 = param_1 + 8;
    iVar16 = iVar16 + 0x10;
    iVar18 = iVar18 + 1;
  } while( true );
}
