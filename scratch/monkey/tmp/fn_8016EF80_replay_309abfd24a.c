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
void fn_8016EF80(double *param_1,double *param_2,double *param_3,double *param_4,double *param_5,
                int param_6)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  double dVar26;
  double dVar27;
  double dVar28;
  double dVar29;
  double dVar30;
  double dVar31;
  double dVar32;
  double dVar33;
  double dVar34;
  double dVar35;
  double dVar36;
  double dVar37;
  double dVar38;
  double dVar39;
  double dVar40;
  
  param_6 = param_6 + -1;
  dVar11 = *param_1;
  dVar12 = param_1[1];
  dVar17 = *(double *)((int)param_1 + 0x24);
  dVar19 = *param_4;
  dVar18 = *(double *)((int)param_1 + 0x2c);
  dVar21 = *param_4;
  dVar39 = *param_3;
  dVar13 = *(double *)((int)param_1 + 0xc);
  dVar14 = *(double *)((int)param_1 + 0x14);
  dVar23 = *param_4;
  dVar16 = param_1[4];
  dVar31 = *param_2;
  dVar15 = param_1[3];
  dVar32 = param_2[1];
  dVar33 = *(double *)((int)param_2 + 0xc);
  dVar34 = *(double *)((int)param_2 + 0x14);
  dVar35 = param_2[3];
  dVar36 = param_2[4];
  dVar37 = *(double *)((int)param_2 + 0x24);
  dVar38 = *(double *)((int)param_2 + 0x2c);
  dVar20 = *param_4;
  dVar22 = *param_4;
  dVar24 = (dVar35 * dVar21 + dVar33 * dVar19 + dVar31 * dVar19 + dVar37) * dVar39 +
           (dVar15 * dVar21 + dVar13 * dVar19 + dVar11 * dVar19 + dVar17) * dVar39;
  dVar25 = (dVar36 * dVar21 + dVar34 * dVar19 + dVar32 * dVar19 + dVar38) * dVar39 +
           (dVar16 * dVar21 + dVar14 * dVar19 + dVar12 * dVar19 + dVar18) * dVar39;
  dVar26 = (dVar35 * dVar23 + dVar33 * dVar23 + dVar31 * dVar21) * dVar39 +
           (dVar15 * dVar23 + dVar13 * dVar23 + dVar11 * dVar21) * dVar39;
  dVar19 = *param_4;
  dVar21 = (dVar36 * dVar23 + dVar34 * dVar23 + dVar32 * dVar21) * dVar39 +
           (dVar16 * dVar23 + dVar14 * dVar23 + dVar12 * dVar21) * dVar39;
  do {
    dVar23 = dVar11 * dVar20;
    *param_5 = dVar24;
    dVar39 = dVar12 * dVar20;
    *(double *)((int)param_5 + 2) = dVar25;
    dVar29 = dVar11 * dVar22;
    *param_5 = dVar26;
    dVar30 = dVar12 * dVar22;
    *(double *)((int)param_5 + 2) = dVar21;
    dVar5 = dVar13 * dVar20;
    dVar6 = dVar14 * dVar20;
    dataCacheBlockTouch((int)param_4 + 0x1c);
    dVar21 = dVar14 * dVar19;
    dVar24 = dVar15 * dVar22;
    dVar25 = dVar16 * dVar22;
    dVar40 = *param_3;
    dVar7 = dVar16 * dVar19;
    dVar26 = dVar31 * dVar20;
    dVar1 = dVar32 * dVar20;
    dataCacheBlockTouch((int)param_5 + 0x1e);
    dVar27 = dVar31 * dVar22;
    dVar28 = dVar32 * dVar22;
    dVar8 = dVar33 * dVar20;
    dVar9 = dVar34 * dVar20;
    dVar20 = *param_4;
    dVar2 = dVar34 * dVar19;
    dVar3 = dVar35 * dVar22;
    dVar4 = dVar36 * dVar22;
    dVar10 = dVar36 * dVar19;
    dVar22 = *param_4;
    dVar24 = (dVar3 + dVar8 + dVar26 + dVar37) * dVar40 +
             (dVar24 + dVar5 + dVar23 + dVar17) * dVar40;
    dVar25 = (dVar4 + dVar9 + dVar1 + dVar38) * dVar40 + (dVar25 + dVar6 + dVar39 + dVar18) * dVar40
    ;
    dVar26 = (dVar35 * dVar19 + dVar33 * dVar19 + dVar27) * dVar40 +
             (dVar15 * dVar19 + dVar13 * dVar19 + dVar29) * dVar40;
    dVar19 = *param_4;
    dVar21 = (dVar10 + dVar2 + dVar28) * dVar40 + (dVar7 + dVar21 + dVar30) * dVar40;
    param_6 = param_6 + -1;
  } while (param_6 != 0);
  *param_5 = dVar24;
  *(double *)((int)param_5 + 2) = dVar25;
  *param_5 = dVar26;
  *(double *)((int)param_5 + 2) = dVar21;
  return;
}
