#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A65C0;
extern f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F0;
extern const f32 lbl_80387200;
extern f32 lbl_8038725C;

u32 fn_8002C19C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, void *arg_sp0, M2C_UNK arg_sp10) {
    u16 temp_r0_2;
    s32 temp_r0_3;
    u16 temp_r0;
    s16 temp_r3_2;
    u16 temp_r0_4;
    u16 var_r31;
    u16 var_r3;
    u8 temp_r3;
    u8 temp_r4;
    void *temp_r3_3;

    u8 *sp;
    u32 saved_reg_r28;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x30 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    M2C_FIELD(sp, s32 *, -0x10) = (s32) saved_reg_r28;
    var_r3 = M2C_FIELD(arg0, u16 *, 0xEA);
    if (var_r3 == 0) {
        return 0U;
    }
    if (M2C_FIELD(arg0, f32 *, 0x2D8) > lbl_803871EC) {
        return 0U;
    }
    if ((s32) arg3 != 0) {

    } else {
        /* add `extern f32 fn_8001EF00(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8001EF00(arg1, (u32) M2C_FIELD(arg0, u8 *, 0xE6), arg2, arg3, ((s32)0));
    }
    var_r31 = var_r3;
    if ((s32) var_r3 <= 0) {
        return 0U;
    }
    if (fn_8001E258() != 0) {
        var_r31 = M2C_FIELD(arg0, u16 *, 0xEA);
    }
    temp_r0 = M2C_FIELD(arg1, u16 *, 0x28);
    if ((temp_r0 == 0x17) || (temp_r0 == 0x20)) {
        M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) lbl_803871F0;
    }
    fn_80115B20((s32) M2C_FIELD(arg0, u8 *, 0xE6), -0xFFFF80, ((s32)0), ((s32)0));
    temp_r3 = M2C_FIELD(arg0, u8 *, 0xE6);
    if (temp_r3 < 4U) {
        fn_80091A44((u32) temp_r3, 0xCU, 0U, 0U, 0U, lbl_80387200, lbl_803871EC, ((s32)0), ((s32)0));
    }
    fn_800213AC((s32) M2C_FIELD(arg0, u8 *, 0xE6), 0, (s32) M2C_FIELD(arg1, u8 *, 0x2A), (s32) M2C_FIELD(arg1, u16 *, 0x28));
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        fn_801089D4((s32) M2C_FIELD(arg0, u8 *, 0xE6), (s32) M2C_FIELD(arg1, u8 *, 0x2A));
    }
    fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), (u32) M2C_FIELD(arg0, u8 *, 0xE6), 0U);
    temp_r0_2 = M2C_FIELD(arg0, u16 *, 0xEA);
    if ((s32) temp_r0_2 <= (s32) var_r31) {
        M2C_FIELD(arg0, u16 *, 0xEA) = 0U;
        fn_800213AC((s32) M2C_FIELD(arg0, u8 *, 0xE6), 3, (s32) M2C_FIELD(arg1, u8 *, 0x2A), (s32) M2C_FIELD(arg1, u16 *, 0x28));
        temp_r4 = M2C_FIELD(arg1, u8 *, 0x2A);
        if (temp_r4 < 4U) {
            fn_800EB088(arg2 + 8, (u32) temp_r4, (u32) M2C_FIELD(arg0, u8 *, 0xE6), 3U);
            fn_80109F40(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), (u32) M2C_FIELD(arg0, u8 *, 0xE6));
        }
    } else {
        M2C_FIELD(arg0, u16 *, 0xEA) = (u16) (temp_r0_2 - var_r31);
    }
    M2C_FIELD(arg0, u16 *, 0xE2) = (u16) (M2C_FIELD(arg0, u16 *, 0xE2) + var_r31);
    if ((s32) var_r31 > 0xC8) {
        M2C_FIELD(arg0, u8 *, 0x30C) = 2U;
    } else if (((s32) var_r31 > 0x64) && ((s8) M2C_FIELD(arg0, u8 *, 0x30C) < 1)) {
        M2C_FIELD(arg0, u8 *, 0x30C) = 1U;
    } else if ((s8) M2C_FIELD(arg0, u8 *, 0x30C) < 0) {
        M2C_FIELD(arg0, u8 *, 0x30C) = 0U;
    }
    if (fn_8001E258() == 0) {
        temp_r3_2 = M2C_FIELD(arg0, s16 *, 0xDE);
        temp_r0_3 = (s32) var_r31 / 8;
        if (temp_r3_2 <= temp_r0_3) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x154) != 0) {
                M2C_FIELD(arg0, s16 *, 0xDE) = 1;
            } else {
                M2C_FIELD(arg0, s16 *, 0xDE) = 0;
            }
        } else {
            M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (temp_r3_2 - temp_r0_3);
        }
    }
    temp_r0_4 = M2C_FIELD(arg1, u16 *, 0x28);
    if (temp_r0_4 == 0x64) {
        fn_8015E8A8(&arg_sp10, arg0 + 0x80, &lbl_802A65C0);
        fn_8015E904(&arg_sp10, &arg_sp10);
        fn_8015E8DC(&arg_sp10, &arg_sp10, ((s32)0));
        temp_r3_3 = (void *) (arg0 + 0x20C);
        fn_8015E874(temp_r3_3, temp_r3_3, &arg_sp10);
    } else if (temp_r0_4 == 0x63) {
        M2C_FIELD(arg0, s32 *, 0x34) = 2;
        M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) lbl_803871EC;
        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) lbl_803871EC;
        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_803871EC;
        if (fn_800203E4(1) != 0) {
            M2C_FIELD(arg0, s32 *, 0x2FC) = 0x10000;
        } else {
            M2C_FIELD(arg0, s32 *, 0x2FC) = 0xFFFF0000;
        }
        M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) lbl_803871F0;
    } else if (temp_r0_4 == 0x45) {
        M2C_FIELD(arg0, f32 *, 0x210) = (f32) (lbl_8038725C * lbl_80385B08);
        M2C_FIELD(arg0, s32 *, 0x34) = 2;
        M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) lbl_803871EC;
        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) lbl_803871EC;
        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) lbl_803871EC;
        if (fn_800203E4(1) != 0) {
            M2C_FIELD(arg0, s32 *, 0x2FC) = 0x10000;
        } else {
            M2C_FIELD(arg0, s32 *, 0x2FC) = 0xFFFF0000;
        }
    }
    return 0U;
}
