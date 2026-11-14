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
typedef unsigned char bool;
typedef void (*code_t)();
#define true 1
#define false 0

extern u32 lbl_8021BA60;
extern u32 lbl_8021BB08;
extern u32 fn_801A834C();
extern u32 fn_801A94D4();
extern int fn_801D6684();
extern int fn_801D6858();
extern int fn_801D7034();
extern int fn_801D947C();
extern u32 fn_801DFB98();
extern u32 fn_801E0538();
extern u32 fn_801E07D8();
extern u32 fn_801E0C4C();
extern u32 fn_801E0C84();
extern int fn_801E0CA0();
extern int fn_801E26F4();
extern u32 fn_801E3908();
extern u32 fn_801E3E14();
extern int fn_801E3ED8();
extern u32 fn_801E420C();
extern int fn_801E5250();
extern u32 fn_801E5338();
extern u32 fn_801E5D98();
extern u32 fn_801E5FEC();
extern u32 fn_801E6118();
extern u32 fn_801E61A4();
void fn_801E48B4(int param_1,u32 param_2,u32 param_3)

{
  char cVar1;
  u32 uVar3;
  int iVar2;
  u8 *puVar4;
  int iVar5;
  int local_28 [5];
  
  iVar2 = fn_801E5250();
  if (!iVar2) {
    fn_801E0538(((u8 *)&lbl_8021BB08 + 0xc4));
    return;
  }
  iVar2 = *(int *)(param_1 + 0x40);
  if (iVar2 != 0) {
    fn_801E5338(param_1);
    *(u32 *)(param_1 + 8) = 0;
    /* add `extern f32 fn_801D7034(s32);` at file scope if retail shows a bare `bl` with no conversion */
    iVar2 = fn_801D7034(iVar2);
    if (iVar2 != 0) {
      fn_801E3E14(0xfffffecc);
      fn_801E0538(lbl_8021BB08);
    }
    fn_801E6118(param_1 + 0x294);
    *(u32 *)(param_1 + 0x2b4) = 0;
    if (*(int *)(param_1 + 0x44) != 0) {
      fn_801E07D8();
    }
    fn_801A834C(*(u32 *)(param_1 + 0x4c));
  }
  (**(code_t **)(**(int **)(param_1 + 500) + 0xc))();
  uVar3 = fn_801A94D4(param_2,param_3);
  *(u32 *)(param_1 + 500) = uVar3;
  *(u32 *)(param_1 + 0x1d0) = *(u32 *)(param_1 + 500);
  *(u32 *)(param_1 + 0x1f8) = param_2;
  *(u32 *)(param_1 + 0x1fc) = param_3;
  fn_801E420C();
  if (*(int *)(param_1 + 0x40) != 0) {
    iVar2 = fn_801E26F4(param_1);
    if (iVar2 != 0) {
      fn_801E0538(((u8 *)&lbl_8021BB08 + 0x4c));
      goto LAB_801e4b30;
    }
    fn_801E5D98(param_1);
    fn_801E0C4C(param_1);
    iVar2 = fn_801E0CA0(param_1);
    if (iVar2 != 0) {
      fn_801E0538(((u8 *)&lbl_8021BB08 + 0x78));
      goto LAB_801e4b30;
    }
    fn_801E0C84(param_1);
    fn_801DFB98(param_1);
  }
  *(u32 *)(param_1 + 0x80) = 0;
  *(u32 *)(param_1 + 0x84) = 0;
  iVar2 = fn_801D6684(*(u32 *)(param_1 + 0x40));
  if (iVar2 != 0) {
    fn_801E3E14(0xfffffec9);
    fn_801E0538(((u8 *)&lbl_8021BB08 + 0xa4));
  }
  cVar1 = *(char *)(param_1 + 0x76);
  iVar5 = (int)cVar1;
  iVar2 = fn_801E5250(param_1);
  if (iVar2 == 0) {
    fn_801E0538(((u8 *)&lbl_8021BA60 + 0x2c));
  }
  else {
    uVar3 = *(u32 *)(param_1 + 0x40);
    if ((*(char *)(param_1 + 0x76) != '\0') || (iVar5 != 0)) {
      iVar2 = fn_801E3ED8();
      if ((iVar2 == 1) && (*(int *)(param_1 + 0xc) == 1)) {
        iVar2 = fn_801D947C(uVar3,6,local_28);
        if ((iVar2 == 0)) {
          if (local_28[0] == 1) {
            fn_801E5338(param_1);
          }
        }
        else {
          fn_801E5338(param_1);
        }
      }
      iVar2 = fn_801D6858(uVar3,iVar5);
      if (iVar2 != 0) {
        fn_801E3E14(0xfffffeca);
        puVar4 = (unsigned char *) ((u32 *)((u8 *)&lbl_8021BA60 + 0x7c));
        if (iVar5 == 1) {
          puVar4 = (unsigned char *) ((u32 *)((u8 *)&lbl_8021BA60 + 0x78));
        }
        fn_801E0538(((u8 *)&lbl_8021BA60 + 0x54),puVar4);
      }
      fn_801E5FEC(param_1 + 0x294,iVar5);
      *(char *)(param_1 + 0x76) = cVar1;
    }
  }
  fn_801E5FEC(param_1 + 0x294,1);
  fn_801E61A4(param_1 + 0x294);
  *(u32 *)(param_1 + 0x88) = 0;
  *(u8 *)(param_1 + 0x75) = 0;
  *(u32 *)(param_1 + 8) = 1;
LAB_801e4b30:
  fn_801E3908(param_1);
  return;
}
