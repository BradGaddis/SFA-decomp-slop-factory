#include "types.h"

f32 fn_8015D214(M2C_UNK *, s32, s32, M2C_UNK *, f32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80212980;
__declspec(section ".data") extern M2C_UNK lbl_80215638;
__declspec(section ".data") extern M2C_UNK lbl_802FA270;
__declspec(section ".data") extern M2C_UNK lbl_802FA2B0;
extern s32 lbl_80385668;
extern f32 lbl_80385670;
extern f32 lbl_80385674;
extern f32 lbl_80385B08;
extern f32 lbl_803861C0;
extern void *lbl_80386AF0;
extern const f32 lbl_803899B0;
extern const f32 lbl_803899B8;
extern const f32 lbl_803899BC;
extern const f64 lbl_803899C0;
extern const f32 lbl_803899C8;
extern f32 lbl_803899CC;
extern const f32 lbl_803899D0;
extern const f32 lbl_803899D4;
extern f32 lbl_803899D8;
extern f32 lbl_803899DC;
extern f32 lbl_803899E0;

extern M2C_UNK fn_8015DE64(...);
extern M2C_UNK fn_8018898C(...);
    extern M2C_UNK fn_801F9500();
extern M2C_UNK fn_800139B8(...);
extern M2C_UNK fn_8015F1BC(...);
extern M2C_UNK fn_8015E974(...);
extern M2C_UNK fn_80175064(...);
extern M2C_UNK fn_800134B4(...);
u32 fn_800F194C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    M2C_UNK spC0;
    M2C_UNK sp90;
    f32 sp88;
    s32 sp84;
    s32 sp80;
    f32 sp70;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    s16 sp44;
    s16 sp42;
    s16 sp40;
    s16 sp3C;
    u32 saved_reg_f26;
    s16 sp38;
    s32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f25;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f0_2;
    f64 var_f0;
    s16 temp_r30;
    s16 temp_r30_2;
    s32 temp_r27;
    s32 var_r25;
    s8 *temp_r3_10;
    s8 *temp_r3_11;
    s8 *temp_r3_12;
    s8 *temp_r3_13;
    s8 *temp_r3_14;
    s8 *temp_r3_15;
    s8 *temp_r3_2;
    s8 *temp_r3_3;
    s8 *temp_r3_4;
    s8 *temp_r3_5;
    s8 *temp_r3_6;
    s8 *temp_r3_7;
    s8 *temp_r3_8;
    s8 *temp_r3_9;
    s8 temp_r3;
    u32 var_r24;
    u8 var_r0;
    u8 *var_r26;

    u32 saved_reg_f23;
    u32 saved_reg_f24;
    u32 saved_reg_f25;
    s16 sp3A;
    u32 saved_reg_f27;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 sp74;
    u32 sp78;
    u32 saved_reg_f20;
    u32 saved_reg_f21;
    u32 saved_reg_f22;
    u32 spA8;
    u32 unksp37;
    u32 spB0;
    u32 spAC;
    u32 saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(((u8 *)0), f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(((u8 *)0), f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(((u8 *)0), f64 *, -0x40) = (f64) saved_reg_f28;
    M2C_FIELD(((u8 *)0), f64 *, -0x50) = (f64) saved_reg_f27;
    M2C_FIELD(((u8 *)0), f64 *, -0x60) = (f64) saved_reg_f26;
    M2C_FIELD(((u8 *)0), f64 *, -0x70) = (f64) saved_reg_f25;
    M2C_FIELD(((u8 *)0), f64 *, -0x80) = (f64) saved_reg_f24;
    M2C_FIELD(((u8 *)0), f64 *, -0x90) = (f64) saved_reg_f23;
    M2C_FIELD(((u8 *)0), f64 *, -0xA0) = (f64) saved_reg_f22;
    M2C_FIELD(((u8 *)0), f64 *, -0xB0) = (f64) saved_reg_f21;
    M2C_FIELD(((u8 *)0), f64 *, -0xC0) = (f64) saved_reg_f20;
    fn_8018898C((u32) &lbl_80212980, 0U, ((s32)0), ((s32)0));
    sp80 = M2C_FIELD(&lbl_80215638, s32 *, 0);
    sp84 = M2C_FIELD(&lbl_80215638, s32 *, 4);
    sp88 = M2C_FIELD(&lbl_80215638, f32 *, 8);
    sp88 = lbl_803899B8 * -M2C_FIELD(arg0, f32 *, 0x18);
    fn_8015E974(M2C_BITWISE(f32, fn_8015DE64(fn_8015D214(&lbl_802FA2B0, M2C_FIELD(&lbl_80215638, s32 *, 4), M2C_FIELD(&lbl_80215638, s32 *, 0), &lbl_80215638, lbl_803899B8), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    var_r26 = (unsigned char *) (arg0 + 0x34);
    temp_f20 = lbl_80385670 / lbl_80385B08;
    sp50 = sp78 - M2C_FIELD(arg0, f32 *, 0x30);
    sp68 = sp50;
    var_r25 = 0;
    sp48 = sp70 - M2C_FIELD(arg0, f32 *, 0x28);
    sp4C = sp74 - M2C_FIELD(arg0, f32 *, 0x2C);
    sp60 = sp48;
    sp64 = sp4C;
    temp_f22 = M2C_FIELD(arg0, f32 *, 0x18) * lbl_803899BC;
    temp_f29 = lbl_803899D8;
    temp_f25 = (sp60 * sp60) + (sp68 * sp68);
    temp_f21 = temp_f22 * temp_f22;
    sp34 = M2C_FIELD(arg0, s32 *, 8);
    temp_r27 = (s32) M2C_FIELD(arg0, f32 *, 0x14);
    temp_f30 = lbl_803899B0;
loop_26:
    if (var_r25 < temp_r27) {
        var_r24 = 0U;
        sp54 = M2C_FIELD(var_r26, f32 *, 0);
        sp58 = M2C_FIELD(var_r26, f32 *, 4);
        sp5C = M2C_FIELD(var_r26, f32 *, 8);
        temp_f1 = sp54 - sp70;
        temp_f2 = sp58 - sp74;
        temp_f3 = sp5C - sp78;
        if (((temp_f3 * temp_f3) + ((temp_f1 * temp_f1) + (temp_f2 * temp_f2))) > temp_f21) {
            var_r24 = 1U;
            /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_r30 = fn_8015F1BC(sp60, sp68, temp_f3);
            if (lbl_803899B0 == temp_f25) {
                var_f0 = lbl_803899C0;
            } else {
                var_f0 = (f64) temp_f25 * __frsqrte(temp_f25);
            }
            sp40 = -fn_8015F1BC(sp64, (f32) var_f0, ((s32)0));
            sp42 = temp_r30;
            sp44 = 0;
            fn_800139B8((u32) &spC0, (u32) &sp40, 4U, 0U);
            temp_r30_2 = (s16) ((lbl_803899C8 * ((lbl_803899CC * (f32) fn_801F9500()) / lbl_803899D0)) / lbl_803899CC);
            temp_f4 = (f32) fn_801F9500();
            sp3A = 0;
            sp3C = temp_r30_2;
            sp38 = (s16) ((lbl_803899C8 * ((lbl_803899D4 * temp_f4) / lbl_803899D0)) / lbl_803899CC);
            fn_800134B4(M2C_BITWISE(f32, fn_800139B8((u32) &sp90, (u32) &sp38, 0U, 0U)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(var_r26, f32 *, 0) = (f32) ((temp_f22 * spA8) + sp70);
            M2C_FIELD(var_r26, f32 *, 4) = (f32) ((temp_f22 * spAC) + sp74);
            M2C_FIELD(var_r26, f32 *, 8) = (f32) ((temp_f22 * spB0) + sp78);
            sp54 = M2C_FIELD(var_r26, f32 *, 0);
            sp58 = M2C_FIELD(var_r26, f32 *, 4);
            sp5C = M2C_FIELD(var_r26, f32 *, 8);
        }
        temp_f6 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x38) + ((sp5C * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x28)) + ((sp54 * M2C_FIELD(&lbl_802FA2B0, f32 *, 8)) + (sp58 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x18))));
        temp_f4_2 = (sp5C * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x24)) + ((sp54 * M2C_FIELD(&lbl_802FA2B0, f32 *, 4)) + (sp58 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x14)));
        temp_f0 = (sp5C * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x20)) + ((sp54 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0)) + (sp58 * M2C_FIELD(&lbl_802FA2B0, f32 *, 0x10)));
        sp5C = temp_f6;
        sp58 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x34) + temp_f4_2;
        sp54 = M2C_FIELD(&lbl_802FA2B0, f32 *, 0x30) + temp_f0;
        temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x18);
        temp_f1_3 = (temp_f1_2 + (f32) temp_f6) / temp_f1_2;
        if (temp_f1_3 < temp_f30) {
            var_f0_2 = temp_f30;
        } else if (temp_f1_3 < lbl_80385674) {
            var_f0_2 = (f32) M2C_FIELD(arg0, u8 *, 0xB) * ((temp_f1_3 - temp_f30) / (lbl_80385674 - temp_f30));
        } else {
            if (temp_f1_3 < lbl_803899DC) {
                var_r0 = M2C_FIELD(arg0, u8 *, 0xB);
            } else {
                var_r0 = 0;
            }
            var_f0_2 = (f32) var_r0;
        }
        temp_r3 = (s8) var_f0_2;
        unksp37 = temp_r3;
        temp_f7 = M2C_FIELD(&lbl_802FA270, f32 *, 0x2C) * sp5C;
        unksp37 = (s8) ((f32) (u8) temp_r3 * (lbl_803861C0 * M2C_FIELD(arg0, f32 *, 0x20)));
        if (temp_f7 != temp_f30) {
            sp58 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0x14) * sp58) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x24) * sp5C)) / temp_f7;
            sp54 = ((M2C_FIELD(&lbl_802FA270, f32 *, 0) * sp54) + (M2C_FIELD(&lbl_802FA270, f32 *, 0x20) * sp5C)) / temp_f7;
            sp5C = M2C_BITWISE(f32, fn_80175064(-sp5C));
        } else {
            sp54 = temp_f30;
            sp58 = temp_f30;
            sp5C = temp_f30;
        }
        if (var_r24 != 0U) {
            M2C_FIELD(var_r26, s16 *, 0xC) = (s16) (lbl_803899BC + sp54);
            M2C_FIELD(var_r26, s16 *, 0xE) = (s16) (lbl_803899BC + sp58);
        }
        if ((u32) (((u32) ((s32)0) >> 0x1EU) & 1) == 0) {
            temp_r3_2 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_2 + 1);
            *temp_r3_2 = 0xB0;
            sp30 = sp54;
            temp_r3_3 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            sp2C = sp58;
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_3 + 2);
            *temp_r3_3 = (s16) ((lbl_80385668 == 2) + 2);
            sp28 = sp5C;
            temp_r3_4 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_4 + 4);
            *temp_r3_4 = sp30;
            temp_r3_5 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_5 + 4);
            *temp_r3_5 = sp2C;
            temp_r3_6 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_6 + 4);
            *temp_r3_6 = sp28;
            temp_r3_7 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
            M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_7 + 4);
            *temp_r3_7 = sp34;
            if ((s32) !lbl_80385668) {
                sp24 = sp54;
                temp_r3_8 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp1C = sp5C;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_8 + 4);
                *temp_r3_8 = sp24;
                sp20 = sp58 - lbl_803899E0;
                temp_r3_9 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_9 + 4);
                *temp_r3_9 = sp20;
                temp_r3_10 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_10 + 4);
                *temp_r3_10 = sp1C;
                temp_r3_11 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_11 + 4);
                *temp_r3_11 = sp34;
            } else if ((s32) lbl_80385668 == 1) {
                temp_r3_12 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp10 = sp5C;
                unksp37 = 0;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_12 + 4);
                sp18 = (temp_f20 * ((f32) M2C_FIELD(var_r26, s16 *, 0xC) - sp54)) + sp54;
                *temp_r3_12 = sp18;
                temp_r3_13 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                sp14 = (temp_f20 * ((f32) M2C_FIELD(var_r26, s16 *, 0xE) - sp58)) + sp58;
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_13 + 4);
                *temp_r3_13 = sp14;
                temp_r3_14 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_14 + 4);
                *temp_r3_14 = sp10;
                temp_r3_15 = M2C_FIELD(lbl_80386AF0, s8 **, 8);
                M2C_FIELD(lbl_80386AF0, s8 **, 8) = (s8 *) (temp_r3_15 + 4);
                *temp_r3_15 = sp34;
            }
            M2C_FIELD(var_r26, s16 *, 0xC) = (s16) (lbl_803899BC + sp54);
            M2C_FIELD(var_r26, s16 *, 0xE) = (s16) (lbl_803899BC + sp58);
        }
        var_r25 += 1;
        var_r26 += 0x10;
        goto loop_26;
    }
    M2C_FIELD(arg0, f32 *, 0x28) = sp70;
    M2C_FIELD(arg0, f32 *, 0x2C) = sp74;
    M2C_FIELD(arg0, f32 *, 0x30) = sp78;
    return 1U;
}
