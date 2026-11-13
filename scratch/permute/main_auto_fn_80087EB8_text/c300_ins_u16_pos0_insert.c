#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022C6D0;
__declspec(section ".data") extern M2C_UNK lbl_8022C6DC;
extern const f32 lbl_8038839C;
extern const f32 lbl_803883A8;
extern const f64 lbl_803883B0;
extern const f32 lbl_803883D4;
extern const f32 lbl_803883D8;
extern const f32 lbl_803883EC;
extern const f32 lbl_803883F0;
extern const f32 lbl_803883F4;
extern const f32 lbl_803883F8;
extern const f32 lbl_803883FC;

void fn_80087EB8(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u16 s0;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f31;
    f64 var_f0;
    s16 temp_r3_2;
    s32 temp_cr0_eq;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;

    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 == 0) {
        goto block_5;
    }
    temp_f4 = M2C_FIELD(temp_r3, f32 *, 0x140) - M2C_FIELD(arg0, f32 *, 0x40);
    temp_f3 = M2C_FIELD(temp_r3, f32 *, 0x13C) - M2C_FIELD(arg0, f32 *, 0x3C);
    temp_f2 = M2C_FIELD(temp_r3, f32 *, 0x144) - M2C_FIELD(arg0, f32 *, 0x44);
    temp_f2_2 = (temp_f2 * temp_f2) + ((temp_f3 * temp_f3) + (temp_f4 * temp_f4));
    if (lbl_8038839C != temp_f2_2) {
        goto block_3;
    }
    var_f0 = lbl_803883B0;
    goto block_4;
block_3:
    var_f0 = (f64) temp_f2_2 * __frsqrte(temp_f2_2);
block_4:
    var_f31 = (f32) var_f0;
    goto block_6;
block_5:
    var_f31 = lbl_803883F0;
block_6:
    temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x52);
    if (temp_r3_2 == 3) {
        goto block_33;
    }
    if (temp_r3_2 >= 3) {
        goto block_12;
    }
    if (temp_r3_2 == 1) {
        goto block_33;
    }
    if (temp_r3_2 >= 1) {
        goto block_51;
    }
    if (temp_r3_2 >= 0) {
        goto block_15;
    }
    goto block_59;
block_12:
    if (temp_r3_2 == 5) {
        goto block_55;
    }
    if (temp_r3_2 >= 5) {
        goto block_59;
    }
    goto block_51;
block_15:
    M2C_FIELD(arg0, s16 *, 0x54) = 0;
    var_f1 = lbl_803883F4;
    temp_f0 = lbl_803883D8 * M2C_FIELD(arg0, f32 *, 0x7C);
    if (!(var_f1 > temp_f0)) {
        goto block_17;
    }
    var_f1 = temp_f0;
block_17:
    temp_r3_3 = fn_80086940(arg0, var_f1, lbl_803883D8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_cr0_eq = temp_r3_3 == 0;
    if (temp_cr0_eq != 0) {
        goto block_22;
    }
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (temp_r3_3 + 0x80);
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) M2C_FIELD(&lbl_8022C6D0, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(&lbl_8022C6D0, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(&lbl_8022C6D0, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) lbl_803883EC;
    M2C_FIELD(arg0, s16 *, 0x54) = 2;
    M2C_FIELD(arg0, s8 *, 0x109) = 1;
    M2C_FIELD(arg0, u32 *, 0x80) = 0U;
    M2C_FIELD(arg0, u32 *, 0x84) = -1U;
    if (temp_cr0_eq != 0) {
        goto block_21;
    }
    if ((u32) (M2C_FIELD(temp_r3_3, M2C_UNK *, 0) + 0x10000) == 0xFFFF) {
        goto block_21;
    }
    M2C_FIELD(arg0, u32 *, 0x80) = temp_r3_3;
    M2C_FIELD(arg0, u8 ***, 0x84) = (unsigned char **) ((u32) M2C_FIELD(temp_r3_3, M2C_UNK *, 0));
block_21:
    M2C_FIELD(arg0, s16 *, 0x52) = 1;
    goto block_29;
block_22:
    if (temp_r3 == 0) {
        goto block_29;
    }
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FE) == 0) {
        goto block_29;
    }
    if (!(var_f31 < lbl_803883F8)) {
        goto block_29;
    }
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (temp_r3 + 0x13C);
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) lbl_803883FC;
    M2C_FIELD(arg0, s16 *, 0x54) = 2;
    M2C_FIELD(arg0, s8 *, 0x109) = 0;
    M2C_FIELD(arg0, u32 *, 0x80) = 0U;
    M2C_FIELD(arg0, u32 *, 0x84) = -1U;
    if (temp_r3 == 0) {
        goto block_28;
    }
    if ((u32) (M2C_FIELD(temp_r3, u32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_28;
    }
    M2C_FIELD(arg0, u32 *, 0x80) = temp_r3;
    M2C_FIELD(arg0, u32 *, 0x84) = (u32) M2C_FIELD(temp_r3, u32 *, 0);
block_28:
    M2C_FIELD(arg0, s16 *, 0x52) = 3;
block_29:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x10B) == 0) {
        goto block_59;
    }
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (arg0 + 0x70);
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) (lbl_803883D4 * M2C_FIELD(arg0, f32 *, 0x7C));
    M2C_FIELD(arg0, s16 *, 0x54) = 2;
    M2C_FIELD(arg0, s8 *, 0x109) = 0;
    M2C_FIELD(arg0, u32 *, 0x80) = 0U;
    M2C_FIELD(arg0, u32 *, 0x84) = -1U;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x52) != 1) {
        goto block_32;
    }
    M2C_FIELD(arg0, s16 *, 0x52) = 2;
    goto block_59;
block_32:
    M2C_FIELD(arg0, s16 *, 0x52) = 4;
    goto block_59;
block_33:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x10A) == 0) {
        goto block_37;
    }
    if (temp_r3_2 != 1) {
        goto block_37;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA6) != 0) {
        goto block_37;
    }
    M2C_FIELD(arg0, s16 *, 0x52) = 0;
block_37:
    temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x80);
    if (temp_r3_4 == 0) {
        goto block_39;
    }
    if ((u32) M2C_FIELD(temp_r3_4, M2C_UNK *, 0) == (u32) M2C_FIELD(arg0, u8 ***, 0x84)) {
        goto block_40;
    }
block_39:
    M2C_FIELD(arg0, s16 *, 0x52) = 0;
block_40:
    if (fn_80015AFC(0) >= 8) {
        goto block_42;
    }
    M2C_FIELD(arg0, s16 *, 0x52) = 0;
block_42:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x10B) == 0) {
        goto block_46;
    }
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (arg0 + 0x70);
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) (lbl_803883D4 * M2C_FIELD(arg0, f32 *, 0x7C));
    M2C_FIELD(arg0, s16 *, 0x54) = 2;
    M2C_FIELD(arg0, s8 *, 0x109) = 0;
    M2C_FIELD(arg0, u32 *, 0x80) = 0U;
    M2C_FIELD(arg0, u32 *, 0x84) = -1U;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x52) != 1) {
        goto block_45;
    }
    M2C_FIELD(arg0, s16 *, 0x52) = 2;
    goto block_46;
block_45:
    M2C_FIELD(arg0, s16 *, 0x52) = 4;
block_46:
    if (!(var_f31 < lbl_803883FC)) {
        goto block_59;
    }
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (temp_r3 + 0x13C);
    M2C_FIELD(arg0, f32 *, 0x8C) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x90) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x94) = (f32) M2C_FIELD(&lbl_8022C6DC, f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x98) = (f32) lbl_803883FC;
    M2C_FIELD(arg0, s16 *, 0x54) = 4;
    M2C_FIELD(arg0, s8 *, 0x109) = 0;
    M2C_FIELD(arg0, u32 *, 0x80) = 0U;
    M2C_FIELD(arg0, u32 *, 0x84) = -1U;
    if (temp_r3 == 0) {
        goto block_50;
    }
    if ((u32) (M2C_FIELD(temp_r3, u32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_50;
    }
    M2C_FIELD(arg0, u32 *, 0x80) = temp_r3;
    M2C_FIELD(arg0, u32 *, 0x84) = (u32) M2C_FIELD(temp_r3, u32 *, 0);
block_50:
    M2C_FIELD(arg0, s16 *, 0x52) = 5;
    goto block_59;
block_51:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x10A) == 0) {
        goto block_53;
    }
    M2C_FIELD(arg0, s16 *, 0x52) = 0;
block_53:
    if (fn_80015AFC(0) >= 4) {
        goto block_59;
    }
    M2C_FIELD(arg0, s16 *, 0x52) = 0;
    goto block_59;
block_55:
    if (temp_r3 == 0) {
        goto block_58;
    }
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x1FE) == 0) {
        goto block_58;
    }
    if (var_f31 < lbl_803883A8) {
        goto block_59;
    }
block_58:
    M2C_FIELD(arg0, s16 *, 0x52) = 0;
block_59:
    fn_80087A8C((void *) arg0);
    return;
}
