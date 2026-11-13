#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern u32 lbl_80385D5C;
extern const f32 lbl_80387674;
extern const f32 lbl_8038767C;
extern const f32 lbl_80387688;
extern f32 lbl_8038768C;
extern f32 lbl_80387690;

u32 fn_80043D24(u32 arg0, f32 farg0, f32 farg1) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_ret;
    u32 temp_r4;
    u32 temp_ret_2;

    temp_ret = fn_80040EE0((void *) arg0);
    temp_r4 = (u32) (u64) temp_ret;
    if (temp_ret == 0U) {
        goto block_20;
    }
    if ((u32) lbl_80385D5C == 0U) {
        goto block_20;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0 == 2) {
        goto block_12;
    }
    if (temp_r0 >= 2) {
        goto block_7;
    }
    if (temp_r0 == 0) {
        goto block_10;
    }
    if (temp_r0 >= 0) {
        goto block_11;
    }
    goto block_20;
block_7:
    if (temp_r0 == 4) {
        goto block_18;
    }
    if (temp_r0 >= 4) {
        goto block_20;
    }
    goto block_14;
block_10:
    fn_8003E054(0xFFU, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), lbl_80387674, lbl_80387674, lbl_80387688, lbl_8038768C, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_20;
block_11:
    temp_ret_2 = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0xFFU, 0U, 1U, lbl_80387690, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    M2C_FIELD(arg0, u32 *, 0x18C) = temp_ret_2;
    fn_80043F24(arg0, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_20;
block_12:
    fn_80043F24(arg0, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    if (fn_8003DBDC((void *) M2C_FIELD(arg0, u32 *, 0x18C)) == 0U) {
        goto block_20;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_20;
block_14:
    fn_80043F24(arg0, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x188) == (M2C_FIELD(arg0, f32 *, 0x184) - lbl_80385AF8)) {
        goto block_17;
    }
    if (fn_80059138(0x1000U) != 0) {
        goto block_17;
    }
    if (fn_80059138(0x100U) == 0) {
        goto block_20;
    }
block_17:
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x18C));
    M2C_FIELD(arg0, u32 *, 0x18C) = fn_8003DBF4(M2C_FIELD(&lbl_802A2B60, u32 *, 0x178), 0U, -1U, 1U, lbl_8038767C, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_8008FD50(1, 1);
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    goto block_20;
block_18:
    fn_80043F24(arg0, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */));
    if (fn_8003DBDC((void *) M2C_FIELD(arg0, u32 *, 0x18C)) == 0U) {
        goto block_20;
    }
    lbl_80385D5C = 0U;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_20:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r3 == 6) {
        goto block_25;
    }
    if (temp_r3 >= 6) {
        goto block_26;
    }
    if (temp_r3 >= 5) {
        goto block_24;
    }
    return (u32) temp_r3;
block_24:
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (temp_r3 + 1);
    return (u32) temp_r3;
block_25:
    fn_8003CFD0((u32) &lbl_802B2900, M2C_FIELD(arg0, u32 *, 0x18C));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
block_26:
    return (u32) M2C_FIELD(arg0, s32 *, 0x34);
}
