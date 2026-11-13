#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223B40;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A6500;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern const f32 lbl_80386FC8;
extern const f32 lbl_80386FD0;
extern const f32 lbl_80386FF8;
extern const f32 lbl_8038700C;
extern const f32 lbl_80387010;
extern f32 lbl_80387014;
extern const f32 lbl_80387020;
extern const f32 lbl_8038702C;
extern f32 lbl_80387048;
extern f32 lbl_8038704C;
extern f32 lbl_80387050;
extern const f32 lbl_80387054;

u32 fn_80023498(u32 arg0, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28) {
    u8 temp_r3;
    f32 temp_f1;
    f32 var_f1;
    s16 temp_r4;
    M2C_UNK *var_r3;
    u8 temp_r3_2;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x50 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    var_f1 = lbl_80387020 * (lbl_80385B08 * lbl_80387014);
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) + (s32) (var_f1 / lbl_80387010));
    M2C_FIELD(arg0, s32 *, 0x90) = 0;
    if ((s16) M2C_FIELD(arg0, s16 *, 0x16C) > 0) {
        if ((u16) M2C_FIELD(arg0, u16 *, 0x168) == 0x12) {
            var_f1 = M2C_BITWISE(f32, fn_80026670(M2C_FIELD(arg0, u32 *, 0x10), arg0 + 0x80, 0x17U, (u32) M2C_FIELD(arg0, u8 *, 0x170)));
        }
        M2C_FIELD(arg0, u8 *, 0x172) = 1U;
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x172);
    if ((s8) temp_r3 != 0) {
        if ((s8) temp_r3 == 1) {
            fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x46U, arg0 + 0x80, 0U, 0U, 1U, lbl_80386FC8);
        } else {
            fn_8002201C(M2C_FIELD(arg0, u32 *, 0x178), arg0, var_f1, ((s32)0));
        }
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) (M2C_FIELD(arg0, f32 *, 0x15C) - lbl_80385B08);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x15C);
    if (temp_f1 < lbl_8038700C) {
        ((s32)0);
        if (temp_f1 == lbl_80386FD0) {
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x46U, arg0 + 0x80, 0U, 0U, 1U, lbl_80386FC8);
            return fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x174);
        if ((s8) temp_r3_2 <= 0) {
            M2C_FIELD(arg0, u8 *, 0x174) = (u8) (s32) (lbl_80387048 + temp_f1);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
        } else {
            M2C_FIELD(arg0, u8 *, 0x174) = (u8) (temp_r3_2 - 1);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 1);
        }
        goto block_15;
    }
block_15:
    if ((s8) M2C_FIELD(arg0, u8 *, 0x175) != 0) {
        fn_8015E8DC(&arg_sp20, arg0 + 0x150, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0xE0) = (f32) (M2C_FIELD(arg0, f32 *, 0xE0) + arg_sp20);
        M2C_FIELD(arg0, f32 *, 0xE4) = (f32) (M2C_FIELD(arg0, f32 *, 0xE4) + arg_sp24);
        M2C_FIELD(arg0, f32 *, 0xE8) = (f32) (M2C_FIELD(arg0, f32 *, 0xE8) + arg_sp28);
        if (fn_800312A0(arg0 + 0x130, arg0 + 0xE0, arg0 + 0x150, arg0, lbl_8038702C, arg_sp24) != 0) {
            M2C_FIELD(arg0, f32 *, 0x154) = (f32) lbl_80386FD0;
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0x130) == 0U) {
            M2C_FIELD(arg0, u8 *, 0x175) = 0U;
        }
    }
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0xE0);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0xE4);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0xE8);
    if ((u8) M2C_FIELD(((u8 *)&lbl_80223B40 + (M2C_FIELD(arg0, u16 *, 0x168) * 0xE)), u8 *, 6) != 0) {
        M2C_FIELD(arg0, s32 *, 0x164) = (s32) ((lbl_8038704C * ((lbl_80387050 * lbl_80385B08) / lbl_80387054)) + (f32) M2C_FIELD(arg0, s32 *, 0x164));
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + ((fn_8015F068(M2C_FIELD(arg0, s32 *, 0x164)) * lbl_80386FF8) + M2C_FIELD(arg0, f32 *, 0x160)));
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0x168) == 0x1D) {
        fn_800FE83C(0x8000, 0x19, ((s32)0), ((s32)0), ((s32)0));
    }
    var_r3 = &lbl_802A2B60;
    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
        temp_r4 = M2C_FIELD(arg0, s16 *, 0x16A);
        if ((temp_r4 >= 0) && (temp_r4 < 0x80)) {
            var_r3 = &lbl_802A6500;
            *((u8 *)&lbl_802A6500 + temp_r4) = 0x14;
        }
    }
    return (u32) var_r3;
}
