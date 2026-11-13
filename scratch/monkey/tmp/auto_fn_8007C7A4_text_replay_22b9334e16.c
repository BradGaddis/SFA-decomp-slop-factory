#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BDC8;
__declspec(section ".data") extern M2C_UNK lbl_8022BFF8;
extern f32 lbl_80385B00;
extern const f32 lbl_803881EC;
extern const f32 lbl_803881F0;
extern const f32 lbl_80388200;
extern f32 lbl_80388214;
extern f32 lbl_8038821C;
extern const f32 lbl_8038822C;
extern const f32 lbl_80388230;
extern const f32 lbl_80388234;
extern const f32 lbl_80388238;
extern f32 lbl_80388248;
extern f32 lbl_8038824C;
extern f32 lbl_80388250;
extern const f32 lbl_80388254;
extern const f32 lbl_80388258;
extern const f32 lbl_8038825C;

void fn_8007C7A4(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f4;
    s16 temp_r0;
    s16 temp_r3;
    s16 temp_r5;
    s16 temp_r5_2;

    temp_f31 = lbl_80385B00;
    temp_f30 = temp_f31 * temp_f31;
    temp_f6 = *((u8 *)&lbl_8022BDC8 + 8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC));
    temp_f1 = temp_f31 * (lbl_80388248 * (lbl_8038824C * (f32) M2C_FIELD(arg0, s16 *, 0x11E)) * temp_f6);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x28C) * temp_f1;
    sp8 = temp_f5;
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x290) * temp_f1;
    spC = temp_f4;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x294) * temp_f1;
    sp10 = temp_f3;
    temp_f1_2 = temp_f31 * (lbl_80388248 * (lbl_80388250 * (f32) M2C_FIELD(arg0, s16 *, 0x124)) * temp_f6);
    sp8 = (M2C_FIELD(arg0, f32 *, 0x274) * temp_f1_2) + temp_f5;
    spC = (M2C_FIELD(arg0, f32 *, 0x278) * temp_f1_2) + temp_f4;
    sp10 = (M2C_FIELD(arg0, f32 *, 0x27C) * temp_f1_2) + temp_f3;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) != 0) {
        sp8 = lbl_803881EC;
        spC = lbl_803881EC;
        sp10 = lbl_803881EC;
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
        temp_f9 = M2C_FIELD(arg0, f32 *, 0x178);
        temp_f2 = M2C_FIELD(arg0, f32 *, 0x174);
        temp_f7 = M2C_FIELD(arg0, f32 *, 0x17C);
        temp_f8 = (temp_f7 * sp10) + ((temp_f2 * sp8) + (temp_f9 * spC));
        if (temp_f8 < lbl_803881EC) {
            if (temp_f9 > lbl_803881EC) {
                if (temp_f9 < M2C_FIELD(((u8 *)&lbl_8022BFF8 + (M2C_FIELD(arg0, s16 *, 0x172) * 0xC)), f32 *, 8)) {
                    spC = -((temp_f9 * temp_f8) - spC);
                    sp8 = -((lbl_80388200 * (temp_f2 * temp_f8)) - sp8);
                    sp10 = -((lbl_80388200 * (temp_f7 * temp_f8)) - sp10);
                } else {
                    goto block_7;
                }
            } else {
block_7:
                sp8 = -((temp_f2 * temp_f8) - sp8);
                spC = -((M2C_FIELD(arg0, f32 *, 0x178) * temp_f8) - spC);
                sp10 = -((M2C_FIELD(arg0, f32 *, 0x17C) * temp_f8) - sp10);
            }
        }
    }
    fn_8007CDC4((s32) arg0, (s32) &sp8);
    if ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x218) == 0) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x112) != 0) {
                    if ((f32) M2C_FIELD(arg0, s16 *, 0xEE) > lbl_80388254) {
                        M2C_FIELD(arg0, u8 *, 0x218) = 1U;
                    }
                }
            } else if ((s8) M2C_FIELD(arg0, u8 *, 0x112) == 0) {
                if ((s16) M2C_FIELD(arg0, s16 *, 0xEE) <= 0) {
                    goto block_16;
                }
            } else {
block_16:
                M2C_FIELD(arg0, u8 *, 0x218) = 0U;
            }
        } else {
            M2C_FIELD(arg0, u8 *, 0x218) = 0U;
            if ((s8) M2C_FIELD(arg0, u8 *, 0x112) != 0) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
                    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x14C);
                    temp_f5_2 = (lbl_80388258 / (lbl_80388238 + *((u8 *)&lbl_8022BFF8 + (M2C_FIELD(arg0, s16 *, 0x172) * 0xC)))) * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 4);
                    temp_f3_2 = temp_f4_2 + ((temp_f5_2 * temp_f31) + (lbl_80388200 * temp_f5_2 * temp_f30));
                    M2C_FIELD(arg0, f32 *, 0x14C) = temp_f3_2;
                    M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
                    M2C_FIELD(arg0, f32 *, 0x258) = (f32) lbl_803881F0;
                    fn_80091A44((u32) (s8) M2C_FIELD(arg0, u8 *, 0x1FA), 0xB6U, 0U, 0U, 0U, lbl_80388238, lbl_803881EC, temp_f3_2, temp_f4_2);
                }
            } else if ((s8) M2C_FIELD(arg0, u8 *, 0x111) != 0) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0) {
                    if (M2C_FIELD(arg0, f32 *, 0x258) > lbl_803881EC) {
                        M2C_FIELD(arg0, f32 *, 0x14C) = (f32) -((lbl_8038821C * temp_f30) - M2C_FIELD(arg0, f32 *, 0x14C));
                        M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_8038825C * temp_f30) + M2C_FIELD(arg0, f32 *, 0x14C));
                        M2C_FIELD(arg0, f32 *, 0x258) = (f32) (M2C_FIELD(arg0, f32 *, 0x258) - lbl_80385B00);
                    }
                }
            }
        }
    } else {
        M2C_FIELD(arg0, u8 *, 0x218) = 0U;
    }
    var_f4 = lbl_80385B00 * lbl_80385B00;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x218) != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_80385B00 * (lbl_8038822C * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 4))) + M2C_FIELD(arg0, f32 *, 0x14C));
                M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) -((lbl_8038821C * var_f4) - M2C_FIELD(arg0, f32 *, 0x14C));
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((var_f4 * (lbl_80388230 * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 4))) + M2C_FIELD(arg0, f32 *, 0x14C));
        } else {
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_80388234 * var_f4) + M2C_FIELD(arg0, f32 *, 0x14C));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0) {
            temp_r5 = M2C_FIELD(arg0, s16 *, 0x1F6);
            M2C_FIELD(arg0, s16 *, 0x1F6) = (s16) ((lbl_80385B00 * (lbl_80388214 * (f32) ((M2C_FIELD(arg0, s16 *, 0x11E) << 5) - temp_r5))) + (f32) temp_r5);
            temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x1F8);
            M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) ((lbl_80385B00 * (lbl_80388214 * (f32) ((-(M2C_FIELD(arg0, s16 *, 0x124) << 5) - (M2C_FIELD(arg0, s16 *, 0x120) << 5)) - temp_r5_2))) + (f32) temp_r5_2);
        }
        temp_r3 = M2C_FIELD(arg0, s16 *, 0x1F6);
        var_f4 = lbl_80388214;
        M2C_FIELD(arg0, s16 *, 0x1F6) = (s16) -((var_f4 * (f32) temp_r3 * lbl_80385B00) - (f32) temp_r3);
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x1F8);
        M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) -((var_f4 * (f32) temp_r0 * lbl_80385B00) - (f32) temp_r0);
    }
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_8038821C * temp_f30) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x148));
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0x14C));
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x144);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (temp_f1_3 + M2C_FIELD(arg0, f32 *, 0x150));
    if ((s32) M2C_FIELD(arg0, u8 *, 0x136) == 1) {
        fn_8007D630((void *) arg0);
    } else {
        fn_8007CF88(arg0, temp_f1_3, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), var_f4, M2C_ERROR(/* Read from unset register $f5 */));
    }
    fn_8007DCC8(arg0);
    fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4, arg0 + 0x13C);
}