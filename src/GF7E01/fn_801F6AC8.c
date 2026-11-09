typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef short s16;
typedef int s32;

extern u8 lbl_80386BE0;
extern void __begin_critical_region(int);
extern void __end_critical_region(int);

int fn_801F6AC8(int param_1)
{
  int iVar7;
  int iVar5;
  int iVar4;
  u16 uVar3;
  u32 uVar2;
  u8 *pcVar6;

  __begin_critical_region(2);
  iVar4 = 0;
  uVar3 = *(u16 *)(param_1 + 4) >> 6 & 7;
  if ((uVar3 != 1 && uVar3 != 2) || *(u8 *)(param_1 + 10) != 0) {
    iVar7 = -1;
    *(u32 *)(&lbl_80386BE0) = 0x28;
  }
  else {
    uVar2 = (*(u8 *)(param_1 + 8) >> 5) & 7;
    if (uVar2 == 0) {
      iVar7 = *(int *)(param_1 + 0x18);
    }
    else {
      pcVar6 = *(u8 **)(param_1 + 0x1c);
      iVar5 = *(int *)(param_1 + 0x24) - (int)pcVar6;
      iVar7 = *(int *)(param_1 + 0x34) + iVar5;
      if (uVar2 >= 3) {
        iVar4 = uVar2 - 2;
        iVar7 = iVar7 - iVar4;
      }
      if ((*(u8 *)(param_1 + 5) >> 3 & 1) == 0) {
        for (iVar5 = iVar5 - iVar4; iVar5 != 0; iVar5--) {
          if (*pcVar6++ == 0xA) {
            iVar7 = iVar7 + 1;
          }
        }
      }
    }
  }
  __end_critical_region(2);
  return iVar7;
}
