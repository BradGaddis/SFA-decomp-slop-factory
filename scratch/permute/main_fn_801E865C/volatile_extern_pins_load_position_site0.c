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
extern volatile u32 lbl_8021C020;
void fn_801E865C(float * __restrict param_1, float * __restrict param_2) {
    float *self = param_1;
    u16 s0;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
    u32 b0;
  
  *((s32 *) &fVar11) = lbl_8021C020;
  fVar1 = self[1];
  fVar2 = self[3];
  fVar3 = self[5];
  fVar4 = self[6];
  fVar5 = *self;
  fVar6 = self[4];
  fVar7 = self[2];
  fVar8 = self[8];
  fVar9 = self[7];
  fVar10 = (fVar9 * fVar7 * fVar2 + fVar8 * fVar5 * fVar6 + fVar4 * fVar1 * fVar3) -
           (fVar4 * fVar7 * fVar6 + fVar9 * fVar5 * fVar3 + fVar8 * fVar1 * fVar2);
  *param_2 = lbl_8021C020 * ((fVar6 * fVar8 - fVar3 * fVar9) / fVar10);
  param_2[1] = fVar11 * (-(fVar1 * fVar8 - fVar7 * fVar9) / fVar10);
  param_2[2] = fVar11 * ((fVar1 * fVar3 - fVar7 * fVar6) / fVar10);
  param_2[3] = fVar11 * (-(fVar2 * fVar8 - fVar3 * fVar4) / fVar10);
  param_2[4] = fVar11 * ((fVar5 * fVar8 - fVar7 * fVar4) / fVar10);
  param_2[5] = fVar11 * (-(fVar5 * fVar3 - fVar7 * fVar2) / fVar10);
  param_2[6] = fVar11 * ((fVar2 * fVar9 - fVar6 * fVar4) / fVar10);
  param_2[7] = fVar11 * (-(fVar5 * fVar9 - fVar1 * fVar4) / fVar10);
  param_2[8] = fVar11 * ((fVar5 * fVar6 - fVar1 * fVar2) / fVar10);
  return;
}
