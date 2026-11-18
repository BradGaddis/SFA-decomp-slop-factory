#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_8038AB58;
extern f32 lbl_8038AB5C;

void fn_8015DE64(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 sp_frame[144] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))

    f32 temp_f0;
    f32 __attribute__((aligned(16))) temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;

    fn_8015D25C(&arg_sp50);
  temp_f2 = arg_sp50 * arg_sp68;
     temp_f1 = arg_sp54 * arg_sp68;
  temp_f5 = arg_sp50 * arg_sp64;
   temp_f3 = arg_sp58 * arg_sp60;
    temp_f0 = arg_sp58 * arg_sp64;
    temp_f4 = arg_sp54 * arg_sp60;
    if (lbl_8038AB5C == -((arg_sp74 * temp_f2) - -((temp_f4 * arg_sp78) - -((arg_sp70 * temp_f0) - ((arg_sp74 * temp_f3) + ((arg_sp78 * temp_f5) + (arg_sp70 * temp_f1))))))) {
        goto block_2;
    }
    *((s32 *) &arg_sp1C) = lbl_8038AB5C;
    arg_sp2C = lbl_8038AB5C;
    arg_sp3C = lbl_8038AB5C;
    arg_sp40 = lbl_8038AB5C;
    arg_sp10 = (arg_sp64 * arg_sp78) - (arg_sp68 * arg_sp74);
  arg_sp30 = (arg_sp60 * arg_sp74) - (arg_sp64 * arg_sp70);
     arg_sp20 = (arg_sp68 * arg_sp70) - (arg_sp60 * arg_sp78);
    arg_sp14 = (arg_sp74 * arg_sp58) - (arg_sp78 * arg_sp54);
    arg_sp24 = (arg_sp78 * arg_sp50) - (arg_sp70 * arg_sp58);
    arg_sp34 = (arg_sp70 * arg_sp54) - (arg_sp74 * arg_sp50);
    arg_sp18 = temp_f1 - temp_f0;
    arg_sp28 = temp_f3 - temp_f2;
    arg_sp38 = temp_f5 - temp_f4;
  arg_sp48 = lbl_8038AB5C;
     arg_sp44 = lbl_8038AB5C;
    *((s32 *) &arg_sp4C) = lbl_8038AB58;
    fn_8015D214((s32) &arg_sp10);
    fn_8015D8DC(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
block_2:
    return;
}
