#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern M2C_UNK memcpy();      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA380;
__declspec(section ".data") extern M2C_UNK lbl_802FA3C0;
__declspec(section ".data") extern M2C_UNK lbl_802FA400;
extern u32 lbl_80385938;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern s32 lbl_8038594C;
extern f32 lbl_803868F0;
extern f32 lbl_803868F4;
extern u32 lbl_80386A6C;
extern const f32 lbl_8038AC80;
extern const f32 lbl_8038AC84;

void fn_801672D8(u32 arg0, u32 arg1, u32 arg2) {
    f32 sp5C;
    M2C_UNK sp30;
    s32 sp24;
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    s32 var_r0;
    s32 var_r26_2;
    u16 temp_r25;
    u32 temp_r0;
    u32 var_r0_2;
    u32 var_r26;
    void *temp_r8;
    u8 *var_r24;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0xC);
    *((s32 *) &var_r26) = arg0;
    if (temp_r0 != 0) {
        var_r26 = temp_r0;
    }
    if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC80) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC80)) {
        var_r0 = -1;
    } else {
        fn_8015CE60(lbl_8038AC80, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_8015CD34();
        fn_8015D214((s32) &lbl_802FA3C0);
        fn_8015DD34(((s32)0), ((s32)0), ((s32)0));
        fn_8015DCC8();
        fn_8015D25C(&lbl_802FA400);
        fn_8015CD98();
        fn_8015CE60(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        temp_r25 = M2C_FIELD(var_r26, u16 *, 0xA);
        var_r24 = (unsigned char *) (var_r26 + 0x20);
        var_r26_2 = 0;
loop_48:
        if (var_r26_2 < (s32) temp_r25) {
            temp_f1 = M2C_FIELD(var_r24, f32 *, 4);
            temp_f2 = M2C_FIELD(var_r24, f32 *, 0);
            temp_f3 = M2C_FIELD(var_r24, f32 *, 8);
            temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
            if ((u32) lbl_80385938 == 1U) {
                ((s32)0);
                if ((temp_f31 - M2C_FIELD(var_r24, f32 *, 0xC)) == lbl_8038AC80) {
                    var_r0_2 = 1U;
                } else {
                    goto block_34;
                }
            } else if ((u32) lbl_80385938 == 2U) {
                temp_f0 = M2C_FIELD(var_r24, f32 *, 0xC);
                ((s32)0);
                if ((temp_f31 - temp_f0) == lbl_803868F4) {
                    var_r0_2 = 1U;
                } else {
                    ((s32)0);
                    if ((temp_f31 + temp_f0) == lbl_803868F0) {
                        var_r0_2 = 1U;
                    } else {
                        ((s32)0);
                        if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) == temp_f0) {
                            var_r0_2 = 1U;
                        } else {
                            ((s32)0);
                            if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) == temp_f0) {
                                var_r0_2 = 1U;
                            } else {
                                ((s32)0);
                                if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) == temp_f0) {
                                    var_r0_2 = 1U;
                                } else {
                                    ((s32)0);
                                    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)))) == temp_f0) {
                                        var_r0_2 = 1U;
                                    } else {
                                        goto block_34;
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
block_34:
                var_r0_2 = 0U;
            }
            if (var_r0_2 == 0U) {
                if ((s8) M2C_FIELD(M2C_FIELD(var_r24, void **, 0x24), u8 *, 8) == 0) {
                    fn_8016779C((s32) arg1, var_r24);
                }
                sp18 = fn_8017528C();
                if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC80) {
                    fn_801884DC((u32) &lbl_802FA1F0, 1U);
                } else if (M2C_FIELD(var_r24, u32 *, 0x10) & 0xF0000000) {
                    memcpy(&sp30, &lbl_802FA1F0, 0x40);
                    sp5C = -((lbl_8038AC84 * -sp5C * (f32) ((u32) M2C_FIELD(var_r24, u32 *, 0x10) >> 0x1CU)) - sp5C);
                    fn_801884DC((u32) &sp30, 0U);
                } else {
                    fn_801884DC((u32) &lbl_802FA1F0, 0U);
                }
                fn_8018898C((s32) &lbl_802FA3C0, 0);
                fn_80188B60((s32) &lbl_802FA400, 0);
                if ((u32) lbl_80386A6C != 0U) {
                    fn_8018507C(0, 0, 0);
                } else {
                    fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                }
                fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                temp_r8 = M2C_FIELD(var_r24, void **, 0x24);
                fn_801651D0((u32) var_r24, 0U, -1U, 0U, M2C_FIELD(temp_r8, u32 *, 0x220), M2C_FIELD(temp_r8, u32 *, 0x228), ((s32)0));
                fn_80189934();
                sp8 = M2C_FIELD(arg2, s32 *, 0);
                spC = M2C_FIELD(arg2, s32 *, 4);
                sp10 = M2C_FIELD(arg2, s32 *, 8);
                sp14 = M2C_FIELD(arg2, s32 *, 0xC);
                fn_8016EBDC(&sp8);
                fn_801818A4();
                /* add `extern f32 fn_8017528C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                sp1C = fn_8017528C() - sp18;
                sp20 = M2C_FIELD(var_r24, s32 *, 0x58);
                sp24 = M2C_FIELD(var_r24, s32 *, 0x5C);
                fn_80176A14((u32) &sp18, 2U, 1U, -temp_f31);
            }
            var_r26_2 += 1;
            var_r24 += 0x80;
            goto loop_48;
        }
    }
}
