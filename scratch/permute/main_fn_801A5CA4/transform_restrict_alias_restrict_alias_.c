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
extern u32 lbl_80217B48;
int fn_801A5CA4(ushort * __restrict param_1, int param_2, undefined2 * __restrict param_3, short * __restrict param_4, short param_5, short param_6, ushort * __restrict param_7, short param_8, short param_9) {
    ushort *self = param_1;
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar4 = 0;
  iVar6 = (int)*param_4;
  iVar5 = (int)param_4[1];
  while( true ) {
    if (param_2 <= iVar4) {
      *param_4 = (short)iVar6;
      param_4[1] = (short)iVar5;
      return param_2;
    }
    uVar2 = *self;
    if (((int)(short)uVar2 & 0x8000U) != 0) break;
    uVar3 = *param_7;
    *param_7 = param_9 + uVar3 * param_8;
    iVar7 = (int)(short)(((uVar2 ^ uVar3) & 0x1fff) + 1);
    *param_7 = *param_7 & 0x7fff;
    iVar8 = 0x10;
    self = self + 1;
    do {
      cVar1 = *(char *)self;
      self = (ushort *)((int)self + 1);
      iVar5 = ((int)cVar1 >> 4) * iVar7 + (param_5 * iVar6 + param_6 * iVar5 >> 0xc);
      if ((0x7fff < iVar5) || (iVar5 < -0x8000)) {
        if (iVar5 < -0x8000) {
          iVar5 = -0x8000;
        }
        else if (0x7fff < iVar5) {
          iVar5 = 0x7fff;
        }
      }
      *param_3 = (short)iVar5;
      iVar6 = *(int *)(&lbl_80217B48 + ((int)cVar1 & 0xfU) * 4) * iVar7 +
              (param_5 * iVar5 + param_6 * iVar6 >> 0xc);
      if ((0x7fff < iVar6) || (iVar6 < -0x8000)) {
        if (iVar6 < -0x8000) {
          iVar6 = -0x8000;
        }
        else if (0x7fff < iVar6) {
          iVar6 = 0x7fff;
        }
      }
      param_3[1] = (short)iVar6;
      param_3 = param_3 + 2;
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
    iVar4 = iVar4 + 1;
  }
  return iVar4;
}

int _selftest_fixture_probe(void) { return 7; }
