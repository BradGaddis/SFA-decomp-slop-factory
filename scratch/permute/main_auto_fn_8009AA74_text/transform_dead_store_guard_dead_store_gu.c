#include "types.h"

M2C_UNK fn_800D1834(u32 **, s32 *, M2C_UNK, u32 *, s32); /* extern */
extern M2C_UNK lbl_80385490;
extern s32 lbl_80385494;
extern const f32 lbl_803888B8;
extern f32 lbl_803888BC;
extern const f32 lbl_803888C0;
extern f64 lbl_803888D8;
extern const f32 lbl_803888E0;
extern f32 lbl_803888E4;
extern const f32 lbl_803888E8;
extern const f32 lbl_803888EC;
extern const f32 lbl_803888F0;
extern f32 lbl_803888F4;

u32 fn_8009AA74(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;
    u32 *sp14;
    u32 sp30;
    u32 *sp2C;
    M2C_UNK sp24;
    s32 var_r28;
    u32 *sp1C;
    u32 sp18;
    f32 sp34;
    u32 sp10;
    u32 *spC;
    s32 sp8;
    f32 *var_r29;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f8;
    f64 var_f0;
    u32 sp20;
    u32 *var_r3;
    u32 *var_r5;
    u32 temp_r29;
    u8 var_r4;
    u8 var_r4_2;

    sp2C = NULL;
    sp30 = -1U;
    temp_f7 = M2C_FIELD(((u8 *)0), f32 *, 4) - M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f5 = *((u8 *)0) - *((u8 *)0);
    temp_f8 = M2C_FIELD(((u8 *)0), f32 *, 8) - M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f3 = (temp_f8 * temp_f8) + ((temp_f5 * temp_f5) + (temp_f7 * temp_f7));
    if (lbl_803888B8 == temp_f3) {
        var_f0 = lbl_803888D8;
    } else {
        var_f0 = (f64) temp_f3 * __frsqrte(temp_f3);
    }
    temp_f31 = (f32) var_f0;
    if ((s32) (temp_f31 / farg0) < 4) {

    }
    var_r29 = &sp40;
    var_r28 = 1;
    sp34 = *((u8 *)0);
    sp38 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f30 = lbl_803888E4 * temp_f31 * lbl_803888E8;
    sp3C = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f0 = *((u8 *)0);
    sp58 = temp_f0;
    temp_f0_2 = M2C_FIELD(((u8 *)0), f32 *, 4);
    sp5C = temp_f0_2;
    temp_f0_3 = M2C_FIELD(((u8 *)0), f32 *, 8);
    sp60 = temp_f0_3;
    sp40 = (temp_f5 * lbl_803888E0) + temp_f0;
    sp44 = (temp_f7 * lbl_803888E0) + temp_f0_2;
    sp48 = (temp_f8 * lbl_803888E0) + temp_f0_3;
    sp4C = (temp_f5 * lbl_803888C0) + temp_f0;
    sp50 = (temp_f7 * lbl_803888C0) + temp_f0_2;
    sp54 = (temp_f8 * lbl_803888C0) + temp_f0_3;
    do {
        M2C_FIELD(var_r29, f32 *, 0) += temp_f30 * (f32) (fn_80015AFC(2U) - 0x80);
        if (M2C_FIELD(var_r29, f32 *, 0) +) M2C_FIELD(var_r29, f32 *, 4) = (f32) ((temp_f30 * (f32) (fn_80015AFC(2U) - 0x80)) + M2C_FIELD(var_r29, f32 *, 4));
        var_r28 += 1;
        M2C_FIELD(var_r29, f32 *, 8) = (f32) ((temp_f30 * (f32) (fn_80015AFC(2U) - 0x80)) + M2C_FIELD(var_r29, f32 *, 8));
        var_r29 += 0xC;
    } while (var_r28 < 3);
    fn_800D335C((u32) &sp24, (u32) &sp2C, arg0, 0x2A0U, 0U, 0U, 0U, 1U, lbl_803888BC);
    var_r3 = sp2C;
    var_r4 = 0;
    if (var_r3 != NULL) {
        var_r3 = (u32 *) *var_r3;
        if ((u32) var_r3 == sp30) {
            var_r4 = 1;
        }
    }
    if (var_r4 != 0) {
        sp1C = sp2C;
        sp20 = sp30;
        fn_800D32DC(&sp1C, 0, (s32) sp2C, ((s32)0));
        sp8 = lbl_80385494;
        sp14 = sp2C;
        sp18 = sp30;
        fn_800D1834(&sp14, &sp8, -1, sp2C, lbl_80385494);
        spC = sp2C;
        sp10 = sp30;
        fn_800D1680(&spC, -1, (s32) sp2C);
        var_r5 = sp2C;
        var_r4_2 = 0;
        if ((var_r5 != NULL) && ((u32) *var_r5 == sp30)) {
            var_r4_2 = 1;
        }
        if (var_r4_2 != 0) {

        } else {
            var_r5 = NULL;
        }
        temp_r29 = M2C_FIELD(var_r5, u32 *, 0x1D8);
        fn_800EFAA0(temp_r29, 1U, (u32) &lbl_80385490, (u32) &sp34, ((s32)0));
        fn_800EFBD0(lbl_803888EC, farg1);
        var_r3 = (unsigned int *) (fn_800EF830(temp_r29, lbl_803888F0 * temp_f31, lbl_803888F4));
    }
    return (u32) var_r3;
}
