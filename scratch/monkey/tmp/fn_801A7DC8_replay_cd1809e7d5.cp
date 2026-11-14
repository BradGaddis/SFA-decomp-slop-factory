#include "types.h"

u32 memcpy(void *, u32, s32);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802181E8;
__declspec(section ".data") extern M2C_UNK lbl_80359578;

    extern M2C_UNK fn_801A8044;
extern M2C_UNK fn_801FA6C0(...);
extern M2C_UNK strlen(...);
u32 fn_801A7DC8(u32 arg0, u32 arg1) {
    s32 var_ctr_2;
    s32 *temp_r25_2;
    u32 (*temp_r12)(void (*)(), M2C_UNK);
    u32 temp_r0;
    u32 temp_r25;
    u32 temp_r29;
    u32 var_ctr;
    u32 var_r0;
    u32 var_r27;
    u32 var_r3;
    u32 var_r3_2;
    u64 temp_ret;
    u64 var_r28;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r4;
    u8 *var_r26;
    u8 *var_r4;

    var_r3 = arg0;
    *((s32 *) &temp_r29) = var_r3;
    if (temp_r29 == 0) {
        if (((u32 (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, u32 (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            return M2C_FIELD(&lbl_80359578, u32 (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xB54, 0);
        }
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return var_r3;
    }
    if (arg1 == 0) {
        if (((u32 (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, u32 (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            return M2C_FIELD(&lbl_80359578, u32 (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xB78, 0);
        }
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return var_r3;
    }
    temp_r0 = strlen((s32) var_r3, (s32) arg1) + 1;
    *((s32 *) &var_r3_2) = temp_r29;
    var_ctr = temp_r0;
    if ((temp_r0 > 0U) != 0) {
        do {
            temp_r4 = M2C_FIELD(var_r3_2, M2C_UNK *, 0);
            if (((s8) temp_r4 >= 0x61) && ((s8) temp_r4 <= 0x7A)) {
                M2C_FIELD(var_r3_2, M2C_UNK *, 0) = (u8) (temp_r4 - 0x20);
            }
            var_r3_2 += 1;
            var_ctr -= 1;
        } while (var_ctr != 0U);
    }
    temp_ret = ((u64 (*)()) arg1)();
    var_r28 = temp_ret;
    var_r26 = (u8 *)&lbl_80359578 + 0x144;
    var_r27 = 0;
    temp_r25 = strlen((s32) temp_r29, (s32) (u32) temp_ret);
loop_12:
    /* add `extern f32 fn_801FA6C0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r3 = fn_801FA6C0(temp_r29, (u32) (var_r26 + 4), temp_r25);
    if ((s32) !var_r3) {
        var_r3 = (u32) ((u8 *)&lbl_80359578 + 0x144);
        var_r0 = M2C_FIELD(var_r3 + (var_r27 * 0x10), M2C_UNK *, 0);
    } else {
        var_r27 += 1;
        var_r26 += 0x10;
        if ((var_r27 >= 0x20U) != 0) {
            var_r0 = 0U;
        } else {
            goto loop_12;
        }
    }
    if (var_r0 != 0U) {

    } else {
        var_r4 = (u8 *)&lbl_80359578 + 0x144;
        var_r3 = 0;
        var_ctr_2 = 4;
loop_19:
        if ((s8) M2C_FIELD(var_r4, u8 *, 4) != 0) {
            temp_r0_2 = M2C_FIELD(var_r4, u8 *, 0x14);
            var_r3 += 1;
            var_r4 += 0x10;
            if ((s8) temp_r0_2 != 0) {
                temp_r0_3 = M2C_FIELD(var_r4, u8 *, 0x14);
                var_r3 += 1;
                var_r4 += 0x10;
                if ((s8) temp_r0_3 != 0) {
                    temp_r0_4 = M2C_FIELD(var_r4, u8 *, 0x14);
                    var_r3 += 1;
                    var_r4 += 0x10;
                    if ((s8) temp_r0_4 != 0) {
                        temp_r0_5 = M2C_FIELD(var_r4, u8 *, 0x14);
                        var_r3 += 1;
                        var_r4 += 0x10;
                        if ((s8) temp_r0_5 != 0) {
                            temp_r0_6 = M2C_FIELD(var_r4, u8 *, 0x14);
                            var_r3 += 1;
                            var_r4 += 0x10;
                            if ((s8) temp_r0_6 != 0) {
                                temp_r0_7 = M2C_FIELD(var_r4, u8 *, 0x14);
                                var_r3 += 1;
                                var_r4 += 0x10;
                                if ((s8) temp_r0_7 != 0) {
                                    temp_r0_8 = M2C_FIELD(var_r4, u8 *, 0x14);
                                    var_r3 += 1;
                                    var_r4 += 0x10;
                                    if ((s8) temp_r0_8 != 0) {
                                        var_r4 += 0x10;
                                        var_r3 += 1;
                                        var_ctr_2 -= 1;
                                        if (var_ctr_2 != 0) {
                                            goto loop_19;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if ((s32) var_r3 == 0x20) {
            var_r28 = 0;
        } else {
            temp_r25_2 = (int *) ((u8 *)&lbl_80359578 + 0x144 + (var_r3 * 0x10));
            *temp_r25_2 = (s32) var_r28;
            var_r3 = memcpy(temp_r25_2 + 4, temp_r29, strlen((s32) temp_r29, (s32) var_r4) + 1);
        }
    }
    if (var_r28 == 0) {
        if (((u32 (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, u32 (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            return M2C_FIELD(&lbl_80359578, u32 (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xB9C, 0);
        }
        /* Duplicate return node #36. Try simplifying control flow for better match */
        return var_r3;
    }
    temp_r12 = M2C_FIELD(var_r28, u32 (**)(void (*)(), M2C_UNK), 4);
    if (temp_r12 != NULL) {
        var_r3 = temp_r12((void (*)()) fn_801A8044, 0);
    }
    return var_r3;
}
