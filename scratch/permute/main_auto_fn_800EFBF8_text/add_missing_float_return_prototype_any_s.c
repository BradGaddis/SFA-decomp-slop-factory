#include "types.h"

M2C_UNK fn_800D6DF4();                              /* extern */
M2C_UNK fn_801819CC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802155B0;
__declspec(section ".data") extern M2C_UNK lbl_802155E0;
__declspec(section ".data") extern M2C_UNK lbl_8025B218;
__declspec(section ".data") extern M2C_UNK lbl_802D3AE0;
extern u32 lbl_80385618;
extern f32 lbl_8038561C;
extern f32 lbl_80385620;
extern f32 lbl_80385624;
extern s32 lbl_80385628;
extern f32 lbl_8038562C;
extern f32 lbl_80386258;
extern M2C_UNK *lbl_8038625C;
extern s32 lbl_80386260;
extern u32 lbl_80386264;
extern u8 lbl_80386268;
extern const f32 lbl_803898F0;
extern const f32 lbl_80389910;
extern const f32 lbl_80389914;
extern const f32 lbl_80389920;
extern const f32 lbl_80389924;
extern f32 lbl_80389928;
extern const f32 lbl_8038992C;

u32 fn_800EFBF8(u32 arg0) {
    s32 sp2C;
    f32 sp28;
    s32 sp24;
    s32 sp20;
    f32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f28;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r29;
    u32 var_r31;

    var_r31 = arg0;
    fn_800D6DF4();
    if ((s8) lbl_80386268 == 0) {
        lbl_80386264 = 1U;
        lbl_80386268 = 1;
    }
    if ((u32) lbl_80386264 != 0U) {
        lbl_8038625C = &lbl_802D3AE0;
        fn_80181810((s32) &lbl_802D3AE0, 0xE0);
        fn_80181D70(0U);
        fn_801819CC(&lbl_8025B218);
        sp8 = 0x3C;
        fn_80188110(0U, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU, 0x3CU);
        fn_80182604(1U, 1U, 1U, 0U, 0U, M2C_ERROR(/* Read from unset register $r8 */));
        fn_80182218(0U, 1U, 4U, 0U, 0x7DU);
        fn_801862C0(0U, 0U, 0U, 4U, 0U, 0U, 5U);
        fn_801849A4(4U, 0U, 0U, 1U, 0U, 0U, 2U, M2C_ERROR(/* Read from unset register $r10 */));
        sp8 = 1;
        spC = 0;
        fn_80185370(0U, 0xFU, 9U, 0xDU, 0xAU, 0U, 2U, 1U);
        sp8 = 1;
        spC = 0;
        sp10 = 0;
        sp14 = 0;
        fn_801855BC(0U, 7U, 5U, 4U, 7U, 0U, 0U, 0U);
        fn_801861BC(7U, 0U, 0U, 7U, 0U);
        fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
        fn_8018507C(1U, 3U, 0U);
        temp_r3_2 = fn_80181854();
        lbl_80386260 = temp_r3_2;
        DCFlushRange((u32) &lbl_802D3AE0, (u32) temp_r3_2, M2C_ERROR(/* Read from unset register $r5 */));
        lbl_80386264 = 0U;
    }
    sp1C = M2C_FIELD(&lbl_802155B0, f32 *, 4);
    sp28 = M2C_FIELD(&lbl_802155B0, f32 *, 0x10);
    sp18 = M2C_FIELD(&lbl_802155B0, s32 *, 0);
    sp20 = M2C_FIELD(&lbl_802155B0, s32 *, 8);
    sp24 = M2C_FIELD(&lbl_802155B0, s32 *, 0xC);
    sp2C = M2C_FIELD(&lbl_802155B0, s32 *, 0x14);
    sp1C = lbl_8038561C;
    sp28 = lbl_80385620;
    M2C_FIELD(var_r31, f32 *, 0x14) = (f32) lbl_8038992C;
    M2C_FIELD(var_r31, s8 *, 0x21) = 3;
    M2C_FIELD(var_r31, f32 *, 0x18) = (f32) lbl_80389914;
    M2C_FIELD(var_r31, f32 *, 0x10) = (f32) lbl_803898F0;
    if (M2C_FIELD(var_r31, f32 *, 0x10)) M2C_FIELD(var_r31, s8 *, 0x20) = 0xFF;
    M2C_FIELD(var_r31, f32 *, 0x24) = (f32) lbl_80389910;
    M2C_FIELD(var_r31, f32 *, 0x2C) = (f32) lbl_803898F0;
    if (&lbl_802155E0 != NULL) {
        M2C_FIELD(var_r31, u32 *, 0x30) = fn_800F5414((u32) &lbl_802155E0);
    }
    fn_800EF1A0(var_r31, 2U, (u32) &sp18, lbl_80385618, 0U, lbl_80385624, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r29 = 0;
    temp_f28 = lbl_80389924 * lbl_80386258;
    M2C_FIELD(var_r31, s32 *, 0x1DC) = (s32) lbl_80385628;
    temp_f30 = lbl_80389920;
    M2C_FIELD(var_r31, f32 *, 0x1E0) = (f32) lbl_8038562C;
    temp_f31 = lbl_80389928;
    do {
        M2C_FIELD(var_r31, f32 *, 0x180) = (f32) ((f32) fn_801F9500() / temp_f30);
        /* add `extern f32 fn_801F9500(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3 = fn_801F9500();
        var_r29 += 1;
        M2C_FIELD(var_r31, f32 *, 0x184) = (f32) (temp_f28 + ((temp_f31 * (f32) temp_r3) / temp_f30));
        var_r31 += 0xC;
    } while (var_r29 < 8);
    return (u32) temp_r3;
}
