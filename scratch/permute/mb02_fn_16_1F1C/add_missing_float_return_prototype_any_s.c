#include "types.h"

M2C_UNK fn_800C25B8(M2C_UNK);                       /* extern */
extern M2C_UNK fn_8001EEC0(M2C_UNK);
extern M2C_UNK fn_800D335C(...);
extern M2C_UNK fn_800D2EF8(...);
extern M2C_UNK fn_800EB088(...);
extern M2C_UNK fn_8009145C(u32, void *, u32, u32, f32, f32);
__declspec(section ".data") extern f32 lbl_16_rodata_23C;
__declspec(section ".data") extern f32 lbl_16_rodata_244;
__declspec(section ".data") extern const f32 lbl_16_rodata_27C;
__declspec(section ".data") extern f32 lbl_16_rodata_2B4;
extern M2C_UNK lbl_802A3050;

s32 fn_16_1F1C(u8 const *arg0, u8 *arg1, u8 *arg2) {
    s32 sp24;
    s32 sp20[2];
    u8 sp18[12] __attribute__((aligned(8)));
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r3;
    u32 *var_r31;

    var_r31 = M2C_FIELD(arg0, u32 **, 0xEC);
    if ((var_r31 == NULL) || ((u32) *var_r31 != (u32) M2C_FIELD(arg0, u32 *, 0xF0))) {
        var_r31 = NULL;
    }
    if (var_r31 == NULL) {
        return 0;
    }
    /* add `extern f32 fn_8001EEC0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8001EEC0((M2C_UNK)arg1);
    if (temp_r3 < (s16) M2C_FIELD(&lbl_802A3050, s16 *, 0x55E)) {
        M2C_FIELD(arg2, s8 *, 0x20) = 0x1C;
        fn_800C25B8(0x640);
        return 0;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x100) != 0) {
        M2C_FIELD(var_r31, s16 *, 0x37E) = (s16) (M2C_FIELD(var_r31, s16 *, 0x37E) + temp_r3);
        fn_800D335C((u32) &sp18[0], 0U, (u32) arg0, 0xC1U, (u32) (arg0 + 0x70), 0U, 0U, 1U, lbl_16_rodata_27C);
        fn_8009145C(0x5FU, (void *)(arg0 + 0x70), 0U, 0U, lbl_16_rodata_244, lbl_16_rodata_23C);
    } else {
        if (M2C_FIELD(var_r31, f32 *, 0x328) <= lbl_16_rodata_23C) {
            M2C_FIELD(var_r31, s16 *, 0x37C) = (s16) (M2C_FIELD(var_r31, s16 *, 0x37C) + temp_r3);
            sp20[4] = 0;
            sp20[1] = -1;
            fn_800D335C((u32) &sp10, (u32) sp20, (u32) arg0, 0xC1U, 0U, 0U, 0U, 1U, lbl_16_rodata_2B4);
            sp8 = sp20[8];
            spC = sp20[1];
            fn_800D2EF8(&sp8, (s32) (arg0 + 0x40));
            fn_800EB088((u32) (arg2 + 8), (u32) arg1[0x2A], 5U, 0U);
        }
    }
    return 0;
}
