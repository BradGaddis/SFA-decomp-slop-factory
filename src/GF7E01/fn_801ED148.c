#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021C500;

u32 fn_801ED148(u32 arg0, u32 arg1, u32 arg2) {
    u8 *base;
    s32 temp_end;
    s32 off_a;
    u8 *off_b;
    s32 end;
    s32 mode;
    s32 result;
    s32 var_r6;
    u32 temp_r3;
    u32 temp_r3_2;
    s32 var_r6_2;

    end = arg1 + (arg0 - 1);
    mode = (s32) arg2;
    if ((u32) end < arg0) {
        return 0x700U;
    }
    result = 0x700;
    base = (u8 *) &lbl_8021C500;
    var_r6 = 0;
    if ((arg0 <= (u32) M2C_FIELD(base, u32 *, 4)) && ((u32) end >= (u32) M2C_FIELD(base, u32 *, 0))) {
        if (((mode == 0) && (M2C_FIELD(base + (var_r6 * 16), s32 *, 8) == 0)) || ((mode == 1) && (M2C_FIELD((u8 *) &lbl_8021C500 + (var_r6 * 16), s32 *, 0xC) == 0))) {
            result = 0x700;
        } else {
            result = 0;
            off_a = var_r6 * 16;
            temp_r3 = *((u32 *) ((u8 *) &lbl_8021C500 + off_a));
            if (arg0 < (u32) temp_r3) {
                var_r6 = 0x700;
                temp_end = (M2C_FIELD((u8 *) &lbl_8021C500 + off_a, u32 *, 0) - arg0) + arg0 - 1;
                if (!((u32) temp_end >= arg0)) {
                } else if ((arg0 <= (u32) M2C_FIELD(base, u32 *, 4)) && ((u32) temp_end >= (u32) M2C_FIELD(base, u32 *, 0))) {
                    if (((mode == 0) && (M2C_FIELD((u8 *) &lbl_8021C500 + (result * 16), s32 *, 8) == 0)) || ((mode == 1) && (M2C_FIELD((u8 *) &lbl_8021C500 + (result * 16), s32 *, 0xC) == 0))) {
                        var_r6 = 0x700;
                    } else {
                        var_r6 = 0;
                        if (arg0 < (u32) M2C_FIELD(base, u32 *, 0)) {
                            var_r6 = fn_801ED148(arg0, M2C_FIELD(base, u32 *, 0) - arg0, mode);
                        }
                        if (((s32) var_r6 == 0) && ((u32) temp_end > (u32) M2C_FIELD(base, u32 *, 4))) {
                            var_r6 = fn_801ED148(M2C_FIELD(base, u32 *, 4), (u32) temp_end - M2C_FIELD(base, u32 *, 4), mode);
                        }
                    }
                }
                result = var_r6;
            }
            if ((s32) result == 0) {
                off_b = (u8 *) &lbl_8021C500 + 4;
                temp_r3_2 = *((u32 *) (off_b + off_a));
                if (!((u32) end <= (u32) temp_r3_2)) {
                    var_r6_2 = 0x700;
                    temp_end = (end - M2C_FIELD(off_b + off_a, u32 *, 0) + M2C_FIELD(off_b + off_a, u32 *, 0)) - 1;
                    if ((u32) temp_end < (u32) temp_r3_2) {
                    } else if (((u32) temp_r3_2 <= (u32) M2C_FIELD(base, u32 *, 4)) && ((u32) temp_end >= (u32) M2C_FIELD(base, u32 *, 0))) {
                        if (((mode == 0) && (M2C_FIELD((u8 *) &lbl_8021C500 + (result * 16), s32 *, 8) == 0)) || ((mode == 1) && (M2C_FIELD((u8 *) &lbl_8021C500 + (result * 16), s32 *, 0xC) == 0))) {
                            var_r6_2 = 0x700;
                        } else {
                            var_r6_2 = 0;
                            if ((u32) temp_r3_2 < (u32) M2C_FIELD(base, u32 *, 0)) {
                                var_r6_2 = fn_801ED148(temp_r3_2, M2C_FIELD(base, u32 *, 0) - temp_r3_2, mode);
                            }
                            if ((s32) var_r6_2 == 0) {
                                temp_r3 = *((u32 *) (off_b + off_a));
                                if ((u32) temp_end > (u32) temp_r3) {
                                    var_r6_2 = fn_801ED148(temp_r3, (u32) temp_end - temp_r3, mode);
                                }
                            }
                        }
                    }
                    result = var_r6_2;
                }
            }
        }
    }
    return result;
}