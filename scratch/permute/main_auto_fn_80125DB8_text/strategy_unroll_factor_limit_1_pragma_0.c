#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern const f32 lbl_8038A8B0;
extern const f32 lbl_8038A8B8;
extern const f32 lbl_8038A8C8;
extern const f32 lbl_8038A8CC;
extern const f32 lbl_8038A8D0;
extern const f32 lbl_8038A8D4;
extern const f32 lbl_8038A8D8;
extern const f32 lbl_8038A8DC;
extern const f32 lbl_8038A8E0;

    extern M2C_UNK arg_sp1C;
u32 fn_80125DB8(u32 arg0, void * __restrict arg_sp0, M2C_UNK arg_sp10, s16 arg_sp18, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, M2C_UNK arg_sp30) {
    void *self = arg_sp0;
    u16 s0;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 var_f1;
    u16 temp_r3;
    u16 var_r3;
    u8 temp_r0;
    u32 b0;
    void *temp_r3_2;

    u8 *sp;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x60 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    fn_801243BC(arg0 + 0xE8);
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        M2C_FIELD(arg0, u8 *, 0x16C) = 3U;
    }
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x16C);
    if ((s32) temp_r0 != 1) {
        if ((s32) temp_r0 < 1) {
            if ((s32) temp_r0 < 0) {
            }
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_8038A8CC) {
                M2C_FIELD(arg0, u8 *, 0x16C) = 1U;
            }
        } else {
block_16:
            temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
            if (!(temp_r3 & 0x1000)) {
                M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3 | 0x4000);
            }
        }
    } else {
        fn_8001DA20(0U, (u32) &arg_sp30);
        fn_8015E8A8(&arg_sp30, &arg_sp30, arg0 + 0x80);
        temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        fn_8015E904(arg0 + 0x150, &arg_sp30);
        var_f1 = (M2C_FIELD(arg0, f32 *, 0x118) * M2C_FIELD(arg0, f32 *, 0x158)) + ((M2C_FIELD(arg0, f32 *, 0x110) * M2C_FIELD(arg0, f32 *, 0x150)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x154)));
        if (lbl_8038A8D0 > var_f1) {
            M2C_FIELD(arg0, f32 *, 0x15C) = (f32) -((lbl_8038A8D4 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x15C));
            var_f1 = M2C_FIELD(arg0, f32 *, 0x15C);
            ((s32)0);
            if (var_f1 == lbl_8038A8B0) {
                var_f1 = lbl_8038A8D8;
                M2C_FIELD(arg0, f32 *, 0x15C) = (f32) (var_f1 * lbl_80385B08);
            }
        }
        if ((temp_f31 > lbl_8038A8DC) && (temp_f31 < M2C_BITWISE(f32, fn_80068B94(0U, var_f1)))) {
            temp_f3 = M2C_FIELD(arg0, f32 *, 0x110);
            temp_r3_2 = (void *) (arg0 + 0x110);
            M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((lbl_8038A8E0 * lbl_80385B08 * (M2C_FIELD(arg0, f32 *, 0x150) - temp_f3)) + temp_f3);
            temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x114);
            M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((lbl_8038A8E0 * lbl_80385B08 * (M2C_FIELD(arg0, f32 *, 0x154) - temp_f3_2)) + temp_f3_2);
            temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x118);
            M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((lbl_8038A8E0 * lbl_80385B08 * (M2C_FIELD(arg0, f32 *, 0x158) - temp_f3_3)) + temp_f3_3);
            fn_8015E904(temp_r3_2, temp_r3_2);
        } else {
            M2C_FIELD(arg0, u8 *, 0x16C) = 2U;
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_8038A8B0;
        }
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
        M2C_FIELD(arg0, f32 *, 0x15C) = (f32) ((lbl_8038A8D8 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x15C));
        if (M2C_FIELD(arg0, f32 *, 0x15C) > lbl_8038A8C8) {
            M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_8038A8C8;
        }
        fn_8015E8DC(&arg_sp20, arg0 + 0x110, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp20);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp24);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp28);
        fn_80123F20(arg0 + 0x90, arg0 + 0x110);
        if (fn_80124060((s32) arg0, arg0 + 0x80, 0x3F, ((s32)0)) != 0) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
        }
    }
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    fn_80014E84(arg0 + 0x40, (u32) &arg_sp18, 2U, arg0 + 0x80);
    var_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (var_r3 & ~0xFFFFBFFF) {
        if (var_r3 & ~0xFFFFDFFF) {
            fn_8009145C(0x45U, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_8038A8B8, lbl_8038A8B0);
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x221U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A8B8);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
        }
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return (u32) var_r3;
}
