#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6DC;
extern f32 lbl_8038A6E0;
extern f32 lbl_8038A74C;
extern const f32 lbl_8038A790;
extern const f32 lbl_8038A794;

u32 fn_8011E9A4(u32 arg0) {
    u8 sp_frame[16] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    s32 var_r3;
    s32 var_r3_2;
    u32 *temp_r4;
    u8 temp_r0;
    u8 temp_r3;

    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x110) != (u32) temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x114) != (u32) *temp_r4)) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x10D) != 0) {
        var_r3_2 = M2C_FIELD(arg0, s32 *, 0x34);
        if (var_r3_2 >= 0) {
            var_r3_2 = fn_800679D4((u32) var_r3_2);
        }
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
        arg_sp30 = M2C_FIELD(arg0, f32 *, 0x80);
        arg_sp34 = M2C_FIELD(arg0, f32 *, 0x84);
        arg_sp38 = M2C_FIELD(arg0, f32 *, 0x88);
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x10C);
        if ((s8) temp_r0 != 1) {
            if ((s8) temp_r0 < 3) {
                if ((s8) temp_r0 < 0) {
                    goto block_19;
                }
                if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                    fn_800969D0(0x15U, (u32) &arg_sp30);
                    arg_sp34 += lbl_8038A74C;
                    fn_8009145C(0x46U, (u32) &arg_sp30, 0U, 0U, lbl_8038A6DC, lbl_8038A6D8);
                    fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x18U, (u32) &arg_sp30, 0U, 0U, 1U, lbl_8038A790);
                    return fn_8003CFD0((u32) &lbl_802B2900, arg0);
                }
                /* Duplicate return node #25. Try simplifying control flow for better match */
                return (u32) var_r3_2;
            }
            if ((s8) temp_r0 < 3) {
                arg_sp30 = M2C_FIELD(arg0, f32 *, 0x70);
                arg_sp34 = M2C_FIELD(arg0, f32 *, 0x74);
                arg_sp38 = M2C_FIELD(arg0, f32 *, 0x78);
            }
            goto block_19;
        }
block_19:
        if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            temp_r3 = M2C_FIELD(arg0, u8 *, 0x10E);
            if ((s8) temp_r3 >= 0) {
                arg_sp20 = arg_sp30;
                arg_sp24 = arg_sp34;
                arg_sp28 = arg_sp38;
                if ((s8) temp_r3 != 0x18) {
                    arg_sp24 = arg_sp34 + lbl_8038A6E0;
                }
                fn_80121A08((s32) &arg_sp20, (s32) M2C_FIELD(arg0, u8 *, 0x10E));
            }
            fn_800969D0(0x14U, (u32) &arg_sp30);
            arg_sp34 += lbl_8038A794;
            fn_8009145C(0x46U, (u32) &arg_sp30, 0U, 0U, lbl_8038A6DC, lbl_8038A6D8);
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) &arg_sp30, 0U, 0U, 1U, lbl_8038A74C);
            /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
            var_r3_2 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
        }
        return (u32) var_r3_2;
    }
    var_r3 = M2C_FIELD(arg0, s32 *, 0x34);
    if (var_r3 >= 0) {
        var_r3 = fn_80067A14((u32) var_r3);
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    return (u32) var_r3;
}
