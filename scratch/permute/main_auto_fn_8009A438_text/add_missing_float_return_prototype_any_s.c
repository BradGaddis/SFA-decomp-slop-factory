#include "types.h"

__declspec(section ".data") extern f32 lbl_802BD060;
__declspec(section ".data") extern f32 lbl_802BD0B0;
__declspec(section ".data") extern s16 lbl_802BD0D8;
extern s16 lbl_80385468;
extern s16 lbl_8038546C;
extern s16 lbl_80385470;
extern f32 lbl_80385B00;
extern const f32 lbl_80388888;
extern const f32 lbl_8038888C;
extern const f32 lbl_80388890;
extern const f32 lbl_803888A0;
extern f32 lbl_803888A4;
extern const f32 lbl_803888A8;

u32 fn_8009A438(u32 arg0) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp8 (*(s32 *)(sp_frame - 0x18))
#define arg_spC (*(s32 *)(sp_frame - 0x14))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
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
#define arg_sp48 (*(M2C_UNK *)(sp_frame + 0x28))
#define arg_sp78 (*(M2C_UNK *)(sp_frame + 0x58))

    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f28;
    f32 temp_f27;
    f32 temp_f31_2;
    f32 temp_ret;
    s16 *var_r24;
    s16 *var_r25;
    s16 *var_r26;
    s32 temp_r30;
    s32 var_r21;
    s32 var_r22;
    s32 var_r23;
    s32 var_r3;

    temp_f31 = lbl_803888A0 * lbl_802BD060;
    arg_sp20 = lbl_80388888;
    arg_sp24 = lbl_80388888;
    arg_sp28 = lbl_80388888;
    arg_sp2C = lbl_803888A4;
    fn_80160E14((u32) lbl_80385470, -1U, (u32) &arg_sp20);
    temp_f27 = lbl_80388888;
    temp_f31_2 = temp_f31 + arg_sp2C;
    temp_f28 = lbl_80388890;
    temp_f30 = lbl_8038888C;
    var_r23 = 0;
    var_r26 = &lbl_8038546C;
    var_r25 = &lbl_80385470;
    var_r24 = &lbl_80385468;
loop_1:
    var_r22 = 0;
loop_2:
    arg_sp1C = 0;
    arg_sp44 = temp_f27;
    arg_sp3C = temp_f27;
    arg_sp40 = temp_f27;
    arg_sp18 = 0;
    arg_sp18 = 0;
    arg_sp44 = (temp_f28 * (f32) var_r22) + (temp_f30 + lbl_802BD0B0);
    arg_sp1C = lbl_802BD0D8;
    fn_800139B8((s32) &arg_sp78, (s32) &arg_sp18, 0, (s32) &arg_sp3C);
    var_r3 = fn_8006F160((s32) *var_r26);
    temp_r30 = var_r3;
    var_r21 = 0;
    goto loop_8;
block_3:
    /* add `extern f32 fn_80015AFC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_80015AFC(2);
    if (var_r3 >= 0x6C) {
        goto block_7;
    }
    arg_sp30 = lbl_80388888;
    arg_sp34 = lbl_80388888;
    arg_sp38 = lbl_80388888;
    fn_8006F028((u32) *var_r26, (u32) var_r21, (u32) &arg_sp3C, (u32) &arg_sp18);
    fn_800139B8((s32) &arg_sp48, (s32) &arg_sp18, 2, (s32) &arg_sp3C);
    fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r3 = fn_800135E8((s32) &arg_sp48, (s32) &arg_sp10, 2, (s32) &arg_sp30);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (arg_sp38 != temp_f31_2) {
        goto block_7;
    }
    temp_ret = fn_80089F7C();
    var_r3 = (*( s32 *)(void *)&(temp_ret));
    if (!(((lbl_80385B00 * (lbl_803888A0 * temp_ret)) + arg_sp38) > temp_f31_2)) {
        goto block_7;
    }
    arg_sp8 = 0;
    arg_spC = -1;
    var_r3 = fn_8008A798(arg0, (u32) *var_r24, (u32) &arg_sp30, (u32) &arg_sp10, 2U, (u32) *var_r25, 0x26U, lbl_803888A8);
block_7:
    var_r21 += 1;
loop_8:
    if (var_r21 <= temp_r30) {
        goto block_3;
    }
    var_r22 += 1;
    if (var_r22 < 2) {
        goto loop_2;
    }
    var_r23 += 1;
    var_r25 += 2;
    var_r24 += 2;
    var_r26 += 2;
    if (var_r23 < 2) {
        goto loop_1;
    }
    return (u32) var_r3;
}
