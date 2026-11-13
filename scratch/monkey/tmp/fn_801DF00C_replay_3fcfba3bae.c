#include "types.h"

extern M2C_UNK memcpy();                 /* extern */
extern M2C_UNK memset();             /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A994;
__declspec(section ".data") extern M2C_UNK lbl_8021A99C;

u32 fn_801DF00C(u32 arg0, u32 arg1) {
    s8 sp8;
    s32 temp_r0;
    s32 temp_r30;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    s32 var_r3;
    u32 temp_r3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 temp_r30_2;
    u8 temp_r31_2;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 var_r26;
    u8 var_r27;
    u8 var_r28;
    u8 var_r29;
    u8 *temp_r31;

    u32 saved_reg_r29;
    u32 saved_reg_r28;
    var_r28 = saved_reg_r28;
    var_r29 = saved_reg_r29;
    M2C_FIELD(arg1, M2C_UNK *, 0) = 0;
    if ((s32) (M2C_FIELD(arg0, s32 *, 0) == 0) == 1) {
        return 0U;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 8) < 0x800U) {
        M2C_FIELD(arg0, s32 *, 0) = -1;
        return 0U;
    }
    if (memcmp(M2C_FIELD(arg0, u8 **, 4) + 0x20, &lbl_8021A99C, 0x18) != 0) {
        M2C_FIELD(arg0, s32 *, 0) = -1;
        return 0U;
    }
    var_r3 = 0;
    M2C_FIELD(arg0, s32 *, 0) = 2;
    var_r27 = 0;
    var_r26 = 0;
    temp_r31 = M2C_FIELD(arg0, void **, 4);
    sp8 = 0;
    temp_r30 = (int) (temp_r31 + 0x60);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            goto block_10;
        }
    } else {
block_10:
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        var_r0 = 0;
    } else {
        memset(&sp8, 0, 0x21);
        memcpy(&sp8, temp_r30, 0x20);
        var_r0 = 1;
    }
    if (var_r0 == 0) {
        var_r0_2 = 0;
    } else {
        temp_r30_2 = M2C_FIELD(temp_r31, u8 *, 0x38);
        temp_r31_2 = M2C_FIELD(temp_r31, u8 *, 0x39);
        temp_r3 = fn_801FA628((u32) &sp8, (u32) &lbl_8021A994, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if (temp_r3 == 0) {
            var_r0_3 = 0;
        } else {
            var_r4 = (unsigned char *) (temp_r3 + 4);
            var_r29 = 0;
loop_19:
            temp_r3_2 = *var_r4;
            if ((s8) temp_r3_2 != 0x2E) {
                if ((s8) temp_r3_2 != 0x20) {
                    if ((s8) temp_r3_2 != 0) {
                        var_r0_4 = 0;
                        if ((s8) temp_r3_2 >= 0x30) {
                            if ((s8) temp_r3_2 <= 0x39) {
                                var_r0_4 = 1;
                            }
                        }
                        if (var_r0_4 != 0) {
                            var_r4 += 1;
                            var_r29 = ((s8) temp_r3_2 + (var_r29 * 0xA)) - 0x30;
                            goto loop_19;
                        }
                    }
                }
            }
            var_r4_2 = var_r4 + 1;
            var_r28 = 0;
loop_28:
            temp_r3_3 = *var_r4_2;
            if ((s8) temp_r3_3 != 0x2E) {
                if ((s8) temp_r3_3 != 0x20) {
                    if ((s8) temp_r3_3 != 0) {
                        var_r0_5 = 0;
                        if ((s8) temp_r3_3 >= 0x30) {
                            if ((s8) temp_r3_3 <= 0x39) {
                                var_r0_5 = 1;
                            }
                        }
                        if (var_r0_5 != 0) {
                            var_r4_2 += 1;
                            var_r28 = ((s8) temp_r3_3 + (var_r28 * 0xA)) - 0x30;
                            goto loop_28;
                        }
                    }
                }
            }
            var_r0_3 = 1;
        }
        if (var_r0_3 == 0) {
            var_r0_2 = 0;
        } else {
            if ((s32) (temp_r31_2 + (temp_r30_2 * 0x64)) >= (s32) (var_r28 + (var_r29 * 0x64))) {
                var_r27 = temp_r30_2;
                var_r26 = temp_r31_2;
            } else {
                var_r27 = var_r29;
                var_r26 = var_r28;
            }
            var_r0_2 = 1;
        }
    }
    if (var_r0_2 == 0) {
        return 0U;
    }
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (var_r26 + (var_r27 * 0x64));
    M2C_FIELD(arg1, M2C_UNK *, 0) = 1;
    return 1U;
}
