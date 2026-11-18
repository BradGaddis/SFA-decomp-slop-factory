#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020B328;
__declspec(section ".data") extern M2C_UNK lbl_8022BFF8;
__declspec(section ".data") extern M2C_UNK lbl_8022C1E0;
__declspec(section ".data") extern M2C_UNK lbl_802C0300;
extern f32 lbl_80385B00;
extern f32 lbl_80385D94;
extern const f32 lbl_803881EC;
extern const f32 lbl_80388200;
extern const f64 lbl_80388220;
extern const f32 lbl_80388228;
extern const f32 lbl_8038824C;
extern f32 lbl_80388250;
extern const f64 lbl_80388288;
extern const f64 lbl_80388290;
extern f32 lbl_80388298;
extern f32 lbl_8038829C;
extern f32 lbl_803882A0;
extern const f32 lbl_803882A4;
extern const f32 lbl_803882A8;
extern const f32 lbl_803882AC;

extern f32 fn_80061EE4();
extern f32 fn_80065284();
extern f32 fn_8007F640();
extern f32 fn_8008436C();
u32 fn_8007DCC8(u32 arg0) {
    M2C_UNK sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_10;
    f32 temp_f2_11;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f2_7;
    f32 temp_f2_8;
    f32 temp_f2_9;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f3_5;
    f32 temp_f3_6;
    f32 temp_f3_7;
    f32 temp_f3_8;
    f32 temp_f3_9;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 var_f0;
    f32 var_f1;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f25;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f5;
    f32 var_f5_2;
    f64 var_f1_2;
    s32 var_r29;
    u32 temp_r5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 var_r3;
    u8 temp_r3;

    u8 *sp32;
    u8 *sp3C;
    u8 *sp38;
    u8 *sp34;
    u8 *sp48;
    u8 *sp44;
    u8 *sp40;
    temp_f24 = lbl_80385B00 * lbl_80385B00;
    var_f25 = M2C_FIELD(arg0, f32 *, 0x140);
    var_f1 = M2C_FIELD(&lbl_802C0300, f32 *, 4);
    sp8 = M2C_FIELD(&lbl_8020B328, f32 *, 0);
    temp_f29 = M2C_FIELD(arg0, f32 *, 0x13C);
    spC = M2C_FIELD(&lbl_8020B328, f32 *, 4);
    temp_f28 = M2C_FIELD(arg0, f32 *, 0x144);
    sp10 = M2C_FIELD(&lbl_8020B328, f32 *, 8);
    if (var_f25 < var_f1) {
        *((s32 *) &var_f25) = var_f1;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x18C));
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0x190));
        var_f1 = M2C_FIELD(arg0, f32 *, 0x144);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (var_f1 + M2C_FIELD(arg0, f32 *, 0x194));
    }
    if (M2C_FIELD(((u8 *)&lbl_8022C1E0 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) * 0xC)), s16 *, 0xA) & 1) {
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0xD0));
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0xD4));
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x144);
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (temp_f1 + M2C_FIELD(arg0, f32 *, 0xD8));
        fn_80024194(arg0, (u32) &sp20, temp_f1, ((s32)0), ((s32)0));
        temp_f3 = M2C_FIELD(arg0, f32 *, 0x148);
        var_f1 = (M2C_FIELD(arg0, f32 *, 0x150) * sp28) + ((temp_f3 * sp20) + (M2C_FIELD(arg0, f32 *, 0x14C) * sp24));
        if (var_f1 < lbl_803881EC) {
            M2C_FIELD(arg0, f32 *, 0x148) = (f32) ((lbl_80388200 * sp20) + temp_f3);
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_80388200 * sp24) + M2C_FIELD(arg0, f32 *, 0x14C));
            var_f1 = sp28;
            M2C_FIELD(arg0, f32 *, 0x150) = (f32) ((lbl_80388200 * var_f1) + M2C_FIELD(arg0, f32 *, 0x150));
        }
    }
    temp_f1_2 = M2C_BITWISE(f32, fn_8007F640(arg0, (u32) &sp20, var_f1, ((s32)0)));
    if (lbl_803881EC < temp_f1_2) {
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) ((sp20 * temp_f1_2) + M2C_FIELD(arg0, f32 *, 0x13C));
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) ((sp24 * temp_f1_2) + M2C_FIELD(arg0, f32 *, 0x140));
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) ((sp28 * temp_f1_2) + M2C_FIELD(arg0, f32 *, 0x144));
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FD);
    if ((s8) temp_r3 > 0) {
        M2C_FIELD(arg0, u8 *, 0x1FD) = (u8) (temp_r3 - 1);
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x13C) - M2C_FIELD(&lbl_802C0300, f32 *, 0);
    sp14 = temp_f2;
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x140) - M2C_FIELD(&lbl_802C0300, f32 *, 4);
    sp18 = temp_f1_3;
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x144) - M2C_FIELD(&lbl_802C0300, f32 *, 8);
    sp1C = temp_f3_2;
    temp_f26 = (temp_f3_2 * temp_f3_2) + ((temp_f2 * temp_f2) + (temp_f1_3 * temp_f1_3));
    if (lbl_803881EC == temp_f26) {
        var_f1_2 = lbl_80388220;
    } else {
        var_f1_2 = (f64) temp_f26 * __frsqrte(temp_f26);
    }
    fn_80067828(M2C_FIELD(arg0, f32 *, 0x13C), M2C_FIELD(arg0, f32 *, 0x144), (f32) (lbl_80388288 + (lbl_80388290 + var_f1_2)));
    ((s32)0);
    if (temp_f26 == lbl_80388298) {
        temp_f3_3 = M2C_FIELD(&lbl_802C0300, f32 *, 0) + sp8;
        temp_f2_2 = M2C_FIELD(&lbl_802C0300, f32 *, 4) + spC;
        sp20 = temp_f3_3;
        sp24 = temp_f2_2;
        sp28 = M2C_FIELD(&lbl_802C0300, f32 *, 8) + sp10;
        sp14 = M2C_FIELD(arg0, f32 *, 0x13C) + sp8;
        sp18 = M2C_FIELD(arg0, f32 *, 0x140) + spC;
        sp1C = M2C_FIELD(arg0, f32 *, 0x144) + sp10;
        ((s32)0);
        if (M2C_BITWISE(f32, fn_80061EE4(lbl_8038824C, temp_f2_2, temp_f3_3, sp8, ((s32)0), ((s32)0))) == lbl_803881EC) {
            temp_f5 = (lbl_8038829C * (u32) sp34) + (u32) sp40;
            sp20 = temp_f5;
            sp24 = (lbl_8038829C * (u32) sp38) + (u32) sp44;
            sp28 = (lbl_8038829C * (u32) sp3C) + (u32) sp48;
            M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (temp_f5 - sp8);
            M2C_FIELD(arg0, f32 *, 0x140) = (f32) (sp24 - spC);
            M2C_FIELD(arg0, f32 *, 0x144) = (f32) (sp28 - sp10);
            if ((((u32) sp3C * M2C_FIELD(arg0, f32 *, 0x150)) + (((u32) sp34 * M2C_FIELD(arg0, f32 *, 0x148)) + ((u32) sp38 * M2C_FIELD(arg0, f32 *, 0x14C)))) < lbl_803881EC) {
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_803881EC;
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803881EC;
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_803881EC;
            }
  var_f4 = (float)(u32) (sp34);
             var_f3 = (float)(u32) (sp38);
            var_f5 = (float)(u32) (sp3C);
            if ((var_f3 > lbl_803881EC) && (var_f3 < M2C_FIELD(((u8 *)&lbl_8022BFF8 + ((u32) sp32 * 0xC)), f32 *, 8))) {
                var_f3 = lbl_803881EC;
                temp_f0 = (f32) __frsqrte((var_f4 * var_f4) + (var_f5 * var_f5));
                var_f4 *= temp_f0;
                var_f5 *= temp_f0;
            }
            if (((var_f5 * M2C_FIELD(arg0, f32 *, 0x168)) + ((var_f4 * M2C_FIELD(arg0, f32 *, 0x160)) + (var_f3 * M2C_FIELD(arg0, f32 *, 0x164)))) < lbl_803881EC) {
                M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_803881EC;
                M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_803881EC;
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_803881EC;
            }
        }
    }
    temp_f31 = lbl_803881EC;
    var_r29 = 0;
loop_24:
    sp20 = M2C_FIELD(arg0, f32 *, 0x13C) + sp8;
    sp24 = M2C_FIELD(arg0, f32 *, 0x140) + spC;
    sp28 = M2C_FIELD(arg0, f32 *, 0x144) + sp10;
    var_f1_3 = M2C_BITWISE(f32, fn_80065284((u32) &sp20, (u32) &sp2C, 0U, 0x401U, lbl_8038829C));
    if (var_f1_3 > temp_f31) {
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (((u32) sp34 * var_f1_3) + M2C_FIELD(arg0, f32 *, 0x13C));
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (((u32) sp38 * var_f1_3) + M2C_FIELD(arg0, f32 *, 0x140));
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (((u32) sp3C * var_f1_3) + M2C_FIELD(arg0, f32 *, 0x144));
        temp_f4 = M2C_FIELD(arg0, f32 *, 0x148);
        temp_f2_3 = ((u32) sp3C * M2C_FIELD(arg0, f32 *, 0x150)) + (((u32) sp34 * temp_f4) + ((u32) sp38 * M2C_FIELD(arg0, f32 *, 0x14C)));
        if (temp_f31 > temp_f2_3) {
            temp_f2_4 = temp_f2_3 * lbl_803882A0;
            M2C_FIELD(arg0, f32 *, 0x148) = (f32) (((u32) sp34 * temp_f2_4) + temp_f4);
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) (((u32) sp38 * temp_f2_4) + M2C_FIELD(arg0, f32 *, 0x14C));
            M2C_FIELD(arg0, f32 *, 0x150) = (f32) (((u32) sp3C * temp_f2_4) + M2C_FIELD(arg0, f32 *, 0x150));
        }
        var_f4_2 = (float)(u32) (sp38);
        var_f3_2 = (float)(u32) (sp34);
        var_f5_2 = (float)(u32) (sp3C);
        if ((var_f4_2 > temp_f31) && (var_f4_2 < M2C_FIELD(((u8 *)&lbl_8022BFF8 + ((u32) sp32 * 0xC)), f32 *, 8))) {
            var_f4_2 = temp_f31;
            temp_f0_2 = (f32) __frsqrte((var_f3_2 * var_f3_2) + (var_f5_2 * var_f5_2));
            var_f3_2 *= temp_f0_2;
            var_f5_2 *= temp_f0_2;
        }
        temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x160);
        temp_f1_4 = (var_f5_2 * M2C_FIELD(arg0, f32 *, 0x168)) + ((var_f3_2 * temp_f2_5) + (var_f4_2 * M2C_FIELD(arg0, f32 *, 0x164)));
        if (temp_f1_4 < temp_f31) {
            temp_f1_5 = temp_f1_4 * lbl_803882A0;
            M2C_FIELD(arg0, f32 *, 0x160) = (f32) ((var_f3_2 * temp_f1_5) + temp_f2_5);
            M2C_FIELD(arg0, f32 *, 0x164) = (f32) ((var_f4_2 * temp_f1_5) + M2C_FIELD(arg0, f32 *, 0x164));
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) ((var_f5_2 * temp_f1_5) + M2C_FIELD(arg0, f32 *, 0x168));
        }
        var_f1_3 = (float)(u32) (sp38);
        if ((var_f1_3 > temp_f31) && (var_f1_3 < M2C_FIELD(((u8 *)&lbl_8022BFF8 + ((u32) sp32 * 0xC)), f32 *, 8))) {
            M2C_FIELD(arg0, u8 *, 0x1FD) = 1U;
        }
        var_r29 += 1;
        if (2 > var_r29) {
            goto loop_24;
        }
    }
    temp_ret_2 = fn_8006F280(arg0 + 0x13C, (u32) &sp2C, var_f1_3, ((s32)0));
    var_f1_4 = M2C_BITWISE(f32, temp_ret_2);
    if (temp_ret_2 != 0) {
        temp_f7 = M2C_FIELD(arg0, f32 *, 0x13C);
        temp_f6 = (u32) sp40 - temp_f7;
        sp20 = temp_f6;
        temp_f3_4 = (u32) sp44 - M2C_FIELD(arg0, f32 *, 0x140);
        sp24 = temp_f3_4;
        temp_f3_5 = (u32) sp48 - M2C_FIELD(arg0, f32 *, 0x144);
        temp_f4_2 = ((u32) sp3C * temp_f3_5) + (((u32) sp34 * temp_f6) + ((u32) sp38 * temp_f3_4));
        *((s32 *) &sp28) = temp_f3_5;
        M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (((u32) sp34 * temp_f4_2) + temp_f7);
        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (((u32) sp38 * temp_f4_2) + M2C_FIELD(arg0, f32 *, 0x140));
        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (((u32) sp3C * temp_f4_2) + M2C_FIELD(arg0, f32 *, 0x144));
        M2C_FIELD(arg0, f32 *, 0x13C) = (float)(u32) (sp40);
        M2C_FIELD(arg0, f32 *, 0x144) = (float)(u32) (sp48);
        temp_f3_6 = M2C_FIELD(arg0, f32 *, 0x148);
        temp_f2_6 = (M2C_FIELD(arg0, f32 *, 0x150) * (u32) sp3C) + ((temp_f3_6 * (u32) sp34) + (M2C_FIELD(arg0, f32 *, 0x14C) * (u32) sp38));
        if (lbl_803881EC > temp_f2_6) {
            temp_f2_7 = temp_f2_6 * lbl_803882A0;
            M2C_FIELD(arg0, f32 *, 0x148) = (f32) (((u32) sp34 * temp_f2_7) + temp_f3_6);
            M2C_FIELD(arg0, f32 *, 0x150) = (f32) (((u32) sp3C * temp_f2_7) + M2C_FIELD(arg0, f32 *, 0x150));
        }
        temp_f2_8 = M2C_FIELD(arg0, f32 *, 0x160);
        var_f1_4 = (temp_f2_8 * (u32) sp34) + (M2C_FIELD(arg0, f32 *, 0x164) * (u32) sp38);
        temp_f3_7 = (M2C_FIELD(arg0, f32 *, 0x168) * (u32) sp3C) + var_f1_4;
        if (temp_f3_7 < lbl_803881EC) {
            temp_f3_8 = temp_f3_7 * lbl_803882A0;
            M2C_FIELD(arg0, f32 *, 0x160) = (f32) (((u32) sp34 * temp_f3_8) + temp_f2_8);
            var_f1_4 = (float)(u32) (sp3C);
            M2C_FIELD(arg0, f32 *, 0x168) = (f32) ((var_f1_4 * temp_f3_8) + M2C_FIELD(arg0, f32 *, 0x168));
        }
    }
    sp20 = temp_f29;
    sp28 = temp_f28;
    sp24 = lbl_8038829C + var_f25;
    temp_f1_6 = M2C_BITWISE(f32, fn_80066520((u32) &sp20, arg0 + 0x16C, 0U, 1U, var_f1_4));
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
        var_f0 = -((lbl_80388228 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x140));
    } else {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x140);
    }
    ((s32)0);
    if (temp_f1_6 == var_f0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0x172) != 0x1F) {
            temp_f2_9 = M2C_FIELD(arg0, f32 *, 0x140);
            temp_f3_9 = temp_f1_6 - temp_f2_9;
            if (temp_f3_9 < lbl_80388228) {
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) (temp_f2_9 + temp_f3_9);
            } else {
                M2C_FIELD(arg0, f32 *, 0x140) = (f32) ((lbl_80388250 * temp_f3_9 * lbl_80385B00) + temp_f2_9);
            }
            M2C_FIELD(arg0, u8 *, 0x1FC) = 1U;
            temp_r5 = M2C_FIELD(arg0, u32 *, 0x19C);
            if (temp_r5 != 0U) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x3A4) == 0) {
                    fn_8008436C((s32) arg0, 1, (s32) temp_r5);
                }
            } else if ((s32) M2C_FIELD(arg0, u8 *, 0x3A4) == 1) {
                fn_8008436C((s32) arg0, 0, 0);
            }
            temp_f2_10 = M2C_FIELD(arg0, f32 *, 0x178);
            if (temp_f2_10 < M2C_FIELD(((u8 *)&lbl_8022BFF8 + (M2C_FIELD(arg0, s16 *, 0x172) * 0xC)), f32 *, 8)) {
                temp_f2_11 = lbl_803882A4 * temp_f2_10 * temp_f24;
                M2C_FIELD(arg0, f32 *, 0x148) = (f32) ((M2C_FIELD(arg0, f32 *, 0x174) * temp_f2_11) + M2C_FIELD(arg0, f32 *, 0x148));
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x178) * temp_f2_11) + M2C_FIELD(arg0, f32 *, 0x14C));
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) ((M2C_FIELD(arg0, f32 *, 0x17C) * temp_f2_11) + M2C_FIELD(arg0, f32 *, 0x150));
                M2C_FIELD(arg0, f32 *, 0x160) = (f32) ((M2C_FIELD(arg0, f32 *, 0x174) * temp_f2_11) + M2C_FIELD(arg0, f32 *, 0x160));
                M2C_FIELD(arg0, f32 *, 0x164) = (f32) ((M2C_FIELD(arg0, f32 *, 0x178) * temp_f2_11) + M2C_FIELD(arg0, f32 *, 0x164));
                M2C_FIELD(arg0, f32 *, 0x168) = (f32) ((M2C_FIELD(arg0, f32 *, 0x17C) * temp_f2_11) + M2C_FIELD(arg0, f32 *, 0x168));
                M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
                M2C_FIELD(arg0, u8 *, 0x1FD) = 1U;
            } else {
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803881EC;
            }
            M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x174);
            M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x178);
            M2C_FIELD(arg0, f32 *, 0x1DC) = (f32) M2C_FIELD(arg0, f32 *, 0x17C);
        } else {
            M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
            if ((s32) M2C_FIELD(arg0, u8 *, 0x3A4) == 1) {
                fn_8008436C((s32) arg0, 0, 0);
            }
        }
    } else {
        M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
        if ((s32) M2C_FIELD(arg0, u8 *, 0x3A4) == 1) {
            fn_8008436C((s32) arg0, 0, 0);
        }
    }
    temp_f24_2 = lbl_80385D94;
    temp_f1_7 = var_f25 + lbl_803882A8;
    sp20 = temp_f29;
    sp24 = temp_f1_7;
    sp28 = temp_f28;
    lbl_80385D94 = lbl_803882AC;
    /* add `extern f32 fn_80066520(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_80066520((u32) &sp20, arg0 + 0x1A0, 0U, 0x100U, temp_f1_7);
    var_r3 = temp_ret;
    lbl_80385D94 = temp_f24_2;
    temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x1B8);
    if (temp_f1_8 < M2C_FIELD(arg0, f32 *, 0x184)) {
        M2C_FIELD(arg0, s16 *, 0x1A0) = (s16) M2C_FIELD(arg0, s16 *, 0x16C);
        M2C_FIELD(arg0, s16 *, 0x1A2) = (s16) M2C_FIELD(arg0, s16 *, 0x16E);
        M2C_FIELD(arg0, s16 *, 0x1A4) = (s16) M2C_FIELD(arg0, s16 *, 0x170);
        M2C_FIELD(arg0, s16 *, 0x1A6) = (s16) M2C_FIELD(arg0, s16 *, 0x172);
        M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x174);
        M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) M2C_FIELD(arg0, f32 *, 0x178);
        M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD(arg0, f32 *, 0x17C);
        M2C_FIELD(arg0, s32 *, 0x1B4) = (s32) M2C_FIELD(arg0, s32 *, 0x180);
        M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD(arg0, f32 *, 0x184);
        M2C_FIELD(arg0, s32 *, 0x1BC) = (s32) M2C_FIELD(arg0, s32 *, 0x188);
        var_r3 = M2C_BITWISE(u32, M2C_FIELD(arg0, f32 *, 0x18C));
        M2C_FIELD(arg0, u32 *, 0x1C0) = var_r3;
        M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) M2C_FIELD(arg0, f32 *, 0x190);
        M2C_FIELD(arg0, f32 *, 0x1C8) = (f32) M2C_FIELD(arg0, f32 *, 0x194);
        M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) M2C_FIELD(arg0, f32 *, 0x198);
        M2C_FIELD(arg0, u32 *, 0x1D0) = (u32) M2C_FIELD(arg0, u32 *, 0x19C);
    } else {
        ((s32)0);
        if (temp_f1_8 == lbl_803882AC) {
            M2C_FIELD(arg0, f32 *, 0x1B8) = temp_f24_2;
        }
    }
    return fn_80067728(var_r3, (u32) (u64) temp_ret, ((s32)0), ((s32)0));
}
