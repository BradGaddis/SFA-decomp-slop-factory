#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802166F8;
__declspec(section ".data") extern M2C_UNK lbl_803360E8;
extern M2C_UNK (*lbl_80386B68)(s32, void *, M2C_UNK);
extern s32 lbl_80386B6C;

u32 fn_80195D68(u32 arg0) {
    u32 b0;
    M2C_UNK *temp_r5;
    M2C_UNK *temp_r5_3;
    M2C_UNK *temp_r5_5;
    s32 var_ctr;
    M2C_UNK *temp_r5_6;
    M2C_UNK *temp_r5_2;
    M2C_UNK *temp_r5_7;
    M2C_UNK *temp_r5_8;
    M2C_UNK *temp_r5_9;
    M2C_UNK *var_r30;
    M2C_UNK *var_r5;
    s32 temp_r6;
    u16 s0;
    s32 var_r4;
    M2C_UNK *temp_r5_4;
    var_r5 = &lbl_803360E8;

    if (arg0 == 0) {
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x50, 0);
        }
        return 0U;
    }
    if ((s32) M2C_ERROR(/* Read from unset register $r5 */) != 0) {
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x70, 0);
        }
        return 0U;
    }
    var_r4 = 0;
    var_ctr = 4;
loop_9:
    var_r30 = var_r5;
    if ((s32) M2C_FIELD(var_r5, s32 *, 0) != 0) {
        temp_r5 = var_r5 + 0x28;
        var_r4 += 1;
        var_r30 = temp_r5;
        if ((s32) M2C_FIELD(var_r5, s32 *, 0x28) != 0) {
            temp_r5_2 = temp_r5 + 0x28;
            var_r4 += 1;
            var_r30 = temp_r5_2;
            if ((s32) M2C_FIELD(temp_r5, s32 *, 0x28) != 0) {
                temp_r5_3 = temp_r5_2 + 0x28;
                var_r4 += 1;
                var_r30 = temp_r5_3;
                if ((s32) M2C_FIELD(temp_r5_2, s32 *, 0x28) != 0) {
                    temp_r5_4 = temp_r5_3 + 0x28;
                    var_r4 += 1;
                    var_r30 = temp_r5_4;
                    if ((s32) M2C_FIELD(temp_r5_3, s32 *, 0x28) != 0) {
                        temp_r5_5 = temp_r5_4 + 0x28;
                        var_r4 += 1;
                        var_r30 = temp_r5_5;
                        if ((s32) M2C_FIELD(temp_r5_4, s32 *, 0x28) != 0) {
                            temp_r5_6 = temp_r5_5 + 0x28;
                            var_r4 += 1;
                            var_r30 = temp_r5_6;
                            if ((s32) M2C_FIELD(temp_r5_5, s32 *, 0x28) != 0) {
                                temp_r5_7 = temp_r5_6 + 0x28;
                                var_r4 += 1;
                                var_r30 = temp_r5_7;
                                if ((s32) M2C_FIELD(temp_r5_6, s32 *, 0x28) != 0) {
                                    temp_r5_8 = temp_r5_7 + 0x28;
                                    var_r4 += 1;
                                    var_r30 = temp_r5_8;
                                    if ((s32) M2C_FIELD(temp_r5_7, s32 *, 0x28) != 0) {
                                        temp_r5_9 = temp_r5_8 + 0x28;
                                        var_r4 += 1;
                                        var_r30 = temp_r5_9;
                                        if ((s32) M2C_FIELD(temp_r5_8, s32 *, 0x28) != 0) {
                                            var_r5 = temp_r5_9 + 0x28;
                                            var_r4 += 1;
                                            var_ctr -= 1;
                                            if (var_ctr != 0) {
                                                goto loop_9;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (var_r4 == 0x28) {
        var_r30 = NULL;
    }
    if (var_r30 == NULL) {
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0x90, 0);
        }
        return 0U;
    }
    M2C_FIELD(var_r30, u32 *, 0x24) = fn_80194654(arg0, 1U, 0U, 1U, 0U);
    if ((s32) M2C_FIELD(var_r30, u32 *, 0x24) == -1) {
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) lbl_80386B68) != NULL) {
            lbl_80386B68(lbl_80386B6C, (u8 *)&lbl_802166F8 + 0xC0, 0);
        }
        fn_801603CC(var_r30, 0x28);
        return 0U;
    }
    M2C_FIELD(var_r30, s32 *, 0xC) = 0x800;
    M2C_FIELD(var_r30, s32 *, 0x10) = fn_801952E4((s32) M2C_FIELD(var_r30, u32 *, 0x24));
    temp_r6 = M2C_FIELD(var_r30, s32 *, 0xC);
    M2C_FIELD(var_r30, s32 *, 0x14) = (s32) ((s32) ((temp_r6 + M2C_FIELD(var_r30, s32 *, 0x10)) - 1) / temp_r6);
    if (M2C_FIELD(var_r30, s32 *, 0x14)) M2C_FIELD(var_r30, s32 *, 0x18) = 0;
    M2C_FIELD(var_r30, s32 *, 8) = 0;
    M2C_FIELD(var_r30, s32 *, 0x20) = 0;
    M2C_FIELD(var_r30, s32 *, 0x1C) = 0;
    M2C_FIELD(var_r30, s32 *, 4) = 0;
    M2C_FIELD(var_r30, s32 *, 0) = 1;
    return (u32) var_r30;
}
