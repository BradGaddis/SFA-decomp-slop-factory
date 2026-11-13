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
void fn_80176D58(float * __restrict param_1, float * __restrict param_2) {
    float *self = param_1;
  float fVar1;
  float fVar2;
  uint uVar3;
  float *pfVar4;
  float fVar5;
  float *pfVar6;
  float *pfVar7;
  
  if (param_2 > self) {
    uVar3 = (int)param_2 - (int)self;
    if ((int)(((int)uVar3 >> 3) + (uint)((int)uVar3 < 0 && (uVar3 & 7) != 0)) < 0x15) {
      pfVar6 = param_2 + -2;
      uVar3 = (uint)((int)param_2 - (int)self) >> 3;
      if (pfVar6 >= self) {
        do {
          fVar1 = *pfVar6;
          fVar2 = pfVar6[1];
          pfVar7 = pfVar6;
          while( true ) {
            pfVar4 = pfVar7 + 2;
            if ((fVar1 <= *pfVar4) || (param_2 < pfVar4)) break;
            *pfVar7 = *pfVar4;
            pfVar7[1] = pfVar7[3];
            pfVar7 = pfVar4;
          }
          *pfVar7 = fVar1;
          pfVar6 = pfVar6 + -2;
          pfVar7[1] = fVar2;
          uVar3 = uVar3 - 1;
        } while (uVar3 != 0);
      }
    }
    else {
      fVar1 = self[((int)(((int)uVar3 >> 3) + (uint)((int)uVar3 < 0 && (uVar3 & 7) != 0)) / 2) *
                      2 + 2];
      pfVar6 = param_2;
      pfVar7 = self;
      while( true ) {
        for (; fVar2 = pfVar7[0], fVar2 < fVar1; pfVar7 = pfVar7 + 2) {
        }
        for (; fVar1 < *pfVar6; pfVar6 = pfVar6 + -2) {
        }
        if (pfVar7 >= pfVar6) break;
        fVar5 = pfVar7[1];
        *pfVar7 = *pfVar6;
        pfVar7[1] = pfVar6[1];
        pfVar7 = pfVar7 + 2;
        *pfVar6 = fVar2;
        pfVar6[1] = fVar5;
        pfVar6 = pfVar6 + -2;
      }
      fn_80176D58(self,pfVar7 + -2);
      fn_80176D58(pfVar7,param_2);
    }
  }
  return;
}
