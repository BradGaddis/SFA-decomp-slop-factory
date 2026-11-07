#include "types.h"

extern "C" {

M2C_UNK fn_8004A6AC(u32);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_803876A8;
extern const f32 lbl_803876AC;
extern const f32 lbl_803876B0;
extern const f32 lbl_803876B4;
extern const f32 lbl_803876B8;
extern const f32 lbl_803876BC;
extern const f32 lbl_803876C0;
extern const f32 lbl_803876C4;
extern s32 fn_80091A44(s32, s32, s32, s32, s32, f32, f32);
extern void fn_8004600C(u32, u32, u32, u32, u32, u32);
extern void fn_800EB088(u32, u32, u32, u32);
extern void fn_80109F40(u32, u32, u32, u32);
extern void fn_801089D4(u32, u32, u32);
extern s32 fn_8001EFBC(u32, u32, u32);
extern void fn_8003FB50(s32, f32, f32);
extern void fn_8012632C(s32, s32);
extern void fn_80115B20(s32, s32);

u32 fn_80044C18(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 temp_r0;
    u16 temp_r0_2;
    u32 temp_r4;
    u32 var_r5;
    u8 temp_r31;
    u8 temp_r30;

    if (!(M2C_FIELD(arg0, u8 *, 0x10D) & 1) || ((u8) M2C_FIELD(arg0, u8 *, 0x260) != 0) || (M2C_FIELD(arg0, s16 *, 0x268) <= 0) || (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x40)) {
        return 0U;
    }
    temp_r31 = M2C_FIELD(arg0, u8 *, 0xE6);
    temp_r30 = M2C_FIELD(arg1, u8 *, 0x2A);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x101) == 2) {
        if (((s32) temp_r30 == (s32) temp_r31) || ((s32) temp_r30 == 7)) {
            var_r5 = 0;
        } else {
            var_r5 = fn_8001EFBC(arg1, (u32) temp_r31, arg2);
        }
        goto block_16;
    }
    if ((s32) temp_r30 == (s32) temp_r31) {
        return 0U;
    }
    if (((s32) temp_r31 == 7) || ((s32) temp_r30 == 7)) {
        var_r5 = 0;
    } else {
        var_r5 = fn_8001EFBC(arg1, (u32) temp_r31, arg2);
    }
block_16:
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) && ((s32) arg3 == 2)) {
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x262);
        if (temp_r0 >= (s32) var_r5) {
            var_r5 = 0;
        } else {
            var_r5 -= temp_r0;
            M2C_FIELD(arg0, s16 *, 0x262) = (s16) (temp_r0 + var_r5);
        }
    }
    fn_8004600C(arg0, arg3, var_r5, (u32) temp_r30, (u32) M2C_FIELD(arg1, u16 *, 0x28), arg2 + 8);
    if (M2C_FIELD(arg0, s16 *, 0x268) > 0) {
        fn_800EB088(arg2 + 8, (u32) temp_r30, (u32) temp_r31, 0U);
        fn_8004A6AC(arg0);
    } else {
        fn_800EB088(arg2 + 8, (u32) temp_r30, (u32) temp_r31, 2U);
        fn_80109F40(arg2 + 8, (u32) temp_r30, (u32) temp_r31, 2U);
    }
    if ((s32) temp_r31 < 4) {
        temp_r4 = (u32) fn_80091A44((u32) temp_r31, 0x10EU, 0U, 0U, 0U, lbl_803876AC, lbl_803876A8);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x101) == 2) {
            if ((s32) temp_r30 == (s32) temp_r31) {
                fn_8003FB50((s32) temp_r31, lbl_803876B0, lbl_803876B4);
            } else {
                fn_8003FB50((s32) temp_r31, lbl_803876B8, lbl_803876B4);
            }
        } else {
            fn_8003FB50((s32) temp_r31, lbl_803876BC, lbl_803876C0);
        }
        fn_8012632C((s32) temp_r31, 0);
        fn_80115B20((s32) temp_r31, -0xFFFF80);
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            fn_801089D4((u32) temp_r31, (u32) temp_r30, arg0 + 0x80);
        }
        temp_r0_2 = M2C_FIELD(arg1, u16 *, 0x28);
        if ((temp_r0_2 == 0x17) || (temp_r0_2 == 0x20)) {
            M2C_FIELD(arg0, f32 *, 0x270) = (f32) lbl_803876C4;
            M2C_FIELD(arg0, f32 *, 0x27C) = (f32) lbl_803876C4;
            M2C_FIELD(arg0, f32 *, 0x278) = (f32) lbl_803876C4;
            M2C_FIELD(arg0, f32 *, 0x274) = (f32) lbl_803876C4;
        }
    }
    return 1U;
}
}
