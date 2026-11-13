#include "types.h"

M2C_UNK fn_801415D4();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802DD5B8;
extern const f32 lbl_8038A930;
extern const f32 lbl_8038A934;
extern f32 lbl_8038A938;
extern f32 lbl_8038A93C;
extern const f32 lbl_8038A940;
extern const f32 lbl_8038A944;
extern const f32 lbl_8038A948;
extern const f32 lbl_8038A94C;
extern f32 lbl_8038A950;
extern f32 lbl_8038A954;
extern f32 lbl_8038A958;
extern const f32 lbl_8038A95C;
extern const f32 lbl_8038A960;

u32 fn_80131484(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s8 sp1F;
    s8 sp1E;
    s8 sp1D;
    s8 sp1C;
    s8 sp1B;
    s8 sp1A;
    s8 sp19;
    s8 sp18;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f9;
    f32 temp_f9_2;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f8;
    f32 var_f8_2;
    s32 temp_r28_2;
    s32 temp_r29_2;
    s32 var_ctr;
    s32 var_r4;
    u32 temp_r28;
    u32 temp_r29;
    u32 temp_r30;
    u32 var_r3;
    u32 b0;

    u8 *unksp2E;
    u8 *unksp2D;
    u8 *unksp29;
    u8 *unksp2A;
    u8 *unksp21;
    u8 *unksp22;
    temp_r28 = strlen(M2C_FIELD(&lbl_802DD5B8, s32 *, 8), (s32) (u32) (u64) OSEnableInterrupts()) + 1;
    M2C_FIELD(&lbl_802DD5B8, s32 *, 8) = memmove(fn_8012EE04(temp_r28, 0x20U, ((s32)0)), (u32) M2C_FIELD(&lbl_802DD5B8, s32 *, 8), temp_r28);
    temp_r30 = fn_8012EE04(0xA1004U, 0x20U, ((s32)0));
    fn_801320D4(temp_r30, OSGetArenaLo());
    /* add `extern f32 fn_8012EE04(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r29 = fn_8012EE04(0x96000U, 0x20U, ((s32)0));
    sp28 = M2C_FIELD(&lbl_802DD5B8, s32 *, 4);
    *((s32 *) &var_f1) = lbl_8038A934;
    temp_f9 = lbl_8038A930 + (var_f1 + ((lbl_8038A938 * (f32)(u32) unksp2A) + ((lbl_8038A93C * (f32) (u8) sp28) + (lbl_8038A940 * (f32)(u32) unksp29))));
    *((s32 *) &var_f8) = lbl_8038A95C;
    temp_f3 = lbl_8038A930 + (lbl_8038A944 + ((lbl_8038A948 * (f32)(u32) unksp2A) + ((lbl_8038A94C * (f32) (sp28 & 0xFF)) - (lbl_8038A950 * (f32)(u32) unksp29))));
    temp_f2 = lbl_8038A930 + (lbl_8038A944 + (((lbl_8038A948 * (f32) (u8) sp28) - (lbl_8038A954 * (f32)(u32) unksp29)) - (lbl_8038A958 * (f32)(u32) unksp2A)));
    if (temp_f9 > var_f8) {

    } else {
        if ((temp_f9 < var_f1) != 0) {

        } else {
            *((s32 *) &var_f1) = temp_f9;
        }
        *((s32 *) &var_f8) = var_f1;
    }
    var_f1_2 = lbl_8038A960;
    sp18 = (s8) var_f8;
    if (var_f1_2 < temp_f3) {

    } else {
        var_f1_2 = lbl_8038A934;
        if (temp_f3 < var_f1_2) {

        } else {
            var_f1_2 = temp_f3;
        }
    }
    var_f1_3 = lbl_8038A960;
    sp19 = (s8) var_f1_2;
    if (temp_f2 > var_f1_3) {

    } else {
        var_f1_3 = lbl_8038A934;
        if (temp_f2 < var_f1_3) {

        } else {
            var_f1_3 = temp_f2;
        }
    }
    var_r4 = 0;
    var_r3 = temp_r29;
    sp1A = (s8) var_f1_3;
    sp1B = 0;
    sp2C = (s32) sp18;
    do {
        var_ctr = 0x28;
loop_18:
        M2C_FIELD(var_r3, u8 *, 0) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 1) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 2) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 3) = (unsigned char) (unksp2E);
        M2C_FIELD(var_r3, u8 *, 4) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 5) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 6) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 7) = (unsigned char) (unksp2E);
        M2C_FIELD(var_r3, u8 *, 8) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 9) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 0xA) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0xB) = (unsigned char) (unksp2E);
        M2C_FIELD(var_r3, u8 *, 0xC) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0xD) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 0xE) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0xF) = (unsigned char) (unksp2E);
        M2C_FIELD(var_r3, u8 *, 0x10) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0x11) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 0x12) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0x13) = (unsigned char) (unksp2E);
        M2C_FIELD(var_r3, u8 *, 0x14) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0x15) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 0x16) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0x17) = (unsigned char) (unksp2E);
        M2C_FIELD(var_r3, u8 *, 0x18) = (sp2C & 0xFF);
        M2C_FIELD(var_r3, u8 *, 0x19) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 0x1A) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0x1B) = (unsigned char) (unksp2E);
        M2C_FIELD(var_r3, u8 *, 0x1C) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0x1D) = (unsigned char) (unksp2D);
        M2C_FIELD(var_r3, u8 *, 0x1E) = (u8) sp2C;
        M2C_FIELD(var_r3, u8 *, 0x1F) = (unsigned char) (unksp2E);
        var_r3 += 0x20;
        var_ctr -= 1;
        if (var_ctr != 0) {
            goto loop_18;
        }
        var_r4 += 1;
    } while (var_r4 < 0x1E0);
    fn_80141704((void *) temp_r29);
    fn_801311B0(0x280U, 0x1E0U);
    fn_801415D4();
    temp_r28_2 = fn_801417EC();
    do {

    } while ((s32) (fn_801417EC() - temp_r28_2) < 2);
    sp20 = M2C_FIELD(&lbl_802DD5B8, s32 *, 0);
    var_f1_4 = lbl_8038A934;
    temp_f9_2 = lbl_8038A930 + (var_f1_4 + ((lbl_8038A938 * (f32)(u32) unksp22) + ((lbl_8038A93C * (f32) (u8) sp20) + (lbl_8038A940 * (f32)(u32) unksp21))));
    var_f8_2 = lbl_8038A95C;
    temp_f3_2 = lbl_8038A930 + (lbl_8038A944 + ((lbl_8038A948 * (f32)(u32) unksp22) + ((lbl_8038A94C * (f32) (sp20 & 0xFF)) - (lbl_8038A950 * (f32)(u32) unksp21))));
    temp_f2_2 = lbl_8038A930 + (lbl_8038A944 + (((lbl_8038A948 * (f32) (u8) sp20) - (lbl_8038A954 * (f32)(u32) unksp21)) - (lbl_8038A958 * (f32)(u32) unksp22)));
    if (temp_f9_2 > var_f8_2) {

    } else {
        if (temp_f9_2 < var_f1_4) {

        } else {
            var_f1_4 = temp_f9_2;
        }
        var_f8_2 = var_f1_4;
    }
    var_f1_5 = lbl_8038A960;
    sp1C = (s8) var_f8_2;
    if (temp_f3_2 > var_f1_5) {

    } else {
        var_f1_5 = lbl_8038A934;
        if (temp_f3_2 < var_f1_5) {

        } else {
            var_f1_5 = temp_f3_2;
        }
    }
    var_f1_6 = lbl_8038A960;
    sp1D = (s8) var_f1_5;
    if (temp_f2_2 > var_f1_6) {

    } else {
        var_f1_6 = lbl_8038A934;
        if (temp_f2_2 < var_f1_6) {

        } else {
            var_f1_6 = temp_f2_2;
        }
    }
    sp1E = (s8) var_f1_6;
    sp1F = 0;
    sp24 = (s32) sp1C;
    fn_80130DD4(temp_r29, 0x280U, 0x1E0U, (u32) &sp24, 0x30U, 0x64U, (u32) M2C_FIELD(temp_r30, u16 *, 0xE));
    DCFlushRange((void *) temp_r29, 0x96000);
    fn_80141770(0);
    fn_801415D4();
    temp_r29_2 = fn_801417EC();
    do {

    } while ((s32) (fn_801417EC() - temp_r29_2) < 1);
    OSReport(M2C_BITWISE(f32, OSDisableInterrupts()), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return PPCHalt();
}
