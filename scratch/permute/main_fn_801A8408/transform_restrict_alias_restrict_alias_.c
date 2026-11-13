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
extern u32 lbl_80218DA8;
extern u32 lbl_80218DF4;
uint fn_801A8408(int param_1, char * __restrict param_2, uint param_3, uint param_4, uint param_5) {
    char *self = param_2;
  byte bVar1;
  uint uVar2;
  size_t sVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  uint uVar9;
  
  if (param_1 == 0) {
    fn_801A8084(lbl_80218DA8);
    uVar2 = 0xffffffff;
  }
  else if (*(int *)(param_1 + 0x24) < 0x10) {
    if (self == (char *)0x0) {
      fn_801A8084(lbl_80218DF4);
      uVar2 = 0xffffffff;
    }
    else {
      iVar5 = *(int *)(param_1 + 0x1c) + 0xf;
      iVar6 = iVar5 >> 0x1f;
      puVar8 = (uint *)(param_1 + *(int *)(param_1 + 0x1c) * 0x20 + 0x38);
      iVar6 = *(int *)(param_1 + ((iVar6 * 0x10 | (uint)(iVar5 * 0x10000000 + iVar6) >> 0x1c) -
                                 iVar6) * 0x20 + 0x38);
      uVar2 = iVar6 + 1U & ~((int)~(iVar6 + 0x80000001U | 0x7fffffffU - iVar6) >> 0x1f);
      *puVar8 = uVar2;
      puVar8[1] = (uint)self;
      sVar3 = strlen(self);
      puVar8[2] = 0;
      uVar7 = 0;
      if (sVar3 != 0) {
        if ((8 < sVar3) && (uVar9 = sVar3 - 1 >> 3, sVar3 != 8)) {
          do {
            pbVar4 = (byte *)(self + uVar7);
            uVar7 = uVar7 + 8;
            puVar8[2] = puVar8[2] + (uint)*pbVar4;
            puVar8[2] = puVar8[2] + (uint)pbVar4[1];
            puVar8[2] = puVar8[2] + (uint)pbVar4[2];
            puVar8[2] = puVar8[2] + (uint)pbVar4[3];
            puVar8[2] = puVar8[2] + (uint)pbVar4[4];
            puVar8[2] = puVar8[2] + (uint)pbVar4[5];
            puVar8[2] = puVar8[2] + (uint)pbVar4[6];
            puVar8[2] = puVar8[2] + (uint)pbVar4[7];
            uVar9 = uVar9 - 1;
          } while (uVar9 != 0);
        }
  pbVar4 = (byte *)(self + uVar7);
         iVar6 = sVar3 - uVar7;
        if (uVar7 < sVar3) {
          do {
            bVar1 = *pbVar4;
            pbVar4 = pbVar4 + 1;
            puVar8[2] = puVar8[2] + (uint)bVar1;
            iVar6 = iVar6 + -1;
          } while (iVar6 != 0);
        }
      }
      puVar8[4] = param_4;
      puVar8[5] = param_5;
      puVar8[3] = param_3;
      puVar8[6] = 0;
      puVar8[7] = 0;
      *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + 1;
      iVar5 = *(int *)(param_1 + 0x1c) + 1;
      iVar6 = iVar5 >> 0x1f;
      *(uint *)(param_1 + 0x1c) =
           (iVar6 * 0x10 | (uint)(iVar5 * 0x10000000 + iVar6) >> 0x1c) - iVar6;
      if (*(char *)(param_1 + 1) == '\x01') {
        *(undefined1 *)(param_1 + 1) = 2;
      }
    }
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}
