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

extern f32 lbl_8038AE28;
extern f32 lbl_8038AE2C;
extern f32 lbl_8038AE50;
extern u32 fn_8015CD34();
extern u32 fn_8015CD98();
extern u32 fn_8015D1C4();
extern u32 fn_8015D25C();
extern u32 fn_8015D2A4();
extern u32 fn_8015D484();
extern u32 fn_8015D660();
extern u32 fn_8015D840();
extern u32 fn_8015D8DC();
void fn_8017A36C(int param_1,int param_2,int param_3,int param_4)

{
    u16 s0;
  int unaff_r2;
  int iVar1;
  float *pfVar2;
  u8 *puVar3;
  u16 local_28;
  
  fn_8015CD34();
  fn_8015D1C4();
  if (param_4 == 1) {
    fn_8015D8DC((double)*(float *)(u8 *)&lbl_8038AE50,(double)*(float *)(u8 *)&lbl_8038AE28,
                (double)*(float *)(u8 *)&lbl_8038AE28);
  }
  puVar3 = *(u8 **)(param_3 + 0xc);
  while( true ) {
    local_28 = CONCAT11(puVar3[1],*puVar3);
    iVar1 = (int)local_28;
    if (iVar1 == -2) break;
    puVar3 = puVar3 + 2;
    if (iVar1 == -1) {
      fn_8015D1C4();
      if (param_4 == 1) {
        fn_8015D8DC((double)*(float *)(u8 *)&lbl_8038AE50,(double)*(float *)(u8 *)&lbl_8038AE28,
                    (double)*(float *)(u8 *)&lbl_8038AE28);
      }
    }
    else {
      pfVar2 = (float *)(param_2 + iVar1 * 0x20);
      switch(*(u8 *)(*(int *)(param_3 + 8) + iVar1 * 0x10 + 4)) {
      case 0:
        fn_8015D8DC((double)pfVar2[3],(double)*(float *)(u8 *)&lbl_8038AE28,
                    (double)*(float *)(u8 *)&lbl_8038AE28);
        break;
      case 1:
        fn_8015D8DC((double)*(float *)(u8 *)&lbl_8038AE28,(double)pfVar2[4],
                    (double)*(float *)(u8 *)&lbl_8038AE28);
        break;
      case 2:
        fn_8015D8DC((double)*(float *)(u8 *)&lbl_8038AE28,(double)*(float *)(u8 *)&lbl_8038AE28,
                    (double)pfVar2[5]);
        break;
      case 3:
        fn_8015D8DC((double)pfVar2[3],(double)pfVar2[4],(double)pfVar2[5]);
        break;
      case 4:
        fn_8015D2A4((int)*(short *)(pfVar2 + 6));
        break;
      case 5:
        fn_8015D484((int)*(short *)((int)pfVar2 + 0x1a));
        break;
      case 6:
        fn_8015D660((int)*(short *)(pfVar2 + 7));
        break;
      case 7:
        fn_8015D840((double)*pfVar2,(double)pfVar2[1],(double)pfVar2[2]);
        fn_8015D660((int)*(short *)(pfVar2 + 7));
        fn_8015D484((int)*(short *)((int)pfVar2 + 0x1a));
        fn_8015D2A4((int)*(short *)(pfVar2 + 6));
        break;
      case 8:
        fn_8015D840((double)*pfVar2,(double)*(float *)(u8 *)&lbl_8038AE2C,
                    (double)*(float *)(u8 *)&lbl_8038AE2C);
        break;
      case 9:
        fn_8015D840((double)*(float *)(u8 *)&lbl_8038AE2C,(double)pfVar2[1],
                    (double)*(float *)(u8 *)&lbl_8038AE2C);
        break;
      case 10:
        fn_8015D840((double)*(float *)(u8 *)&lbl_8038AE2C,(double)*(float *)(u8 *)&lbl_8038AE2C,
                    (double)pfVar2[2]);
        break;
      case 0xb:
        fn_8015D840((double)*pfVar2,(double)pfVar2[1],(double)pfVar2[2]);
      }
      fn_8015D25C(param_1 + iVar1 * 0x40);
    }
  }
  fn_8015CD98();
  return;
}
