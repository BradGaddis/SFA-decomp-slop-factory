#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C7B0;
__declspec(section ".data") extern M2C_UNK lbl_8029B2F0;
extern f32 lbl_80385B00;
extern const f32 lbl_80388408;
extern const f32 lbl_80388414;
extern const f32 lbl_80388430;

u32 fn_80089388(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp20;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r3;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f31;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f2_6;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_f3;
    f32 temp_f4;
    s32 var_r29;
    u8 *var_r30;
    void *temp_r28;

    u8 *sp1C;
    u8 *sp18;
    u8 *sp28;
    u8 *sp24;
    temp_f30 = lbl_80385B00 * lbl_80385B00;
    var_r30 = (unsigned char *) (arg0 + 0x3C);
    temp_r28 = (u8 *)&lbl_8022C7B0 + (M2C_FIELD(arg0, s16 *, 0x38) * 0x50);
    fn_80089FA4(&sp14);
    var_r3 = &lbl_8029B2F0;
    temp_f31 = lbl_80388430;
    temp_f29 = lbl_80388408;
    var_r29 = 0;
loop_16:
    if (var_r29 < (s16) M2C_FIELD(temp_r28, s16 *, 0x2C)) {
        sp8 = M2C_FIELD(var_r30, f32 *, 0) + M2C_FIELD(&lbl_8029B2F0, f32 *, 0);
        temp_f2 = M2C_FIELD(var_r30, f32 *, 4);
        spC = temp_f2 + M2C_FIELD(&lbl_8029B2F0, f32 *, 4);
        temp_f1 = M2C_FIELD(var_r30, f32 *, 8);
        sp10 = temp_f1 + M2C_FIELD(&lbl_8029B2F0, f32 *, 8);
        fn_80089D18((u32) &sp20, (u32) &sp8, temp_f1, temp_f2, ((s32)0), ((s32)0));
        M2C_FIELD(var_r30, f32 *, 0x10) = (f32) ((temp_f31 * M2C_FIELD(temp_r28, f32 *, 0x10) * temp_f30) + M2C_FIELD(var_r30, f32 *, 0x10));
        M2C_FIELD(var_r30, f32 *, 0xC) = (f32) ((temp_f30 * (sp20 * M2C_FIELD(temp_r28, f32 *, 0x14))) + M2C_FIELD(var_r30, f32 *, 0xC));
        M2C_FIELD((u32) var_r30, f32 *, 0x10) = (f32) ((temp_f30 * ((u32) sp24 * M2C_FIELD(temp_r28, f32 *, 0x14))) + M2C_FIELD(var_r30, f32 *, 0x10));
        M2C_FIELD((u32) var_r30, f32 *, 0x14) = (f32) ((temp_f30 * ((u32) sp28 * M2C_FIELD(temp_r28, f32 *, 0x14))) + M2C_FIELD(var_r30, f32 *, 0x14));
        temp_f1_2 = M2C_FIELD(var_r30, f32 *, 0xC);
        M2C_FIELD(var_r30, f32 *, 0xC) = (f32) -((temp_f30 * (temp_f1_2 * M2C_FIELD(temp_r28, f32 *, 0x18))) - temp_f1_2);
        temp_f1_3 = M2C_FIELD(var_r30, f32 *, 0x10);
        M2C_FIELD(var_r30, f32 *, 0x10) = (f32) -((temp_f30 * (temp_f1_3 * M2C_FIELD(temp_r28, f32 *, 0x18))) - temp_f1_3);
        temp_f1_4 = M2C_FIELD(var_r30, f32 *, 0x14);
        M2C_FIELD(var_r30, f32 *, 0x14) = (f32) -((temp_f30 * (temp_f1_4 * M2C_FIELD(temp_r28, f32 *, 0x18))) - temp_f1_4);
        /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_f1_5 = fn_8015F068((s32) M2C_FIELD(var_r30, s16 *, 0x24));
        M2C_FIELD(var_r30, f32 *, 0) = (f32) (M2C_FIELD(var_r30, f32 *, 0) + ((M2C_FIELD(var_r30, f32 *, 0x18) * temp_f1_5) + M2C_FIELD(var_r30, f32 *, 0xC)));
        M2C_FIELD(var_r30, f32 *, 4) = (f32) (M2C_FIELD(var_r30, f32 *, 4) + ((M2C_FIELD(var_r30, f32 *, 0x1C) * temp_f1_5) + M2C_FIELD(var_r30, f32 *, 0x10)));
        M2C_FIELD(var_r30, f32 *, 8) = (f32) (M2C_FIELD(var_r30, f32 *, 8) + ((M2C_FIELD(var_r30, f32 *, 0x20) * temp_f1_5) + M2C_FIELD(var_r30, f32 *, 0x14)));
        if ((s8) M2C_FIELD(temp_r28, u8 *, 0x25) != 0) {
            M2C_FIELD(var_r30, f32 *, 0) = (f32) (M2C_FIELD(var_r30, f32 *, 0) + sp14);
            M2C_FIELD((u32) var_r30, f32 *, 4) = (f32) (M2C_FIELD((u32) var_r30, f32 *, 4) + (u32) sp18);
            M2C_FIELD((u32) var_r30, f32 *, 8) = (f32) (M2C_FIELD((u32) var_r30, f32 *, 8) + (u32) sp1C);
        }
        temp_f1_6 = M2C_FIELD(temp_r28, f32 *, 0);
        temp_f2_2 = M2C_FIELD(var_r30, f32 *, 0);
        if (temp_f2_2 < (temp_f29 * -temp_f1_6)) {
            M2C_FIELD(var_r30, f32 *, 0) = (f32) (temp_f2_2 + temp_f1_6);
        } else {
            ((s32)0);
            if (temp_f2_2 == (temp_f29 * temp_f1_6)) {
                M2C_FIELD(var_r30, f32 *, 0) = (f32) (temp_f2_2 - temp_f1_6);
            }
        }
        temp_f1_7 = M2C_FIELD(temp_r28, f32 *, 4);
        temp_f2_3 = M2C_FIELD(var_r30, f32 *, 4);
        if (temp_f2_3 < (temp_f29 * -temp_f1_7)) {
            M2C_FIELD(var_r30, f32 *, 4) = (f32) (temp_f2_3 + temp_f1_7);
        } else {
            ((s32)0);
            if (temp_f2_3 == (temp_f29 * temp_f1_7)) {
                M2C_FIELD(var_r30, f32 *, 4) = (f32) (temp_f2_3 - temp_f1_7);
            }
        }
        temp_f1_8 = M2C_FIELD(temp_r28, f32 *, 8);
        temp_f2_4 = M2C_FIELD(var_r30, f32 *, 8);
        if (temp_f2_4 < (temp_f29 * -temp_f1_8)) {
            M2C_FIELD(var_r30, f32 *, 8) = (f32) (temp_f2_4 + temp_f1_8);
        } else {
            ((s32)0);
            if (temp_f2_4 == (temp_f1_8 * temp_f29)) {
                M2C_FIELD(var_r30, f32 *, 8) = (f32) (temp_f2_4 - temp_f1_8);
            }
        }
        var_r3 = (M2C_UNK *) M2C_FIELD(var_r30, s16 *, 0x24);
        var_r29 += 1;
        M2C_FIELD(var_r30, s16 *, 0x24) = (s16) (var_r3 + M2C_FIELD(var_r30, s16 *, 0x26));
        var_r30 += 0x2C;
        goto loop_16;
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x3DC);
    temp_f2_5 = M2C_FIELD(arg0, f32 *, 0x3D8);
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x3E0);
    temp_f4 = temp_f0 - temp_f2_5;
    if (lbl_80388414 != temp_f3) {
        if (lbl_80388414 != temp_f4) {
            M2C_FIELD(arg0, f32 *, 0x3D8) = (f32) ((temp_f3 * lbl_80385B00) + temp_f2_5);
            temp_f2_6 = M2C_FIELD(arg0, f32 *, 0x3DC);
            ((s32)0);
            if ((temp_f4 * (temp_f2_6 - M2C_FIELD(arg0, f32 *, 0x3D8))) == lbl_80388414) {
                M2C_FIELD(arg0, f32 *, 0x3D8) = temp_f2_6;
                M2C_FIELD(arg0, f32 *, 0x3E0) = (f32) lbl_80388414;
                return (u32) var_r3;
            }
            /* Duplicate return node #22. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        goto block_21;
    }
block_21:
    M2C_FIELD(arg0, f32 *, 0x3D8) = temp_f0;
    M2C_FIELD(arg0, f32 *, 0x3E0) = (f32) lbl_80388414;
    return (u32) var_r3;
}
