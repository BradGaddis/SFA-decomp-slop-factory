#include "types.h"

M2C_UNK fn_800D6DF4();                              /* extern */
M2C_UNK fn_801819CC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80215610;
__declspec(section ".data") extern M2C_UNK lbl_80215624;
__declspec(section ".data") extern M2C_UNK lbl_8025B360;
__declspec(section ".data") extern M2C_UNK lbl_802D3BC0;
extern s32 lbl_80385640;
extern M2C_UNK *lbl_80386274;
extern s32 lbl_80386278;
extern u32 lbl_8038627C;
extern u8 lbl_80386280;
extern const f32 lbl_80389940;
extern const f32 lbl_80389948;
extern const f32 lbl_8038994C;
extern const f32 lbl_80389954;
extern const f32 lbl_80389978;
extern f32 lbl_80389988;
extern const f32 lbl_8038998C;
extern const f32 lbl_80389990;

u32 fn_800F0708(u32 arg0, u32 arg1) {
    M2C_UNK sp48;
    M2C_UNK sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f27;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 var_f1;
    s32 temp_r28;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_ret;
    s32 temp_ret_3;
    s32 var_r26;
    s32 var_r27;
    u32 temp_ret_2;
    u32 var_r25;
    u32 var_r4;

    fn_800D6DF4();
    if ((s8) lbl_80386280 == 0) {
        lbl_8038627C = 1U;
        lbl_80386280 = 1;
    }
    if ((u32) lbl_8038627C != 0U) {
        lbl_80386274 = &lbl_802D3BC0;
        fn_80181810((s32) &lbl_802D3BC0, 0x180);
        fn_80181D70(0U);
        fn_801819CC(&lbl_8025B360);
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
        fn_801855BC(0U, 7U, 4U, 5U, 7U, 0U, 0U, 0U);
        fn_801861BC(7U, 0U, 0U, 7U, 0U);
        fn_80184F1C(1U, 4U, 1U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
        fn_8018507C(1U, 3U, 0U);
        temp_r3 = fn_80181854();
        *((s32 *) &lbl_80386278) = temp_r3;
        DCFlushRange((u32) &lbl_802D3BC0, (u32) temp_r3, M2C_ERROR(/* Read from unset register $r5 */));
        lbl_8038627C = 0U;
    }
    M2C_FIELD(arg0, u32 *, 0x20) = fn_800F5414((u32) &lbl_80215610);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_80389940;
    /* add `extern f32 fn_801F9500(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_801F9500();
    var_r4 = (u32) (u64) temp_ret;
    var_r27 = 0;
    var_r26 = 0;
    var_r25 = arg0;
    temp_f27 = lbl_8038994C;
    temp_f28 = lbl_80389990;
    temp_f29 = lbl_80389948;
    var_f1 = (f32) temp_ret / lbl_80389988;
    temp_f30 = lbl_80389954;
    M2C_FIELD(arg0, f32 *, 0x18) = var_f1;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) lbl_8038998C;
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) lbl_80385640;
loop_6:
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_r3_2 > var_r27) {
  temp_ret_2 = fn_8015F068((u32) temp_r28, var_r4, var_f1);
         temp_r28 = var_r26 / (s32) (temp_r3_2 - 1);
        temp_f1 = M2C_BITWISE(f32, temp_ret_2);
        M2C_FIELD(var_r25, f32 *, 0x24) = temp_f1;
        M2C_FIELD(var_r25, f32 *, 0x28) = M2C_BITWISE(f32, fn_8015EFD0((u32) temp_r28, (u32) (u64) temp_ret_2, temp_f1));
        M2C_FIELD(var_r25, f32 *, 0x2C) = temp_f27;
        M2C_FIELD(var_r25, f32 *, 0x30) = (f32) ((f32) fn_801F9500() / temp_f28);
        temp_ret_3 = fn_801F9500();
        var_f1 = M2C_BITWISE(f32, temp_ret_3);
        var_r4 = (u32) (u64) temp_ret_3;
        var_r26 += 0x8000;
        var_r27 += 1;
        M2C_FIELD(var_r25, f32 *, 0x34) = (f32) (temp_f27 / (temp_f30 + ((temp_f29 * (f32) temp_ret_3) / temp_f28)));
        var_r25 += 0x14;
        goto loop_6;
    }
    M2C_FIELD(arg0, u32 *, 0x20) = fn_800F5414((u32) &lbl_80215624);
    fn_800D335C((u32) &sp48, arg0 + 0x1B4, arg1, 0x191U, 0U, 0U, 0U, 1U, lbl_80389978);
    fn_800D335C((u32) &sp40, arg0 + 0x1BC, arg1, 0x192U, 0U, 0U, 0U, 1U, lbl_80389978);
    sp38 = M2C_FIELD(arg0, s32 *, 0x1B4);
    sp3C = M2C_FIELD(arg0, s32 *, 0x1B8);
    fn_800D2E78(&sp38, arg0 + 0x1C4);
    sp30 = M2C_FIELD(arg0, s32 *, 0x1BC);
    sp34 = M2C_FIELD(arg0, s32 *, 0x1C0);
    fn_800D2E78(&sp30, arg0 + 0x1C4);
    sp28 = M2C_FIELD(arg0, s32 *, 0x1BC);
    sp2C = M2C_FIELD(arg0, s32 *, 0x1C0);
    fn_800D245C(&sp28);
    sp20 = M2C_FIELD(arg0, s32 *, 0x1B4);
    sp24 = M2C_FIELD(arg0, s32 *, 0x1B8);
    fn_800D2044((u32) &sp20, 1U);
    sp18 = M2C_FIELD(arg0, s32 *, 0x1BC);
    sp1C = M2C_FIELD(arg0, s32 *, 0x1C0);
    return fn_800D2044((u32) &sp18, 1U);
}
