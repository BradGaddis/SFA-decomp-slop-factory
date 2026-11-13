#include "types.h"

M2C_UNK fn_8010A594(s32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern void *__restrict lbl_80385FA8;
extern f32 lbl_803888B4;
extern f32 lbl_803888B8;
extern f32 lbl_803888BC;
extern f32 lbl_80388904;
extern f32 lbl_80388908;
extern f32 lbl_8038890C;
extern f32 lbl_80388910;
extern const f32 lbl_80388914;
extern f32 lbl_80388918;

u32 fn_8009B674(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    u16 s0;
    s32 var_r29;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_f6;
    s16 temp_r0;
    s16 temp_r3;
    s32 temp_r0_2;
    s32 temp_r27;
    f32 sp24;
    s32 var_r3;
    u32 temp_r28;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r30;
    u32 b0;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x11A);
    if (temp_r0 == 1) {
        goto block_11;
    }
    if (temp_r0 >= 1) {
        goto block_17;
    }
    if (temp_r0 >= 0) {
        goto block_17;
    }
    goto block_17;
block_4:
    *((s32 *) &var_r30) = arg0;
    var_r29 = 0;
    temp_f31 = lbl_803888B8;
    M2C_FIELD(arg0, s16 *, 0x10E) = (s16) ((lbl_80388904 * lbl_80385B00) + (f32) M2C_FIELD(arg0, s16 *, 0x10E));
    temp_r27 = (s32) (lbl_80388908 * (lbl_803888BC - (f32) ((s16) M2C_FIELD(arg0, s16 *, 0xDE) / (s16) M2C_FIELD(arg0, s16 *, 0x120))));
    goto loop_9;
block_5:
    temp_f1 = M2C_FIELD(var_r30, f32 *, 0x124);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f1 != temp_f31) {
        goto block_7;
    }
    temp_ret = fn_80015AFC(0U);
    temp_r28 = temp_ret << 8;
    temp_ret_2 = fn_8015F068(temp_r28, (u32) (u64) temp_ret, M2C_BITWISE(f32, temp_ret));
    sp1C = (lbl_8038890C * M2C_BITWISE(f32, temp_ret_2)) + M2C_FIELD(arg0, f32 *, 0x100);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x104);
    sp20 = temp_f1_2 - lbl_80388910;
    temp_f6 = (lbl_8038890C * M2C_BITWISE(f32, fn_8015EFD0(temp_r28, (u32) (u64) temp_ret_2, temp_f1_2))) + M2C_FIELD(arg0, f32 *, 0x108);
    sp24 = temp_f6;
    sp10 = sp1C;
    sp14 = lbl_80388914 + sp20;
    sp18 = temp_f6;
    fn_8009AA74(arg0, lbl_803888BC, lbl_803888B4 + (f32) var_r29, sp20, lbl_80388914, sp1C, temp_f6, M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    M2C_FIELD(var_r30, f32 *, 0x124) = (f32) ((lbl_803888B4 * (f32) fn_80015AFC(0U)) + lbl_80388918);
    goto block_8;
block_7:
    M2C_FIELD(var_r30, f32 *, 0x124) = (f32) (temp_f1 - lbl_80385B00);
block_8:
    var_r30 += 4;
    var_r29 += 1;
loop_9:
    if (var_r29 < temp_r27) {
        goto block_5;
    }
    goto block_17;
block_11:
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x114);
    if (temp_r0_2 <= 0) {
        goto block_16;
    }
    if (temp_r0_2 != 0x3C00) {
        goto block_4;
    }
    fn_800969D0(0x1FU, arg0 + 0x100, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_BITWISE(f32, fn_800D335C((u32) &sp8, 0U, 0U, 0x165U, arg0 + 0x100, 0U, 0U, 1U, lbl_8038890C)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8009145C(0x39U, arg0 + 0x100, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803888BC, lbl_803888B8);
    fn_8010A594(arg0 + 0x100);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x122) != 0) {
        goto block_17;
    }
    if ((void *) lbl_80385FA8 == NULL) {
        goto block_17;
    }
    M2C_FIELD(lbl_80385FA8, s16 *, 0x14C) = (s16) (M2C_FIELD(lbl_80385FA8, s16 *, 0x14C) - 1);
    M2C_FIELD(arg0, u8 *, 0x122) = 1U;
    goto block_17;
block_16:
    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
block_17:
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x104);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x108);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x10C);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x10E);
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x110);
    fn_80014E84(arg0 + 0x40, arg0 + 0x10C, 4U, arg0 + 0x100);
    temp_r3 = M2C_FIELD(arg0, s16 *, 0x11C);
    if (temp_r3 <= 0) {
        goto block_20;
    }
    M2C_FIELD(arg0, s16 *, 0x11C) = (s16) (temp_r3 - ((s32) lbl_80385AFC >> 8));
    if ((s16) M2C_FIELD(arg0, s16 *, 0x11C) > 0) {
        goto block_20;
    }
    M2C_FIELD(arg0, s16 *, 0x11C) = 0;
block_20:
    var_r3 = M2C_FIELD(arg0, s32 *, 0x114);
    if (var_r3 <= 0) {
        goto block_23;
    }
    M2C_FIELD(arg0, s32 *, 0x114) = (s32) (var_r3 - lbl_80385AFC);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x114) > 0) {
        goto block_23;
    }
    M2C_FIELD(arg0, s32 *, 0x114) = 0;
block_23:
    if ((s16) M2C_FIELD(arg0, s16 *, 0x11A) != 0) {
        goto block_25;
    }
    /* add `extern f32 fn_8010A61C(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_8010A61C(0U, arg0, M2C_BITWISE(f32, fn_800FE83C((u32) M2C_FIELD(arg0, s16 *, 0x10E), 1U, M2C_FIELD(arg0, f32 *, 0x100), M2C_FIELD(arg0, f32 *, 0x104), M2C_FIELD(arg0, f32 *, 0x108))));
block_25:
    return (u32) var_r3;
}
