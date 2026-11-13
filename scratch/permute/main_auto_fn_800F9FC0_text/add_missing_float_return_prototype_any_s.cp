#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern f32 lbl_80385AF8;
extern const f32 lbl_80389BE4;
extern const f32 lbl_80389BF0;
extern const f32 lbl_80389BF4;
extern const f32 lbl_80389C00;
extern const f32 lbl_80389C04;
extern const f32 lbl_80389C08;
extern const f32 lbl_80389C0C;
extern const f32 lbl_80389C10;

extern M2C_UNK fn_8015E8A8(...);
extern M2C_UNK fn_80108DA4(...);
extern M2C_UNK fn_80108CD8(...);
extern M2C_UNK fn_8015ECE4(...);
u32 fn_800F9FC0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp48;
    f32 sp38;
    f32 sp34;
    f32 sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp10;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f14;
    f32 temp_f17;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f4_4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f5_4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f15;
    f32 var_f16;
    f32 var_f18;
    f32 var_f19;
    f32 var_f20;
    f32 var_f21;
    f32 var_f22;
    f32 var_f23;
    f32 var_f24;
    f32 var_f25;
    f32 var_f26;
    f32 var_f27;
    f32 var_f28;
    f32 var_f29;
    u32 temp_r30;
    u32 temp_r3_2;
    u32 var_r28;
    u32 var_r27;
    void *temp_r3;
    void *temp_r3_3;

    u32 saved_reg_f23;
    u32 saved_reg_f24;
    u32 saved_reg_f25;
    u32 saved_reg_f26;
    u32 saved_reg_f27;
    u32 saved_reg_f28;
    u32 saved_reg_f29;
    u32 saved_reg_f30;
    u32 saved_reg_f31;
    u32 saved_reg_f14;
    u32 saved_reg_f15;
    u32 saved_reg_f16;
    u32 saved_reg_f17;
    u32 saved_reg_f18;
    u32 saved_reg_f19;
    u32 saved_reg_f20;
    u32 saved_reg_f21;
    u32 saved_reg_f22;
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
    M2C_FIELD(((u8 *)0), f64 *, -0xD0) = (f64) saved_reg_f19;
    M2C_FIELD(((u8 *)0), f64 *, -0xE0) = (f64) saved_reg_f18;
    M2C_FIELD(((u8 *)0), f64 *, -0xF0) = (f64) saved_reg_f17;
    M2C_FIELD(((u8 *)0), f64 *, -0x100) = (f64) saved_reg_f16;
    M2C_FIELD(((u8 *)0), f64 *, -0x110) = (f64) saved_reg_f15;
    M2C_FIELD(((u8 *)0), f64 *, -0x120) = (f64) saved_reg_f14;
    var_f16 = lbl_80389BE4;
    *((s32 *) &sp48) = farg0;
  var_r28 = 0;
   var_r27 = 0U;
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x10) {
        return 0U;
    }
    if (var_f16 == farg0) {
        return 0U;
    }
    if (arg3 & 2) {
        sp48 = (lbl_80389BF0 * farg0) / (lbl_80389BF4 * lbl_80385AF8);
    }
    sp48 *= (f32) arg4;
    temp_r3 = (void *) (fn_80108CD8(arg0, M2C_FIELD(arg1, M2C_UNK *, 0)));
    temp_f6 = M2C_FIELD(arg2, M2C_UNK *, 0);
    temp_f2 = temp_f6 * temp_f6;
    temp_f5 = lbl_80389C00 - temp_f6;
    var_f26 = M2C_FIELD(temp_r3, f32 *, 0xC);
    var_f25 = M2C_FIELD(temp_r3, f32 *, 0x10);
    var_f24 = M2C_FIELD(temp_r3, f32 *, 0x14);
    temp_f4 = temp_f5 * temp_f5;
    var_f29 = M2C_FIELD(temp_r3, f32 *, 0);
    var_f28 = M2C_FIELD(temp_r3, f32 *, 4);
    var_f27 = M2C_FIELD(temp_r3, f32 *, 8);
    temp_f3 = temp_f2 * temp_f6;
    var_f23 = M2C_FIELD(temp_r3, f32 *, 0x18);
    temp_f4_2 = temp_f4 * temp_f5;
    var_f22 = M2C_FIELD(temp_r3, f32 *, 0x1C);
    temp_f5_2 = lbl_80389C04 * temp_f5 * temp_f2;
    var_f21 = M2C_FIELD(temp_r3, f32 *, 0x20);
    temp_f0 = lbl_80389C04 * temp_f4 * temp_f6;
    var_f20 = M2C_FIELD(temp_r3, f32 *, 0x24);
    var_f19 = M2C_FIELD(temp_r3, f32 *, 0x28);
    var_f18 = M2C_FIELD(temp_r3, f32 *, 0x2C);
    sp30 = (temp_f3 * var_f20) + ((var_f23 * temp_f5_2) + ((temp_f4_2 * var_f29) + (var_f26 * temp_f0)));
    sp34 = (temp_f3 * var_f19) + ((var_f22 * temp_f5_2) + ((temp_f4_2 * var_f28) + (var_f25 * temp_f0)));
    sp38 = (temp_f3 * var_f18) + ((var_f21 * temp_f5_2) + ((temp_f4_2 * var_f27) + (var_f24 * temp_f0)));
    *((s32 *) &var_f15) = lbl_80389C08;
    /* add `extern f32 fn_80108DA4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r30 = fn_80108DA4(arg0);
    temp_f30 = lbl_80389C00;
    temp_f31 = lbl_80389C04;
loop_20:
    if (var_r27 == 0U) {
loop_13:
        temp_f17 = M2C_FIELD(arg2, M2C_UNK *, 0);
        if (temp_f17 < temp_f30) {
            temp_f14 = var_f16;
            M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) (M2C_FIELD(arg2, M2C_UNK *, 0) + var_f15);
            temp_f6_2 = M2C_FIELD(arg2, M2C_UNK *, 0);
            temp_f5_3 = temp_f30 - temp_f6_2;
            temp_f2_2 = temp_f6_2 * temp_f6_2;
            temp_f4_3 = temp_f5_3 * temp_f5_3;
            temp_f3_2 = temp_f2_2 * temp_f6_2;
            temp_f4_4 = temp_f4_3 * temp_f5_3;
            temp_f5_4 = temp_f31 * temp_f5_3 * temp_f2_2;
            temp_f0_2 = temp_f31 * temp_f4_3 * temp_f6_2;
            temp_f2_3 = (temp_f3_2 * var_f20) + ((var_f23 * temp_f5_4) + ((temp_f4_4 * var_f29) + (var_f26 * temp_f0_2)));
            temp_f1 = (temp_f3_2 * var_f19) + ((var_f22 * temp_f5_4) + ((temp_f4_4 * var_f28) + (var_f25 * temp_f0_2)));
            sp20 = temp_f2_3;
            sp24 = temp_f1;
            sp28 = (temp_f3_2 * var_f18) + ((var_f21 * temp_f5_4) + ((temp_f4_4 * var_f27) + (var_f24 * temp_f0_2)));
            var_f16 += M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(temp_f1, temp_f2_3, temp_f3_2, temp_f4_4)), ((s32)0), ((s32)0), ((s32)0)));
            ((s32)0);
            if (var_f16 == sp48) {
                if (lbl_80389C0C == var_f15) {
                    var_r27 = 1U;
                } else {
                    var_f16 = temp_f14;
                    M2C_FIELD(arg2, M2C_UNK *, 0) = temp_f17;
                    var_f15 *= lbl_80389C10;
                    goto block_12;
                }
            } else {
block_12:
                sp30 = sp20;
                sp34 = sp24;
                sp38 = sp28;
                goto loop_13;
            }
        }
        if (var_r27 == 0U) {
            M2C_FIELD(arg1, M2C_UNK *, 0) = (u32) (M2C_FIELD(arg1, M2C_UNK *, 0) + 1);
            M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_80389BE4;
            temp_r3_2 = M2C_FIELD(arg1, M2C_UNK *, 0);
            if ((s32) temp_r3_2 >= (s32) temp_r30) {
                if ((s32) (arg3 & 1) != 0) {
                    M2C_FIELD(arg1, M2C_UNK *, 0) = 0U;
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_80389BE4;
                } else {
                    M2C_FIELD(arg1, M2C_UNK *, 0) = (u32) (temp_r3_2 - 1);
                    var_r27 = 1U;
                    var_r28 = 1;
                    M2C_FIELD(arg2, M2C_UNK *, 0) = (f32) lbl_80389C00;
                }
            }
            temp_r3_3 = (void *) (fn_80108CD8(arg0, M2C_FIELD(arg1, M2C_UNK *, 0)));
            var_f29 = M2C_FIELD(temp_r3_3, f32 *, 0);
            var_f28 = M2C_FIELD(temp_r3_3, f32 *, 4);
            var_f27 = M2C_FIELD(temp_r3_3, f32 *, 8);
            var_f26 = M2C_FIELD(temp_r3_3, f32 *, 0xC);
            var_f25 = M2C_FIELD(temp_r3_3, f32 *, 0x10);
            var_f24 = M2C_FIELD(temp_r3_3, f32 *, 0x14);
            var_f23 = M2C_FIELD(temp_r3_3, f32 *, 0x18);
            var_f22 = M2C_FIELD(temp_r3_3, f32 *, 0x1C);
            var_f21 = M2C_FIELD(temp_r3_3, f32 *, 0x20);
            var_f20 = M2C_FIELD(temp_r3_3, f32 *, 0x24);
            var_f19 = M2C_FIELD(temp_r3_3, f32 *, 0x28);
            var_f18 = M2C_FIELD(temp_r3_3, f32 *, 0x2C);
        }
        goto loop_20;
    }
    return var_r28;
}
