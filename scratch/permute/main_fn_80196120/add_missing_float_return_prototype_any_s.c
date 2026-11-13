#include "types.h"

extern M2C_UNK fn_801AB594();
M2C_UNK fn_801AB624();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802166F8;
__declspec(section ".data") extern M2C_UNK lbl_803360E8;
extern M2C_UNK (*lbl_80386B68)(s32, void *, u32);
extern s32 lbl_80386B6C;

u32 fn_80196120(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    M2C_UNK *var_r4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r4_8;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    u32 temp_r27;
    u32 temp_r28;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_7;
    u32 b0;
    u8 *temp_r4_6;

    if (arg0 == 0) {
        if (((M2C_UNK (*)(s32, void *, u32)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x110, 0U);
        }
        return 0U;
    }
    if ((s32) arg1 < 0) {
        if (((M2C_UNK (*)(s32, void *, u32)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x128, arg0);
        }
        return 0U;
    }
    if (!arg2) {
        if (((M2C_UNK (*)(s32, void *, u32)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x144, arg0);
        }
        return 0U;
    }
    if ((s32) arg1 == 0) {
        M2C_FIELD(arg0, s32 *, 4) = 1;
        return 0U;
    }
    fn_801AB624();
    var_r4 = &lbl_803360E8;
    var_ctr = 5;
loop_15:
    if (((s32) M2C_FIELD(var_r4, s32 *, 0) == 1) && ((s32) M2C_FIELD(var_r4, s32 *, 4) == 2)) {
        var_r0 = 1;
    } else {
        temp_r4 = (unsigned char *) (var_r4 + 0x28);
        if (((s32) M2C_FIELD(var_r4, s32 *, 0x28) == 1) && ((s32) M2C_FIELD(temp_r4, s32 *, 4) == 2)) {
            var_r0 = 1;
        } else {
            temp_r4_2 = temp_r4 + 0x28;
            if (((s32) M2C_FIELD(temp_r4, s32 *, 0x28) == 1) && ((s32) M2C_FIELD(temp_r4_2, s32 *, 4) == 2)) {
                var_r0 = 1;
            } else {
                temp_r4_3 = temp_r4_2 + 0x28;
                if (((s32) M2C_FIELD(temp_r4_2, s32 *, 0x28) == 1) && ((s32) M2C_FIELD(temp_r4_3, s32 *, 4) == 2)) {
                    var_r0 = 1;
                } else {
                    temp_r4_4 = temp_r4_3 + 0x28;
                    if (((s32) M2C_FIELD(temp_r4_3, s32 *, 0x28) == 1) && ((s32) M2C_FIELD(temp_r4_4, s32 *, 4) == 2)) {
                        var_r0 = 1;
                    } else {
                        temp_r4_5 = temp_r4_4 + 0x28;
                        if (((s32) M2C_FIELD(temp_r4_4, s32 *, 0x28) == 1) && ((s32) M2C_FIELD(temp_r4_5, s32 *, 4) == 2)) {
                            var_r0 = 1;
                        } else {
                            temp_r4_6 = temp_r4_5 + 0x28;
                            if (((s32) M2C_FIELD(temp_r4_5, s32 *, 0x28) == 1) && ((s32) M2C_FIELD(temp_r4_6, s32 *, 4) == 2)) {
                                var_r0 = 1;
                            } else {
                                temp_r4_7 = temp_r4_6 + 0x28;
                                if (((s32) M2C_FIELD(temp_r4_6, s32 *, 0x28) == 1) && ((s32) M2C_FIELD(temp_r4_7, s32 *, 4) == 2)) {
                                    var_r0 = 1;
                                } else {
                                    var_r4 = (int *) (temp_r4_7 + 0x28);
                                    var_ctr -= 1;
                                    if (var_ctr == 0) {
                                        var_r0 = 0;
                                    } else {
                                        goto loop_15;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (var_r0 == 1) {
        fn_801AB594();
        return 0U;
    }
    M2C_FIELD(arg0, s32 *, 4) = 2;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, u32 *, 8) = arg2;
    var_r0_2 = M2C_FIELD(arg0, s32 *, 0x14) - M2C_FIELD(arg0, s32 *, 0x18);
    if ((s32) arg1 < var_r0_2) {
        var_r0_2 = (s32) arg1;
    }
    M2C_FIELD(arg0, s32 *, 0x20) = var_r0_2;
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x18);
    temp_r4_8 = M2C_FIELD(arg0, s32 *, 0xC);
    temp_r27 = M2C_FIELD(arg0, s32 *, 0x20) * temp_r4_8;
    fn_801AB594(temp_r3, temp_r4_8);
    if (fn_80194BD4(M2C_FIELD(arg0, u32 *, 0x24), temp_r3 * temp_r4_8, 0U) < 0) {
        if (((M2C_UNK (*)(s32, void *, u32)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x164, arg0);
        }
        return 0U;
    }
    /* add `extern f32 fn_80194EF4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r28 = fn_80194EF4(M2C_FIELD(arg0, u32 *, 0x24), arg2, temp_r27);
    fn_801AB624();
    if ((s32) temp_r28 < 0) {
        if (((M2C_UNK (*)(s32, void *, u32)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x184, arg0);
        }
        M2C_FIELD(arg0, s32 *, 4) = 3;
        return 0U;
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20) * M2C_FIELD(arg0, s32 *, 0xC));
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) (temp_r3_2 + M2C_FIELD(arg0, s32 *, 0x20));
    fn_801AB594(temp_r3_2);
    return (u32) M2C_FIELD(arg0, s32 *, 0x20);
}
