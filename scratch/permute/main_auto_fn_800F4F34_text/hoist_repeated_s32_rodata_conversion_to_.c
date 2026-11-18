#include "types.h"

extern s32 fn_80181854();
extern void DCFlushRange();
extern void fn_800F587C();
extern void fn_8016F2BC();
extern void fn_8017B684();
extern void fn_8017F550();
extern void fn_80181810();
extern const f64 lbl_80389B40;
extern s32 lbl_803862BC;
extern s32 lbl_803862C0;
extern s32 lbl_803862C4;
extern s32 lbl_803862CC;
extern u8 lbl_802157A8[];
extern u8 lbl_802157B4[];
extern u8 lbl_802D4820[];

void fn_800F4F34(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    s32 sp8;
    s32 temp_r5;
    s32 temp_r7;
    s32 var_r24;
    s32 var_r25;
    s32 var_r26;
    s8 var_r10;
    u8 *var_r27;

    var_r27 = lbl_802D4820 + 0xA0;
    var_r26 = 1;
loop_4:
    if (var_r26 < (s32) lbl_803862C4) {
        fn_8017B684(M2C_FIELD(var_r27, u32 *, 0x2C), &sp14, &sp10, &spC);
        var_r10 = 8;
        M2C_FIELD(var_r27, f32 *, 0x28) = (f32) (((f32) M2C_FIELD(var_r27, u8 *, 0x33) * ((f32) sp10 * M2C_FIELD(var_r27, f32 *, 0x24))) / ((f32) M2C_FIELD(var_r27, u8 *, 0x31) * ((f32) sp14 * M2C_FIELD(var_r27, f32 *, 0x20))));
        if (spC == 1) {
            var_r10 = 0xC;
        }
        M2C_FIELD(var_r27, s8 *, 0x36) = var_r10;
        sp24 = M2C_FIELD(lbl_802157A8, s32 *, 0);
        sp28 = M2C_FIELD(lbl_802157A8, s32 *, 4);
        sp2C = M2C_FIELD(lbl_802157A8, s32 *, 8);
        sp18 = M2C_FIELD(lbl_802157B4, s32 *, 0);
        sp1C = M2C_FIELD(lbl_802157B4, s32 *, 4);
        sp20 = M2C_FIELD(lbl_802157B4, s32 *, 8);
        fn_80181810((s32) (var_r27 + 0x40), 0x60, M2C_FIELD(lbl_802157B4, s32 *, 4), M2C_FIELD(lbl_802157B4, s32 *, 0), M2C_FIELD(lbl_802157A8, s32 *, 8), M2C_FIELD(lbl_802157A8, s32 *, 4));
        sp8 = 0;
        fn_8016F2BC(0x01000014U, &sp8);
        temp_r7 = sp8;
        temp_r5 = temp_r7 | ((&sp24)[M2C_FIELD(var_r27, u8 *, 0x30)] | (&sp18)[M2C_FIELD(var_r27, u8 *, 0x32)]);
        sp8 = temp_r5;
        fn_8017F550(0, (s32) M2C_FIELD(var_r27, u32 *, 0x2C), temp_r5, 0, temp_r7);
        M2C_FIELD(var_r27, s32 *, 0x38) = fn_80181854();
        DCFlushRange(var_r27 + 0x40, (u32) M2C_FIELD(var_r27, s32 *, 0x38));
        var_r27 += 0xA0;
        var_r26 += 1;
        goto loop_4;
    }
    var_r24 = 0;
    var_r25 = 0;
    lbl_803862CC = 0;
loop_7:
    if (var_r25 < a = (s32) lbl_803862BC;   /* once, before the first call that uses it */) {
        fn_800F587C(lbl_803862C0 + var_r24);
        var_r24 += 0xF0;
        var_r25 += 1;
        goto loop_7;
    }
}
