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

extern u32 lbl_80386920;
extern u32 lbl_803869A0;
extern u16 lbl_803869A8;
extern u32 lbl_803869B4;
extern u32 lbl_803869C4;
extern volatile u32 lbl_803869C8;
extern u32 lbl_803869E0;
extern u32 lbl_80386A28;
extern void (*lbl_80386A2C)(void);
extern u32 GXSetScissor();
extern u32 fn_80140570();
extern u32 fn_801415D4();
extern u32 fn_80141704();
extern u32 fn_801417EC();
extern u32 fn_80141898();
extern u32 fn_80157F44();
extern u32 fn_8015902C();
extern u32 fn_8015B944();
extern u32 fn_8015B970();
extern u32 fn_8015B99C();
extern u32 fn_8015C0C0();
extern u32 fn_8015FEC0();
extern u32 fn_80169B54();
extern u32 fn_801751BC();
extern u32 fn_801752CC();
extern u32 fn_8017530C();
extern u32 fn_8017597C();
extern u32 fn_80175F90();
extern u32 fn_80176690();
extern u32 fn_801772FC();
extern u32 fn_801775E4();
extern u32 fn_80177604();
extern u32 fn_8017AB90();
extern u32 fn_801811D0();
extern u32 fn_801954A4();
void fn_801759C0(void)

{
  int iVar1;
  u32 uVar2;
  int unaff_r13;
  
  fn_80177604();
  fn_8015B99C(1,3,1);
  fn_8015B944(1);
  fn_8015B970(1);
  if (lbl_80386A2C != (void (*)(void))0) {
    lbl_80386A2C();
  }
  fn_801954A4();
  if ((*(int *)(lbl_803869E0 + 0x14) == 0) ||
     (*(u8 *)(lbl_803869E0 + 0x19) == '\0')) {
    if (lbl_803869A8 != 0) {
      *(u16 *)(u8 *)&lbl_803869A8 = 0;
      fn_8015902C(*(u32 *)(u8 *)&lbl_803869C4,1);
      fn_80157F44();
      fn_801751BC();
    }
    fn_8017AB90();
    fn_8015902C(*(u32 *)(u8 *)&lbl_803869C4,1);
    fn_80157F44();
    fn_80141704(*(u32 *)(u8 *)&lbl_803869C4);
    fn_801415D4();
    fn_80140570();
    iVar1 = lbl_803869A0 - (fn_801417EC() - lbl_80386A28);
    for (; iVar1 > 0; iVar1 = iVar1 + -1) {
      fn_80140570();
    }
    uVar2 = fn_801417EC();
    *(u32 *)(u8 *)&lbl_80386A28 = uVar2;
    fn_8017597C();
    iVar1 = lbl_803869C8;
    if (lbl_803869C4 == iVar1) {
      iVar1 = *(u32 *)((u8 *)&lbl_803869C8 + 0x4);
    }
    lbl_803869C4 = iVar1;
    if (*(u8 *)(lbl_803869E0 + 0x18) != '\0') {
      fn_80141898();
      fn_801772FC();
    }
    else {
      fn_801772FC(1);
    }
    fn_801751BC();
    lbl_80386920 = (u32)(lbl_80386920 == 0);
    fn_801752CC();
    fn_8017530C();
  }
  else {
    if (lbl_803869A8 != 0) {
      *(u16 *)(u8 *)&lbl_803869A8 = 0;
      fn_80175F90(1);
      fn_80157F44();
      GXSetScissor(0,0,*(u16 *)(lbl_803869E0 + 4),
                   lbl_803869B4 + 2);
      fn_8015C0C0(0,0);
      fn_801751BC();
      fn_80157F44();
      fn_8015902C(*(u32 *)(u8 *)&lbl_803869C4,1);
      GXSetScissor(0,lbl_803869B4 + -2,
                   *(u16 *)(lbl_803869E0 + 4),
                   lbl_803869B4 + 2);
      fn_8015C0C0(0,lbl_803869B4 + -2);
      fn_801751BC();
    }
    fn_80175F90(0);
    fn_80141704(*(u32 *)(u8 *)&lbl_803869C4);
    fn_801415D4();
    fn_80140570();
    iVar1 = lbl_803869A0 - (fn_801417EC() - lbl_80386A28);
    for (; iVar1 > 0; iVar1 = iVar1 + -1) {
      fn_80140570();
    }
    uVar2 = fn_801417EC();
    *(u32 *)(u8 *)&lbl_80386A28 = uVar2;
    fn_8017597C();
    iVar1 = lbl_803869C8;
    if (lbl_803869C4 == iVar1) {
      iVar1 = *(u32 *)((u8 *)&lbl_803869C8 + 0x4);
    }
    lbl_803869C4 = iVar1;
    if (*(u8 *)(lbl_803869E0 + 0x18) != '\0') {
      fn_80141898();
      fn_801772FC();
    }
    else {
      fn_801772FC(1);
    }
    GXSetScissor(0,0,*(u16 *)(lbl_803869E0 + 4),
                 lbl_803869B4 + 2);
    fn_8015C0C0(0,0);
    fn_801751BC();
    fn_80157F44();
    fn_8015902C(*(u32 *)(u8 *)&lbl_803869C4,1);
    GXSetScissor(0,lbl_803869B4 + -2,
                 *(u16 *)(lbl_803869E0 + 4),
                 lbl_803869B4 + 2);
    fn_8015C0C0(0,lbl_803869B4 + -2);
    fn_801751BC();
    lbl_80386920 = (u32)(lbl_80386920 == 0);
    fn_801752CC();
    fn_8017530C();
  }
  fn_80176690();
  fn_801811D0();
  fn_80169B54();
  fn_801775E4();
  fn_8015FEC0();
  return;
}
