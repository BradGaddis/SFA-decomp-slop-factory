#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80385AFC;
extern f32 lbl_80385B08;
extern const f32 lbl_80389F28;
extern const f32 lbl_80389F34;
extern const f32 lbl_80389F38;
extern const f32 lbl_80389F3C;
extern const f32 lbl_80389F40;
extern const f32 lbl_80389F44;
extern const f32 lbl_80389F48;

void fn_801049A8(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s32 *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(s32 *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(s32 *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))

    f32 __attribute__((aligned(16))) temp_f1;
    f32 __attribute__((aligned(16))) temp_f1_2;
    f32 __attribute__((aligned(16))) temp_f2;
    f32 __attribute__((aligned(16))) temp_f3;
    f32 var_f3;
    s32 __attribute__((aligned(16))) temp_r0;
    s32 __attribute__((aligned(16))) temp_r0_2;
    u32 temp_r30;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 1) {
        goto block_8;
    }
    if (temp_r0 >= 1) {
        goto block_4;
    }
    if (temp_r0 >= 0) {
        goto block_6;
    }
    return;
block_4:
    if (temp_r0 >= 3) {
        goto block_29;
    }
    goto block_28;
block_6:
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B4) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x1B4) > M2C_FIELD(arg0, f32 *, 0x1BC))) {
        goto block_29;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    return;
block_8:
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x130);
    if (temp_r0_2 == 3) {
        goto block_21;
    }
    if (temp_r0_2 >= 3) {
        goto block_13;
    }
    if (temp_r0_2 == 1) {
        goto block_17;
    }
    if (temp_r0_2 >= 1) {
        goto block_19;
    }
    goto block_16;
block_13:
    if (temp_r0_2 == 5) {
        goto block_24;
    }
    if (temp_r0_2 >= 5) {
        goto block_16;
    }
    goto block_22;
block_16:
    M2C_FIELD(arg0, s32 *, 0x1B8) = 0x4000;
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) lbl_80389F28;
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
block_17:
    temp_f1 = fn_8015F068(M2C_FIELD(arg0, s32 *, 0x1B8));
    M2C_FIELD(arg0, s32 *, 0x1B8) = (s32) (M2C_FIELD(arg0, s32 *, 0x1B8) + (lbl_80385AFC * 2));
    var_f3 = (lbl_80389F34 + temp_f1) * lbl_80389F38;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1B8) < 0xC000) {
        goto block_26;
    }
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
    goto block_26;
block_19:
    var_f3 = lbl_80389F28;
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B4) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x1B4) > lbl_80389F34)) {
        goto block_26;
    }
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
    goto block_26;
block_21:
    M2C_FIELD(arg0, s32 *, 0x1B8) = -0x4000;
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) lbl_80389F28;
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
block_22:
    temp_f3 = lbl_80389F34 + fn_8015F068(M2C_FIELD(arg0, s32 *, 0x1B8));
    M2C_FIELD(arg0, s32 *, 0x1B8) = (s32) (M2C_FIELD(arg0, s32 *, 0x1B8) + ((s32) (((u32) lbl_80385AFC >> 0x1FU) + lbl_80385AFC) >> 1));
    var_f3 = temp_f3 * lbl_80389F38;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1B8) < 0x4000) {
        goto block_26;
    }
    M2C_FIELD(arg0, s32 *, 0x130) = (s32) (M2C_FIELD(arg0, s32 *, 0x130) + 1);
    goto block_26;
block_24:
    var_f3 = lbl_80389F34;
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) (M2C_FIELD(arg0, f32 *, 0x1B4) + lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x1B4) > lbl_80389F38)) {
        goto block_26;
    }
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
block_26:
  arg_sp44 = (M2C_FIELD(arg0, f32 *, 0x15C) * var_f3) + lbl_80389F3C;
     arg_sp40 = lbl_80389F28;
    arg_sp48 = lbl_80389F28;
    fn_8015D1C4();
    arg_sp30 = M2C_FIELD(arg0, s32 *, 0x150);
    arg_sp34 = M2C_FIELD(arg0, s32 *, 0x154);
    arg_sp38 = M2C_FIELD(arg0, s32 *, 0x158);
    fn_800FB800(&arg_sp30);
    fn_8015EAE8(&arg_sp40, &arg_sp40);
    arg_sp40 += M2C_FIELD(arg0, f32 *, 0x140);
    arg_sp44 += M2C_FIELD(arg0, f32 *, 0x144);
    arg_sp48 += M2C_FIELD(arg0, f32 *, 0x148);
    fn_8015D1C4();
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp24 = M2C_FIELD(arg0, s32 *, 0x150);
    arg_sp28 = M2C_FIELD(arg0, s32 *, 0x154);
    arg_sp2C = M2C_FIELD(arg0, s32 *, 0x158);
    fn_800FB800(&arg_sp24);
    fn_8015D25C(arg0 + 0x40);
    fn_800159AC(arg0 + 0xF0, arg0 + 0x40);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1C0) <= 5) {
        goto block_29;
    }
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, arg0 + 0x80, 0U, 0U, 1U, lbl_80389F40);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    return;
block_28:
    /* add `extern f32 fn_8015F430(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r30 = fn_8015F430() * 2;
    fn_8015D1C4();
    fn_8015D484(temp_r30, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D25C(arg0 + 0x170);
    arg_sp40 = lbl_80389F28;
    arg_sp44 = lbl_80389F44;
    arg_sp48 = lbl_80389F28;
    fn_8015D1C4();
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0x150);
    arg_sp1C = M2C_FIELD(arg0, s32 *, 0x154);
    arg_sp20 = M2C_FIELD(arg0, s32 *, 0x158);
    fn_800FB800(&arg_sp18);
    fn_8015EAE8(&arg_sp40, &arg_sp40);
    temp_f2 = arg_sp44;
    temp_f1_2 = arg_sp48;
    arg_sp40 += M2C_FIELD(arg0, f32 *, 0x140);
    arg_sp44 = temp_f2 + M2C_FIELD(arg0, f32 *, 0x144);
    arg_sp48 = temp_f1_2 + M2C_FIELD(arg0, f32 *, 0x148);
    fn_800969D0(7U, (u32) &arg_sp40, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), temp_f1_2, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_800CA340(0U, 0U, 0x1AU, (u32) &arg_sp40, 0U, 0U, 1U, lbl_80389F48);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) lbl_80389F28;
    fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_29:
    return;
}
