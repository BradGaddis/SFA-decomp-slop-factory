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

extern u32 fn_801A4100();
extern u32 fn_801A4614();
extern u32 fn_801A482C();
extern u8 lbl_80217A74[];
extern u32 lbl_80350B70;
extern u32 fn_80197F54();
extern short fn_80197FCC();
extern int fn_8019802C();
extern u32 fn_80198050();
extern u32 fn_801980A8();
extern int fn_801980CC();
extern u32 fn_801980F0();
extern int fn_80198114();
extern u32 fn_80198138();
extern u32 fn_8019815C();
extern u32 fn_80198180();
extern int fn_801981A4();
extern u32 fn_801981C8();
extern u32 fn_801981D0();
extern u32 fn_801981D8();
extern u32 fn_801981E0();
extern u32 fn_80198E64();
extern int fn_80198EB4();
extern u32 fn_8019D9A0();
extern u32 fn_8019E4AC();
extern u32 fn_8019E988();
extern u32 fn_801A1654();
extern u32 fn_801A1670();
extern int fn_801A18F8();
extern u32 fn_801A2400();
extern u32 fn_801A2404();
extern u32 fn_801A2E68();
extern u32 fn_801A3164();
extern u32 fn_801A4100();
extern u32 fn_801A43EC();
extern u32 fn_801A4614();
extern u32 fn_801A482C();
extern u32 fn_801A54A4();
extern u32 fn_801A54C8();
extern u32 fn_801A54EC();
extern u32 fn_801A552C();
extern u32 fn_801A554C();
extern u32 fn_801A556C();
extern u32 fn_801A560C();
void fn_801A3D24(int param_1)

{
  u32 uVar1;
  int iVar2;
  int iVar3;
  u32 uVar4;
  u32 uVar5;
  u32 uVar6;
  u32 uVar7;
  short sVar8;
  u32 uVar9;
  int local_48;
  int local_44;
  u8 auStack_40 [44];
  
  uVar9 = *(u32 *)(param_1 + 4);
  local_44 = 0;
  local_48 = 0;
  if (((*(char *)(param_1 + 2) == '\0') || (*(char *)(param_1 + 2) == '\x01')) &&
     (*(char *)(param_1 + 0xa8) == '\x01')) {
    iVar2 = fn_801A18F8(*(u32 *)(param_1 + 8));
    if (iVar2 == 2) {
      return;
    }
    if (*(int **)(param_1 + 0x10) != (int *)0x0) {
      (**(code_t **)(**(int **)(param_1 + 0x10) + 0x14))();
    }
    fn_801A3164(param_1,*(u32 *)(param_1 + 0xb0),*(u32 *)(param_1 + 0xb4),
                *(u32 *)(param_1 + 0xb8),*(u32 *)(param_1 + 0xbc));
    *(u8 *)(param_1 + 0xa8) = 0;
  }
  iVar2 = fn_80198EB4(uVar9);
  if (iVar2 == 2) {
    iVar2 = fn_8019815C(uVar9);
    if (*(char *)(param_1 + 3) < iVar2) {
      fn_8019E4AC(iVar2,(int)*(char *)(3 + param_1),auStack_40,0x10);
      fn_8019E988(lbl_80217A74,auStack_40);
      fn_801A2E68(param_1);
    }
    else {
      iVar2 = fn_80198180(uVar9);
      iVar3 = fn_801980CC(uVar9);
      if (iVar3 < 1) {
        *(int *)(param_1 + 0x48) = ((iVar2 / *(int *)(param_1 + 0x38)) * 3) / 2;
      }
      else {
        *(int *)(param_1 + 0x48) = (iVar2 / *(int *)(param_1 + 0x38)) * 3;
      }
      iVar2 = fn_80198114(uVar9);
      iVar2 = iVar2 * 2;
      *(int *)(param_1 + 0x48) = iVar2 * ((*(int *)(param_1 + 0x48) + iVar2) / iVar2);
      fn_80198E64(uVar9,*(u32 *)(param_1 + 0x48));
      if (iVar3 < 1) {
        if (*(int *)(param_1 + 8) != 0) {
          fn_801A1654(*(int *)(param_1 + 8),0x7fffffff);
        }
        uVar4 = fn_801980F0(uVar9);
        fn_801981D8(uVar9,uVar4);
        fn_801981C8(uVar9,0);
        fn_801981D0(uVar9,0);
        fn_801981E0(uVar9,fn_801A4100,param_1);
      }
      else {
        if (*(char *)(param_1 + 2) == '\x02') {
          *(u32 *)(param_1 + 0x50) = 0;
        }
        else {
          iVar3 = fn_8019802C(uVar9);
          iVar2 = iVar3 >> 0x1f;
          uVar1 = iVar3 + 0x7ff;
          *(u32 *)(param_1 + 0x50) =
               0x800 - ((iVar2 * 0x800 | (u32)(iVar3 * 0x200000 + iVar2) >> 0x15) - iVar2);
          iVar2 = *(int *)(param_1 + 0x50) >> 0x1f;
          *(u32 *)(param_1 + 0x50) =
               (iVar2 * 0x800 | (u32)(*(int *)(param_1 + 0x50) * 0x200000 + iVar2) >> 0x15) - iVar2
          ;
          *(u32 *)(param_1 + 0x8c) =
               ((int)uVar1 >> 0xb) + (u32)((int)uVar1 < 0 && (uVar1 & 0x7ff) != 0);
          fn_801A1654(*(u32 *)(param_1 + 8));
          fn_801A1670(*(u32 *)(param_1 + 8),fn_801A4614,param_1);
        }
        fn_80198050(uVar9);
        uVar4 = fn_801980A8(uVar9);
        *(u32 *)(param_1 + 0x90) = uVar4;
        fn_801981D8(uVar9,*(u32 *)(param_1 + 0x90));
        fn_801981C8(uVar9,0);
        fn_801981D0(uVar9,0);
        fn_801981E0(uVar9,fn_801A482C,param_1);
      }
      uVar4 = fn_80198180(uVar9);
      uVar5 = fn_8019815C(uVar9);
      uVar6 = fn_801980F0(uVar9);
      uVar7 = fn_80198138(uVar9);
      fn_801A54EC(*(u32 *)(param_1 + 0xc),uVar7);
      fn_801A554C(*(u32 *)(param_1 + 0xc),uVar4);
      fn_801A556C(*(u32 *)(param_1 + 0xc),uVar5);
      fn_801A54C8(*(u32 *)(param_1 + 0xc),uVar6);
      sVar8 = fn_80197FCC(*(u32 *)(param_1 + 4));
      fn_801A552C(*(u32 *)(param_1 + 0xc),(int)*(short *)(param_1 + 0x40) + (int)sVar8);
      fn_801A2400(param_1,&local_44,&local_48);
      if ((local_44 != 0) || (local_48 != 0)) {
        fn_801A2404(param_1,local_44,local_48);
      }
      fn_801A43EC(param_1);
      if (*(int *)(param_1 + 0x74) != 0) {
        fn_8019D9A0(*(int *)(param_1 + 0x74),uVar4);
      }
      iVar2 = fn_801981A4(uVar9);
      if (iVar2 == 2) {
        uVar9 = fn_80197F54(uVar9);
        fn_801A54A4(*(u32 *)(param_1 + 0xc),uVar9);
      }
      fn_801A560C(*(u32 *)(param_1 + 0xc),1);
      if (lbl_80350B70 != (code_t *)0x0) {
        (M2C_FIELD(lbl_80350B70, M2C_UNK *, 0))(param_1,uVar4,uVar5,uVar6);
      }
      *(u8 *)(param_1 + 1) = 2;
    }
  }
  return;
}
