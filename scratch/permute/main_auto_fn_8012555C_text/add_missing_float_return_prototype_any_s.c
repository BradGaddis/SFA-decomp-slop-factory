#include "types.h"

M2C_UNK fn_80106FBC(M2C_UNK *);                     /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;
extern const f32 lbl_8038A870;
extern const f32 lbl_8038A874;
extern f64 lbl_8038A888;
extern const f32 lbl_8038A890;
extern const f32 lbl_8038A894;
extern const f32 lbl_8038A898;
extern const f64 lbl_8038A8A0;
extern const f32 lbl_8038A8A8;

u32 fn_8012555C(u32 arg0, u32 arg1) {
    M2C_UNK sp30;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    M2C_UNK sp10;
    f32 temp_f4;
    s16 var_r3;
    u32 *temp_r3;
    u32 *temp_r3_2;
    u32 *temp_r4;

    u32 sp9C;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), s32 *, -4) = (s32) saved_reg_r31;
    temp_r3 = M2C_FIELD(arg0, u32 **, 0x100);
    if (temp_r3 == NULL) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            fn_80022CFC(arg0 + 0x80, (s32) (u8) M2C_FIELD(arg0, s16 *, 0x108));
            M2C_FIELD(arg0, u32 **, 0x100) = (u32 *) ((s32)0);
            temp_r3_2 = M2C_FIELD(arg0, u32 **, 0x100);
            if (temp_r3_2 == NULL) {
                return fn_8003CFD0((u32) &lbl_802B2900, arg0);
            }
            M2C_FIELD(arg0, u32 *, 0x104) = (u32) M2C_FIELD(temp_r3_2, u32 *, 0);
            fn_800D335C((u32) &sp10, 0U, 0U, 0x43U, arg0 + 0x80, 0U, 0U, 1U, lbl_8038A870);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
            M2C_FIELD(arg0, s8 *, 0x110) = 0;
            goto block_11;
        }
        fn_8001DA20(0U, (u32) &sp20);
        temp_f4 = sp28;
        sp20 -= M2C_FIELD(arg0, f32 *, 0x80);
        sp24 -= M2C_FIELD(arg0, f32 *, 0x84);
        sp28 = temp_f4 - M2C_FIELD(arg0, f32 *, 0x88);
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) ((lbl_8038A898 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s32 *, 0x94));
        ((s32)0);
        if (fabs(M2C_BITWISE(f32, fn_8015ECE4((f32) lbl_8038A888, lbl_80385B08, lbl_8038A898, temp_f4))) == (f32) lbl_8038A8A0) {
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
            M2C_FIELD(arg0, s8 *, 0x110) = 1;
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) ((lbl_8038A8A8 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x10C));
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x10C) == lbl_8038A890) {
                M2C_FIELD(arg0, f32 *, 0x10C) = (f32) lbl_8038A874;
            }
        } else {
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
            M2C_FIELD(arg0, s8 *, 0x110) = 0;
            M2C_FIELD(arg0, f32 *, 0x10C) = (f32) lbl_8038A874;
        }
        goto block_11;
    }
    if ((u32) *temp_r3 != (u32) M2C_FIELD(arg0, u32 *, 0x104)) {
        return fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
block_11:
    fn_80106FBC(&sp30);
    var_r3 = M2C_FIELD(arg0, s16 *, 0x10A);
    if ((s32) (sp9C - var_r3) > 4) {
        temp_r4 = M2C_FIELD(arg0, u32 **, 0x100);
        if ((temp_r4 != NULL) && ((u32) M2C_FIELD(temp_r4, u32 *, 0) == (u32) M2C_FIELD(arg0, u32 *, 0x104))) {
            M2C_FIELD(temp_r4, f32 *, 0x15C) = (f32) lbl_8038A894;
        }
        /* add `extern f32 fn_8003CFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
        var_r3 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
    return (u32) var_r3;
}
