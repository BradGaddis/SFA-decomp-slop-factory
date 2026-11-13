#include "types.h"

u64 memcpy(u8 *, u8 *, s32);                        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802181E8;
__declspec(section ".data") extern M2C_UNK lbl_80359578;

u32 fn_801A7764(u32 arg0, u32 arg1, u32 arg2) {
    u16 s0;
    u8 sp134;
    u8 sp8;
    s32 temp_cr0_eq;
    s32 temp_ret_2;
    s32 temp_ret_4;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r3_5;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_2;
    u32 (*temp_r12_2)(u8 *, u32, u32);
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r20;
    u32 temp_r20_2;
    u32 temp_r21;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_5;
    u32 var_ctr_3;
    u32 var_r22;
    u32 var_r23_3;
    u32 var_r23_4;
    u32 var_r3_2;
    u32 var_r4_3;
    u32 var_r4_4;
    u64 (*temp_r12)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    u64 temp_ret_3;
    u64 var_r3_7;
    u8 *var_r23_2;
    u8 *var_r3_3;
    u8 *var_r3_4;
    u8 *var_r4;
    u8 temp_r4;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 temp_r5_3;
    u8 temp_r7;
    void *temp_r3_2;
    u8 *var_r20;
    u8 *var_r21;
    void *var_r23;
    u8 *var_r26;
    void *var_r3;
    void *var_r3_6;
    u8 *var_r4_2;

    temp_cr0_eq = arg0 == 0;
    if (temp_cr0_eq != 0) {
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xA2C, 0);
        }
        return 0U;
    }
    if (temp_cr0_eq == 0) {
        *((s32 *) &var_r3_2) = arg0;
        var_r4 = &sp134;
        var_r6 = 0;
        var_ctr = 0x63;
loop_6:
        temp_r5 = M2C_FIELD(var_r3_2, u8 *, 0);
        if (((s32) temp_r5 != 0x3A) && ((s8) temp_r5 != 0)) {
            M2C_FIELD(var_r4, u8 *, 0) = temp_r5;
            var_r6 += 1;
            temp_r5_2 = M2C_FIELD(var_r3_2, u8 *, 1);
            if (((s32) temp_r5_2 != 0x3A) && ((s8) temp_r5_2 != 0)) {
                M2C_FIELD(var_r4, u8 *, 1) = temp_r5_2;
                var_r6 += 1;
                temp_r5_3 = M2C_FIELD(var_r3_2, u8 *, 2);
                if (((s32) temp_r5_3 != 0x3A) && ((s8) temp_r5_3 != 0)) {
                    M2C_FIELD(var_r4, u8 *, 2) = temp_r5_3;
                    var_r4 += 3;
                    var_r6 += 1;
                    var_r3_2 += 3;
                    var_ctr -= 1;
                    if (var_ctr != 0) {
                                    }
                }
            }
        }
        if ((s8) M2C_FIELD(arg0 + var_r6, M2C_UNK *, 0) == 0) {
            (&sp134)[var_r6] = 0;
            memcpy(&sp8, &sp134, strlen((s32) &sp134, (s32) var_r4) + 1);
            sp134 = 0;
        } else {
            (&sp134)[var_r6] = 0;
            var_r6_2 = var_r6 + 1;
            if (var_r6_2 == 2) {
                var_r6_2 = 0;
                sp134 = 0;
            }
            var_r5 = var_r6_2;
            var_r3_3 = (unsigned char *) (arg0 + var_r6_2);
            var_ctr_2 = 0x129 - var_r6_2;
            if (var_r6_2 < 0x129) {
loop_18:
                temp_r7 = *var_r3_3;
                if ((s8) temp_r7 != 0) {
                    var_r3_3 += 1;
                    (&sp8)[var_r5 - var_r6_2] = temp_r7;
                    var_r5 += 1;
                    var_ctr_2 -= 1;
                    if (var_ctr_2 != 0) {
                        goto loop_18;
                    }
                }
            }
            (&sp8)[var_r5 - var_r6_2] = 0;
            temp_r0 = strlen((s32) &sp134, (s32) &sp8) + 1;
            var_r3_4 = &sp134;
            var_ctr_3 = temp_r0;
            if (temp_r0 > 0U) {
                do {
                    temp_r4 = *var_r3_4;
                    if (((s8) temp_r4 >= 0x61) && ((s8) temp_r4 <= 0x7A)) {
                        *var_r3_4 = temp_r4 - 0x20;
                    }
                    var_r3_4 += 1;
                    var_ctr_3 -= 1;
                } while (var_ctr_3 != 0U);
            }
        }
    }
    if ((s8) sp8 == 0) {
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xA2C, 0);
        }
        return 0U;
    }
    var_r4_2 = (u8 *)&lbl_80359578 + 0x344;
    var_r3_5 = 0;
    var_ctr_4 = 4;
loop_30:
    if ((u32) M2C_FIELD(var_r4_2, u32 *, 4) != 0U) {
        temp_r0_2 = M2C_FIELD(var_r4_2, u32 *, 0xC);
        var_r3_5 += 1;
        var_r4_2 += 8;
        if (temp_r0_2 != 0U) {
            temp_r0_3 = M2C_FIELD(var_r4_2, u32 *, 0xC);
            var_r3_5 += 1;
            var_r4_2 += 8;
            if (temp_r0_3 != 0U) {
                temp_r0_4 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                var_r3_5 += 1;
                var_r4_2 += 8;
                if (temp_r0_4 != 0U) {
                    temp_r0_5 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                    var_r3_5 += 1;
                    var_r4_2 += 8;
                    if (temp_r0_5 != 0U) {
                        temp_r0_6 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                        var_r3_5 += 1;
                        var_r4_2 += 8;
                        if (temp_r0_6 != 0U) {
                            temp_r0_7 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                            var_r3_5 += 1;
                            var_r4_2 += 8;
                            if (temp_r0_7 != 0U) {
                                temp_r0_8 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                                var_r3_5 += 1;
                                var_r4_2 += 8;
                                if (temp_r0_8 != 0U) {
                                    temp_r0_9 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                                    var_r3_5 += 1;
                                    var_r4_2 += 8;
                                    if (temp_r0_9 != 0U) {
                                        temp_r0_10 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                                        var_r3_5 += 1;
                                        var_r4_2 += 8;
                                        if (temp_r0_10 != 0U) {
                                            var_r4_2 += 8;
                                            var_r3_5 += 1;
                                            var_ctr_4 -= 1;
                                            if (var_ctr_4 != 0) {
                                                goto loop_30;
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
    var_r3 = (u8 *)&lbl_80359578 + 0x344 + (var_r3_5 * 8);
    if (var_r3_5 == 0x28) {
        var_r3 = NULL;
    }
    if (!var_r3) {
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xA4C, 0);
        }
        return 0U;
    }
    if ((s8) sp134 == 0) {
        temp_ret = strlen((s32) ((u8 *)&lbl_80359578 + 0x138), (s32) var_r4_2);
        *((s32 *) &temp_r3) = temp_ret;
        var_r4_2 = (void *) (u32) (u64) temp_ret;
        if ((s8) M2C_FIELD(&lbl_80359578, u8 *, 0x138) == 0) {
            sp134 = 0;
        } else {
            var_r4_2 = (void *) (u32) memcpy(&sp134, (u8 *)&lbl_80359578 + 0x138, temp_r3 + 1);
        }
        if ((s8) sp134 == 0) {
            var_r23 = NULL;
        } else {
            goto block_53;
        }
    } else {
block_53:
        var_r23_2 = &sp134;
        if (&sp134 == NULL) {
            var_r23_2 = (u8 *)&lbl_80359578 + 0x138;
        }
        var_r26 = (u8 *)&lbl_80359578 + 0x144;
        var_r22 = 0;
        var_r21 = var_r26;
        temp_r20 = strlen((s32) var_r23_2, (s32) var_r4_2);
loop_56:
        temp_ret_2 = strncmp(var_r23_2, var_r21 + 4, (s32) temp_r20);
        var_r4_3 = (u32) (u64) temp_ret_2;
        if (temp_ret_2 == 0) {
            var_r3_6 = (void *) (*((u8 *)&lbl_80359578 + 0x144 + (var_r22 * 0x10)));
        } else {
            var_r22 += 1;
            var_r21 += 0x10;
            if (var_r22 >= 0x20U) {
                var_r3_6 = NULL;
            } else {
                goto loop_56;
            }
        }
        if (var_r3_6 == NULL) {
            var_r3_7 = 0;
        } else {
            temp_r12 = M2C_FIELD(var_r3_6, u64 (**)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 0x60);
            if (temp_r12 != NULL) {
                temp_ret_3 = temp_r12(0, 0x64, 0, 0);
                var_r3_7 = temp_ret_3;
                var_r4_3 = (u32) temp_ret_3;
            } else {
                var_r3_7 = 0;
            }
        }
        if ((s32) var_r3_7 == 1) {
            var_r4_3 = (u32) (u64) fn_801F7320((u32) &sp8, (u32) ((u8 *)&lbl_802181E8 + 0x34), M2C_BITWISE(f32, fn_801FA8E4((u32) ((u8 *)&lbl_80359578 + 0xC), (u32) &sp8, ((s32)0), ((s32)0))), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        }
        var_r20 = var_r26;
        var_r23_3 = 0;
        temp_r21 = strlen((s32) &sp134, (s32) var_r4_3);
loop_68:
        temp_ret_4 = strncmp(&sp134, var_r20 + 4, (s32) temp_r21);
        if (temp_ret_4 == 0) {
            var_r23 = (void *) (*((u8 *)&lbl_80359578 + 0x144 + (var_r23_3 * 0x10)));
        } else {
            var_r23_3 += 1;
            var_r20 += 0x10;
            if (var_r23_3 >= 0x20U) {
                var_r23 = NULL;
            } else {
                goto loop_68;
            }
        }
        if (var_r23 == NULL) {
            temp_ret_5 = strlen((s32) ((u8 *)&lbl_80359578 + 0x138), (s32) (u32) (u64) temp_ret_4);
            var_r4_4 = (u32) (u64) temp_ret_5;
            if ((s8) M2C_FIELD(&lbl_80359578, u8 *, 0x138) == 0) {
                sp134 = 0;
            } else {
                var_r4_4 = (u32) memcpy(&sp134, (u8 *)&lbl_80359578 + 0x138, temp_ret_5 + 1);
            }
            var_r23_4 = 0;
            temp_r20_2 = strlen((s32) &sp134, (s32) var_r4_4);
loop_77:
            if (strncmp(&sp134, var_r26 + 4, (s32) temp_r20_2) == 0) {
                var_r23 = (void *) (*((u8 *)&lbl_80359578 + 0x144 + (var_r23_4 * 0x10)));
            } else {
                var_r23_4 += 1;
                var_r26 += 0x10;
                if ((var_r23_4 >= 0x20U) != 0) {
                    var_r23 = NULL;
                } else {
                    goto loop_77;
                }
            }
            if (!var_r23) {
                var_r23 = NULL;
            } else {
                fn_801FA8E4((u32) &sp8, arg0, ((s32)0), ((s32)0));
            }
        }
    }
    M2C_FIELD(var_r3, void **, 0) = var_r23;
    if (&sp134 == NULL) {
        M2C_FIELD(var_r3, u32 *, 4) = 0U;
        M2C_FIELD(var_r3, void **, 0) = NULL;
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xA70, 0);
        }
        return 0U;
    }
    temp_r3_2 = M2C_FIELD(var_r3, void **, 0);
    if (temp_r3_2 == NULL) {
        M2C_FIELD(var_r3, u32 *, 4) = 0U;
        M2C_FIELD(var_r3, void **, 0) = NULL;
        if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) != NULL) {
            M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xA90, 0);
        }
        return 0U;
    }
    temp_r12_2 = M2C_FIELD(temp_r3_2, u32 (**)(u8 *, u32, u32), 0x10);
    if (!(temp_r12_2 != NULL)) {
                return 0U;
            }
                M2C_FIELD(var_r3, u32 *, 4) = temp_r12_2(&sp8, arg1, arg2);
                if ((u32) M2C_FIELD(var_r3, u32 *, 4) == 0U) {
                M2C_FIELD(var_r3, u32 *, 4) = 0U;
                M2C_FIELD(var_r3, void **, 0) = NULL;
                if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) != NULL) {
                M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xAC8, 0);
        }
        return (u32) var_r3;
    }
    M2C_FIELD(var_r3, u32 *, 4) = 0U;
    M2C_FIELD(var_r3, void **, 0) = NULL;
    if (((M2C_UNK (*)(s32, void *, M2C_UNK)) M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)) != NULL) {
        M2C_FIELD(&lbl_80359578, M2C_UNK (**)(s32, void *, M2C_UNK), 0)(M2C_FIELD(&lbl_80359578, s32 *, 4), (u8 *)&lbl_802181E8 + 0xAB0, 0);
    }
    return 0U;
}
