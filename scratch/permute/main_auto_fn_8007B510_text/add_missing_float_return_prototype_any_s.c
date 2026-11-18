#include "types.h"

M2C_UNK fn_8007CDC4(u32, f32 *);                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8022BDC8;
__declspec(section ".data") extern M2C_UNK lbl_8022BFF8;
extern const f32 lbl_80385B00;
extern f32 lbl_803881EC;
extern const f32 lbl_803881F0;
extern const f32 lbl_80388200;
extern const f32 lbl_80388214;
extern const f32 lbl_80388218;
extern const f32 lbl_8038821C;
extern const f64 lbl_80388220;
extern const f32 lbl_80388228;
extern const f32 lbl_8038822C;
extern const f32 lbl_80388230;
extern f32 lbl_80388234;

u32 fn_8007B510(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 sp10;
    f32 __attribute__((aligned(16))) temp_f4;
    f32 __attribute__((aligned(16))) temp_f2;
    s32 spC8;
    s16 temp_r5;
    f32 temp_f1_2;
    f32 temp_f8;
    f32 temp_f9;
    f64 var_f0;
    s16 var_r3;
    f32 temp_f5;
    s16 temp_r0_2;
    s32 spCC;
    f32 temp_f4_2;
    f32 temp_f30;
    f32 temp_f7;
    f32 temp_f2_2;
    s16 temp_r0_7;
    u16 s0;
    f32 sp8;
    s16 temp_r0_3;
    s16 temp_r0_4;
    f32 temp_f6;
    s16 temp_r0_6;
    f32 temp_f31;
    s16 temp_r3_2;
    f32 temp_f28;
    f32 spC;
    s16 temp_r0_5;
    f32 temp_f4_3;
    s16 temp_r5_2;
    f32 temp_f4_4;
    s16 temp_r0;
    f32 temp_f4_5;
    f32 temp_f1;
    void *__restrict temp_r3;
    u32 b0;

    temp_r3 = M2C_FIELD(arg0, void **, 0x100);
    temp_f28 = lbl_80385B00 * lbl_80385B00;
    temp_f4 = M2C_FIELD(temp_r3, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x140);
    temp_f31 = M2C_FIELD(temp_r3, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x13C);
    temp_f30 = M2C_FIELD(temp_r3, f32 *, 0x88) - M2C_FIELD(arg0, f32 *, 0x144);
    temp_f2 = (temp_f30 * temp_f30) + ((temp_f31 * temp_f31) + (temp_f4 * temp_f4));
    if (lbl_803881EC == temp_f2) {
        var_f0 = lbl_80388220;
    } else {
        var_f0 = (f64) temp_f2 * __frsqrte(temp_f2);
    }
    temp_f1 = lbl_80388228 * temp_f28;
    temp_f7 = M2C_FIELD(arg0, f32 *, 0x28C) * temp_f1;
    *((s32 *) &sp8) = temp_f7;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x290) * temp_f1;
    *((s32 *) &spC) = temp_f6;
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x294) * temp_f1;
    sp10 = temp_f5;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
        temp_f9 = M2C_FIELD(arg0, f32 *, 0x178);
        temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x174);
        temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x17C);
        temp_f8 = (temp_f4_2 * temp_f5) + ((temp_f2_2 * temp_f7) + (temp_f9 * temp_f6));
        if (temp_f8 < lbl_803881EC) {
            if ((temp_f9 > lbl_803881EC) && (temp_f9 < M2C_FIELD(((u8 *)&lbl_8022BFF8 + (M2C_FIELD(arg0, s16 *, 0x172) * 0xC)), f32 *, 8))) {
                spC = -((temp_f9 * temp_f8) - temp_f6);
                sp8 = -((lbl_80388200 * (temp_f2_2 * temp_f8)) - temp_f7);
                sp10 = -((lbl_80388200 * (temp_f4_2 * temp_f8)) - temp_f5);
            } else {
                sp8 = -((temp_f2_2 * temp_f8) - sp8);
                spC = -((M2C_FIELD(arg0, f32 *, 0x178) * temp_f8) - spC);
                sp10 = -((M2C_FIELD(arg0, f32 *, 0x17C) * temp_f8) - sp10);
            }
        }
    }
    fn_8007CDC4(arg0, &sp8);
    M2C_FIELD(arg0, u8 *, 0x218) = 0U;
    temp_f4_3 = lbl_80385B00 * lbl_80385B00;
    if ((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x218) != 0) {
            if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) != 0) {
                M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_80385B00 * (lbl_8038822C * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 4))) + M2C_FIELD(arg0, f32 *, 0x14C));
                M2C_FIELD(arg0, u8 *, 0x1FC) = 0U;
            }
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) -((lbl_8038821C * temp_f4_3) - M2C_FIELD(arg0, f32 *, 0x14C));
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((temp_f4_3 * (lbl_80388230 * M2C_FIELD(((u8 *)&lbl_8022BDC8 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0xC)), f32 *, 4))) + M2C_FIELD(arg0, f32 *, 0x14C));
        } else {
            M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_80388234 * temp_f4_3) + M2C_FIELD(arg0, f32 *, 0x14C));
        }
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FC) == 0) {
            temp_r5 = M2C_FIELD(arg0, s16 *, 0x1F6);
            M2C_FIELD(arg0, s16 *, 0x1F6) = (s16) ((lbl_80385B00 * (lbl_80388214 * (f32) ((M2C_FIELD(arg0, s16 *, 0x11E) << 5) - temp_r5))) + (f32) temp_r5);
            temp_r5_2 = M2C_FIELD(arg0, s16 *, 0x1F8);
            M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) ((lbl_80385B00 * (lbl_80388214 * (f32) ((-(M2C_FIELD(arg0, s16 *, 0x124) << 5) - (M2C_FIELD(arg0, s16 *, 0x120) << 5)) - temp_r5_2))) + (f32) temp_r5_2);
        }
        temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x1F6);
        M2C_FIELD(arg0, s16 *, 0x1F6) = (s16) -((lbl_80388214 * (f32) lbl_80385B00 * temp_r3_2) - (f32) temp_r3_2);
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x1F8);
        M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) -((lbl_80388214 * (f32) temp_r0 * lbl_80385B00) - (f32) temp_r0);
    }
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) ((lbl_8038821C * temp_f28) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x13C) = (f32) (M2C_FIELD(arg0, f32 *, 0x13C) + M2C_FIELD(arg0, f32 *, 0x148));
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x140) + M2C_FIELD(arg0, f32 *, 0x14C));
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) + M2C_FIELD(arg0, f32 *, 0x150));
    if ((f32) var_f0 < lbl_803881F0) {
        var_r3 = (s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x100), s32 *, 0x94);
    } else {
        /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8015F1BC(temp_f31, temp_f30, M2C_ERROR(/* Read from unset register $f3 */));
    }
    temp_f4_4 = lbl_80385B00 * lbl_80385B00;
    M2C_FIELD(arg0, s16 *, 0x1E0) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E2) = var_r3;
    temp_f1_2 = lbl_80388214 * temp_f4_4;
    M2C_FIELD(arg0, s16 *, 0x1E4) = 0;
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) (lbl_80388218 * (temp_f4_4 * (f32) (s16) (var_r3 - M2C_FIELD(arg0, s16 *, 0x156))));
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) (lbl_80388218 * (temp_f4_4 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x154)));
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) (lbl_80388218 * (temp_f4_4 * (f32) (s16) -M2C_FIELD(arg0, s16 *, 0x158)));
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x15A);
    M2C_FIELD(arg0, s16 *, 0x15A) = (s16) -(((f32) temp_r0_2 * temp_f1_2) - (f32) temp_r0_2);
    temp_r0_3 = M2C_FIELD(arg0, s16 *, 0x15C);
    M2C_FIELD(arg0, s16 *, 0x15C) = (s16) -(((f32) temp_r0_3 * temp_f1_2) - (f32) temp_r0_3);
    temp_r0_4 = M2C_FIELD(arg0, s16 *, 0x15E);
    temp_f4_5 = lbl_80388218 * lbl_80385B00;
    spC8 = 0x43300000;
    M2C_FIELD(arg0, s16 *, 0x15E) = (s16) -(((f32) temp_r0_4 * temp_f1_2) - (f32) temp_r0_4);
    M2C_FIELD(arg0, s16 *, 0x154) = (s16) (M2C_FIELD(arg0, s16 *, 0x154) + M2C_FIELD(arg0, s16 *, 0x15A));
    M2C_FIELD(arg0, s16 *, 0x156) = (s16) (M2C_FIELD(arg0, s16 *, 0x156) + M2C_FIELD(arg0, s16 *, 0x15C));
    M2C_FIELD(arg0, s16 *, 0x158) = (s16) (M2C_FIELD(arg0, s16 *, 0x158) + M2C_FIELD(arg0, s16 *, 0x15E));
    temp_r0_5 = M2C_FIELD(arg0, s16 *, 0x1E6);
    M2C_FIELD(arg0, s16 *, 0x1E6) = (s16) -(((f32) temp_r0_5 * temp_f4_5) - (f32) temp_r0_5);
    temp_r0_6 = M2C_FIELD(arg0, s16 *, 0x1E8);
    M2C_FIELD(arg0, s16 *, 0x1E8) = (s16) -(((f32) temp_r0_6 * temp_f4_5) - (f32) temp_r0_6);
    temp_r0_7 = M2C_FIELD(arg0, s16 *, 0x1EA);
    spCC = temp_r0_7 ^ 0x80000000;
    M2C_FIELD(arg0, s16 *, 0x1EA) = (s16) -(((f32) temp_r0_7 * temp_f4_5) - (f32) temp_r0_7);
    fn_8007DCC8(arg0);
    return fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4U, arg0 + 0x13C);
}
