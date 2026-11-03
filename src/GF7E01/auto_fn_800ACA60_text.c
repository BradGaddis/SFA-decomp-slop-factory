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

extern u32 lbl_80386070;
extern f32 lbl_80388F80;
extern int fn_800ACF04();
extern u32 fn_8015D25C();
extern u32 fn_80160D0C();
extern u32 fn_80177900();
u32 fn_800ACA60(void)

{
  int unaff_r2;
  u32 uVar1;
  int iVar2;
  int unaff_r13;
  
  if (lbl_80386070 == 0) {
    uVar1 = 0;
  }
  else {
    *(u8 *)(lbl_80386070 + 0xe6) = 8;
    *(u32 *)(lbl_80386070 + 0x1b8) = 0;
    fn_80177900(1,*(u32 *)(lbl_80386070 + 0x160));
    fn_8015D25C(lbl_80386070 + 0x110);
    iVar2 = 0;
    do {
      iVar2 = fn_800ACF04(iVar2,0xffffffff);
    } while (0 <= iVar2);
    fn_80177900(1,2);
    *(u8 *)(lbl_80386070 + 0xe6) = 8;
    *(u32 *)(lbl_80386070 + 0x1a4) = 0;
    *(u32 *)(lbl_80386070 + 0x1a8) = 0;
    *(u32 *)(lbl_80386070 + 0x1ac) = 0;
    *(u8 *)(lbl_80386070 + 0xe8) = 1;
    fn_80177900(2,1);
    fn_80160D0C((double)lbl_80388F80);
    fn_80177900(1,*(u32 *)(lbl_80386070 + 0x160));
    fn_8015D25C(lbl_80386070 + 0x110);
    iVar2 = 0;
    do {
      iVar2 = fn_800ACF04(iVar2,0xffffffff);
    } while (0 <= iVar2);
    fn_80177900(1,2);
    fn_80177900(2,0);
    *(u8 *)(lbl_80386070 + 0xe8) = 0;
    fn_80177900(1,*(u32 *)(lbl_80386070 + 0x160));
    fn_8015D25C(lbl_80386070 + 0x110);
    iVar2 = 0;
    do {
      iVar2 = fn_800ACF04(iVar2,0xffffffff);
    } while (0 <= iVar2);
    fn_80177900(1,2);
    uVar1 = *(u32 *)(lbl_80386070 + 0x218);
  }
  return uVar1;
}
