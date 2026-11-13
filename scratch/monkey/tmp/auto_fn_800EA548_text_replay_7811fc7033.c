#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215100;
__declspec(section ".data") extern M2C_UNK lbl_8025AFE0;
extern f32 lbl_80385B08;
extern const f32 lbl_803897A0;
extern const f32 lbl_803897B8;
extern const f32 lbl_803897DC;

u32 fn_800EA548(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    s32 sp14;
    u32 sp10;                                       /* compiler-managed */
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f7;
    s32 var_ctr;
    u32 var_r3;
    void *__restrict temp_r8;
    u8 *var_r7;

    var_r3 = arg0;
    var_r7 = (unsigned char *)(var_r3 + 0x40);
    var_ctr = 0xA;
    do {
        if ((u8) M2C_FIELD(var_r7, u8 *, 0x14) != 0) {
            M2C_FIELD(var_r7, f32 *, 4) = (f32) (M2C_FIELD(var_r7, f32 *, 4) + lbl_80385B08);
            temp_f4 = M2C_FIELD(var_r7, f32 *, 4);
            temp_f3 = M2C_FIELD(var_r7, f32 *, 0);
            if (temp_f4 > temp_f3) {
                M2C_FIELD(var_r7, u8 *, 0x14) = 0U;
            } else {
                temp_f3_2 = temp_f3 * lbl_803897DC;
                temp_f6 = lbl_803897A0 - (temp_f4 / temp_f3);
                if (temp_f4 < temp_f3_2) {
                    var_f7 = lbl_803897B8;
                } else {
                    var_f7 = (temp_f4 - temp_f3_2) / temp_f3_2;
                }
                temp_r8 = (u8 *)&lbl_8025AFE0 + ((s8) M2C_FIELD(var_r7, u8 *, 0x15) * 0x10);
                temp_f0 = M2C_FIELD(temp_r8, f32 *, 0);
                temp_f5 = lbl_803897A0 - var_f7;
                temp_f3_3 = lbl_803897A0 - temp_f0;
                var_r3 = M2C_FIELD(&lbl_80215100, u32 *, 8);
                sp8 = M2C_FIELD(&lbl_80215100, f32 *, 0);
                temp_f2 = lbl_803897A0 - M2C_FIELD(temp_r8, f32 *, 4);
                temp_f1 = lbl_803897A0 - M2C_FIELD(temp_r8, f32 *, 8);
                M2C_FIELD(var_r7, f32 *, 0x20) = (f32) ((temp_f3_3 * temp_f5) + temp_f0);
                spC = M2C_FIELD(&lbl_80215100, f32 *, 4);
                sp10 = var_r3;
                M2C_FIELD(var_r7, f32 *, 0x24) = (f32) ((temp_f2 * temp_f5) + M2C_FIELD(temp_r8, f32 *, 4));
                sp14 = M2C_FIELD(&lbl_80215100, s32 *, 0xC);
                sp8 = temp_f3_3;
                M2C_FIELD(var_r7, f32 *, 0x28) = (f32) ((temp_f1 * temp_f5) + M2C_FIELD(temp_r8, f32 *, 8));
                M2C_FIELD(var_r7, f32 *, 0x2C) = temp_f5;
                spC = temp_f2;
                sp10 = temp_f1;
                M2C_FIELD(var_r7, f32 *, 0x30) = (f32) ((temp_f3_3 * var_f7) + M2C_FIELD(temp_r8, f32 *, 0));
                M2C_FIELD(var_r7, f32 *, 0x34) = (f32) ((temp_f2 * var_f7) + M2C_FIELD(temp_r8, f32 *, 4));
                M2C_FIELD(var_r7, f32 *, 0x38) = (f32) ((temp_f1 * var_f7) + M2C_FIELD(temp_r8, f32 *, 8));
                M2C_FIELD(var_r7, f32 *, 0x3C) = temp_f6;
                M2C_FIELD(var_r7, f32 *, 0x40) = (f32) M2C_FIELD(temp_r8, f32 *, 0);
                M2C_FIELD(var_r7, f32 *, 0x44) = (f32) M2C_FIELD(temp_r8, f32 *, 4);
                M2C_FIELD(var_r7, f32 *, 0x48) = (f32) M2C_FIELD(temp_r8, f32 *, 8);
                M2C_FIELD(var_r7, f32 *, 0x4C) = temp_f6;
            }
        }
        var_r7 += 0x50;
        var_ctr -= 1;
    } while (var_ctr != 0);
    return var_r3;
}
