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
extern u32 DAT_803655fc;
extern u32 DAT_80365600;
extern u32 DAT_80365604;
extern u32 DAT_80365608;
extern s32 LAB_801ad378;
extern s32 lbl_803655F8;
extern s32 lbl_8036560C;
void fn_801AD220(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined4 *puVar6;
  uint uVar7;
  
  if (lbl_803655F8 == 0) {
    if (DAT_803655fc == 0) {
      DAT_80365600 = 0x20;
      DAT_80365604 = 0x40000;
      DAT_80365608 = ARAlloc(0x40000);
    }
    memset(&lbl_8036560C,0,0x180);
    iVar1 = DAT_80365608;
    *((s32 *) &uVar2) = DAT_80365600;
    puVar6 = (unsigned int *) (&lbl_8036560C);
    iVar3 = 0;
    if (DAT_80365600 != 0) {
      uVar7 = DAT_80365600 >> 3;
      if (uVar7 != 0) {
        do {
          puVar6[1] = (uint)(iVar1 + iVar3) >> 1;
          puVar6[2] = 0x1000;
          puVar6[4] = (uint)(iVar1 + iVar3 + 0x2000) >> 1;
          puVar6[5] = 0x1000;
          puVar6[7] = (uint)(iVar1 + iVar3 + 0x4000) >> 1;
          puVar6[8] = 0x1000;
          puVar6[10] = (uint)(iVar3 + iVar1 + 0x6000) >> 1;
          iVar4 = iVar3 + 0xc000;
          puVar6[0xb] = 0x1000;
          puVar6[0xd] = (uint)(iVar1 + iVar3 + 0x8000) >> 1;
          iVar5 = iVar3 + 0xe000;
          puVar6[0xe] = 0x1000;
          puVar6[0x10] = (uint)(iVar1 + iVar3 + 0xa000) >> 1;
          iVar3 = iVar3 + 0x10000;
          puVar6[0x11] = 0x1000;
          puVar6[0x13] = (uint)(iVar1 + iVar4) >> 1;
          puVar6[0x14] = 0x1000;
          puVar6[0x16] = (uint)(iVar1 + iVar5) >> 1;
          puVar6[0x17] = 0x1000;
          puVar6 = puVar6 + 0x18;
          uVar7 = uVar7 - 1;
        } while (uVar7 != 0);
        uVar2 = uVar2 & 7;
        if (uVar2 == 0) goto LAB_801ad378;
      }
      do {
        uVar7 = iVar1 + iVar3;
        iVar3 = iVar3 + 0x2000;
        puVar6[1] = uVar7 >> 1;
        puVar6[2] = 0x1000;
        puVar6 = puVar6 + 3;
        uVar2 = uVar2 - 1;
      } while (uVar2 != 0);
    }
  }
LAB_801ad378:
  lbl_803655F8 = lbl_803655F8 + 1;
  return;
}
