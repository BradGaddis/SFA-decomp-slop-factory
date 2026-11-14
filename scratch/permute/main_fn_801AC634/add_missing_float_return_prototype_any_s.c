#include "types.h"

extern u32 fn_801ACFAC();                                  /* extern */
extern M2C_UNK memset();           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802199F0;
__declspec(section ".data") extern s32 lbl_80297400;
__declspec(section ".data") extern M2C_UNK lbl_80297404;
__declspec(section ".data") extern s32 lbl_803636A8;
__declspec(section ".data") extern M2C_UNK lbl_80364774;

    extern M2C_UNK fn_801ACD20;
u32 fn_801AC634(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spE;
    u32 var_r5;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r5_2;
    s32 temp_r0;
    s32 temp_r29;
    s32 var_ctr_2;
    s32 var_r28;
    s32 var_r29;
    s32 var_r29_2;
    s32 var_r29_3;
    s32 var_r29_4;
    s32 var_r30;
    u32 temp_r3_12;
    u32 temp_r3_16;
    u32 temp_r3_5;
    u32 var_ctr;
    u32 var_r26;
    u32 var_r3;
    s16 spC;
    u32 var_r6;
    u32 var_r7;
    u8 temp_r3;
    void **temp_r3_13;
    void **temp_r3_6;
    void **temp_r3_9;
    void *temp_r31;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_14;
    void *temp_r3_15;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    u8 *var_r27;
    u8 *var_r27_2;
    u8 *var_r30_2;
    u8 *var_r30_3;
    u8 *var_r30_4;
    u8 *var_r5_3;

    var_r3 = arg0;
    if ((s32) arg1 <= 0) {
        fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0xF8));
        return 0U;
    }
    if (var_r3 == 0) {
        fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x120));
        return 0U;
    }
    var_r5 = var_r3;
    var_ctr = arg1;
    if (arg1 > 0U) {
loop_5:
        if ((u32) M2C_FIELD(var_r5, M2C_UNK *, 0) == 0U) {
            fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x148));
            return 0U;
        }
        var_r5 += 4;
        var_ctr -= 1;
        if (var_ctr == 0) {
            goto block_8;
        }
        goto loop_5;
    }
block_8:
    var_r5_2 = &lbl_80364774;
    var_r7 = 0;
    var_ctr_2 = 2;
loop_9:
    if ((s8) M2C_FIELD(var_r5_2, u8 *, 0) != 0) {
        var_r7 += 1;
        temp_r5 = (unsigned char *) (var_r5_2 + 0xE8);
        if ((s8) M2C_FIELD(var_r5_2, u8 *, 0xE8) != 0) {
            var_r7 += 1;
            temp_r5_2 = temp_r5 + 0xE8;
            if ((s8) M2C_FIELD(temp_r5, u8 *, 0xE8) != 0) {
                var_r7 += 1;
                temp_r5_3 = temp_r5_2 + 0xE8;
                if ((s8) M2C_FIELD(temp_r5_2, u8 *, 0xE8) != 0) {
                    var_r7 += 1;
                    temp_r5_4 = temp_r5_3 + 0xE8;
                    if ((s8) M2C_FIELD(temp_r5_3, u8 *, 0xE8) != 0) {
                        var_r7 += 1;
                        temp_r5_5 = temp_r5_4 + 0xE8;
                        if ((s8) M2C_FIELD(temp_r5_4, u8 *, 0xE8) != 0) {
                            var_r7 += 1;
                            temp_r5_6 = temp_r5_5 + 0xE8;
                            if ((s8) M2C_FIELD(temp_r5_5, u8 *, 0xE8) != 0) {
                                var_r7 += 1;
                                if ((s8) M2C_FIELD(temp_r5_6, u8 *, 0xE8) != 0) {
                                    var_r5_2 = (int *) (temp_r5_6 + 0xE8 + 0xE8);
                                    var_r7 += 1;
                                    var_ctr_2 -= 1;
                                    if (var_ctr_2 != 0) {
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
    if (var_r7 == 0x10) {
        fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x170));
        return 0U;
    }
    temp_r31 = (u8 *)&lbl_80364774 + (var_r7 * 0xE8);
    M2C_FIELD(temp_r31, s8 *, 3) = (s8) arg1;
    var_r5_3 = temp_r31;
    var_r6 = 0U;
    M2C_FIELD(temp_r31, u8 *, 2) = (arg1 & 0xFF);
loop_22:
    if (var_r6 < (u32) (s8) M2C_FIELD(temp_r31, u8 *, 2)) {
        temp_r0 = M2C_FIELD(var_r3, M2C_UNK *, 0);
        var_r3 += 4;
        var_r6 += 1;
        M2C_FIELD(var_r5_3, s32 *, 0x30) = temp_r0;
        var_r5_3 += 4;
        goto loop_22;
    }
    var_r26 = 0U;
    M2C_FIELD(temp_r31, s32 *, 0x84) = 0;
    var_r27 = temp_r31;
    M2C_FIELD(temp_r31, s32 *, 0x90) = 0x7F;
    var_r28 = var_r7 * 2;
    M2C_FIELD(temp_r31, s32 *, 0x94) = -0x3E7;
    M2C_FIELD(temp_r31, s32 *, 0x98) = -0x3E7;
    M2C_FIELD(temp_r31, s32 *, 0x9C) = 0;
loop_66:
    if (var_r26 >= (u32) (s8) M2C_FIELD(temp_r31, u8 *, 2)) {
        if (temp_r31 != NULL) {
            M2C_FIELD(temp_r31, s16 *, 0xA0) = (s16) lbl_803636A8;
        }
        if (temp_r31 != NULL) {
            M2C_FIELD(temp_r31, s32 *, 0xA4) = (s32) lbl_80297400;
            M2C_FIELD(temp_r31, s16 *, 0xA2) = 1;
        }
        var_r29 = 0;
        M2C_FIELD(temp_r31, s16 *, 0xA2) = 0;
        if (temp_r31 != NULL) {
            var_r27_2 = temp_r31;
            M2C_FIELD(temp_r31, s32 *, 0x24) = 0xBB80;
loop_79:
            if (var_r29 < (s8) M2C_FIELD(temp_r31, u8 *, 2)) {
                fn_801AB718();
                if ((void *) M2C_FIELD(var_r27_2, void **, 8) != NULL) {
                    if ((s16) M2C_FIELD(temp_r31, s16 *, 0xA0) == 1) {
                        sp8 = 1;
                        spA = 0x7FA9;
                    } else {
                        sp8 = 1;
                        spA = 0x8000;
                    }
                    spC = 0;
                    spE = 0;
                    sp10 = 0;
                    sp12 = 0;
                    sp14 = 0;
                    fn_80148814(M2C_FIELD(var_r27_2, void **, 8), M2C_FIELD(temp_r31, s32 *, 0xA4));
                    fn_80148B34((u32) M2C_FIELD(var_r27_2, void **, 8), (u32) &sp8);
                }
                fn_801AB6F8();
                var_r27_2 += 4;
                var_r29 += 1;
                goto loop_79;
            }
        }
        if (temp_r31 != NULL) {
            M2C_FIELD(temp_r31, s32 *, 0x80) = 0x10;
        }
        temp_r3 = M2C_FIELD(temp_r31, u8 *, 2);
        if ((s32) temp_r3 == 2) {
            if (temp_r31 != NULL) {
                if ((s8) temp_r3 > 0) {
                    if ((s32) M2C_FIELD(temp_r31, s32 *, 0x88) != -0xF) {
                        M2C_FIELD(temp_r31, s32 *, 0x88) = -0xF;
                        fn_801AB718();
                        temp_r3_2 = M2C_FIELD(temp_r31, void **, 8);
                        if (temp_r3_2 != NULL) {
                            fn_8014CBD0(temp_r3_2, M2C_FIELD(((u8 *)&lbl_80297404 + 0xFFFFFFFC), s32 *, 0x3C));
                        }
                        fn_801AB6F8();
                    }
                }
            }
            if (temp_r31 != NULL) {
                if ((s8) M2C_FIELD(temp_r31, u8 *, 2) > 1) {
                    var_r30 = -0xF;
                    if (0xF > -0xF) {
                        var_r30 = 0xF;
                    }
                    if (var_r30 != (s32) M2C_FIELD(temp_r31, s32 *, 0x8C)) {
                        M2C_FIELD(temp_r31, s32 *, 0x8C) = var_r30;
                        fn_801AB718();
                        temp_r3_3 = M2C_FIELD(temp_r31, void **, 0xC);
                        if (temp_r3_3 != NULL) {
                            fn_8014CBD0(temp_r3_3, M2C_FIELD(((u8 *)&lbl_80297404 + (var_r30 * 4)), s32 *, 0x3C));
                        }
                        fn_801AB6F8();
                    }
                }
            }
        } else if (temp_r31 != NULL) {
            if ((s8) temp_r3 > 0) {
                temp_r29 = -0xF & ~((0 - 1) - !M2C_CARRY);
                if (temp_r29 != (s32) M2C_FIELD(temp_r31, s32 *, 0x88)) {
                    M2C_FIELD(temp_r31, s32 *, 0x88) = temp_r29;
                    fn_801AB718();
                    temp_r3_4 = M2C_FIELD(temp_r31, void **, 8);
                    if (temp_r3_4 != NULL) {
                        fn_8014CBD0(temp_r3_4, M2C_FIELD(((u8 *)&lbl_80297404 + (temp_r29 * 4)), s32 *, 0x3C));
                    }
                    fn_801AB6F8();
                }
            }
        }
        M2C_FIELD(temp_r31, s8 *, 1) = 0;
        M2C_FIELD(temp_r31, s8 *, 0) = 1;
        return (u32) temp_r31;
    }
    M2C_FIELD(var_r27, s32 *, 0x28) = (s32) (var_r28 | 0x80000000);
    temp_r3_5 = fn_801ACFAC();
    M2C_FIELD(var_r27, u32 *, 0x10) = temp_r3_5;
    if (temp_r3_5 == 0U) {
        fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x194));
        if (temp_r31 != NULL) {
            fn_801AC1C4((u32) temp_r31, 0U, ((s32)0), ((s32)0), ((s32)0));
            fn_801AC364((u32) temp_r31, 0U);
            var_r30_2 = temp_r31;
            var_r29_2 = 0;
loop_34:
            if (var_r29_2 < (s8) M2C_FIELD(temp_r31, u8 *, 2)) {
                temp_r3_6 = M2C_FIELD(var_r30_2, void ***, 0x38);
                if (temp_r3_6 != NULL) {
                    temp_r4 = *temp_r3_6;
                    M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0xC)(temp_r4);
                }
                temp_r3_7 = M2C_FIELD(var_r30_2, void **, 0x10);
                if (temp_r3_7 != NULL) {
                    fn_801ACF98(temp_r3_7);
                }
                fn_801AB718();
                temp_r3_8 = M2C_FIELD(var_r30_2, void **, 8);
                if (temp_r3_8 != NULL) {
                    fn_8014CB88(temp_r3_8);
                    fn_801461C4((s32) M2C_FIELD(var_r30_2, void **, 8));
                }
                fn_801AB6F8();
                var_r30_2 += 4;
                var_r29_2 += 1;
                goto loop_34;
            }
            memset(temp_r31, 0, 0xE8);
        }
        return 0U;
    }
    M2C_FIELD(var_r27, u32 *, 0x18) = fn_801ACF80((s32) M2C_FIELD(var_r27, u32 *, 0x10));
    M2C_FIELD(temp_r31, u32 *, 0x20) = fn_801ACF68((s32) M2C_FIELD(var_r27, u32 *, 0x10));
    M2C_FIELD(var_r27, u32 *, 0x38) = fn_801AA304(M2C_FIELD(var_r27, u32 *, 0x18) * 2, M2C_FIELD(temp_r31, u32 *, 0x20) * 2, 0U);
    if ((u32) M2C_FIELD(var_r27, u32 *, 0x38) == 0) {
        fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x1B4));
        if (temp_r31 != NULL) {
            fn_801AC1C4((u32) temp_r31, 0U, ((s32)0), ((s32)0), ((s32)0));
            fn_801AC364((u32) temp_r31, 0U);
            var_r30_3 = temp_r31;
            var_r29_3 = 0;
loop_47:
            if (var_r29_3 < (s8) M2C_FIELD(temp_r31, u8 *, 2)) {
                temp_r3_9 = M2C_FIELD(var_r30_3, void ***, 0x38);
                if (temp_r3_9 != NULL) {
                    temp_r4_2 = *temp_r3_9;
                    M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *), 0xC)(temp_r4_2);
                }
                temp_r3_10 = M2C_FIELD(var_r30_3, void **, 0x10);
                if (temp_r3_10 != NULL) {
                    fn_801ACF98(temp_r3_10);
                }
                fn_801AB718();
                temp_r3_11 = M2C_FIELD(var_r30_3, void **, 8);
                if (temp_r3_11 != NULL) {
                    fn_8014CB88(temp_r3_11);
                    fn_801461C4((s32) M2C_FIELD(var_r30_3, void **, 8));
                }
                fn_801AB6F8();
                var_r30_3 += 4;
                var_r29_3 += 1;
                goto loop_47;
            }
            memset(temp_r31, 0, 0xE8);
        }
        return 0U;
    }
    /* add `extern f32 fn_80146244(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3_12 = fn_80146244(0x1FU, (u32) fn_801ACD20, 0U);
    M2C_FIELD(var_r27, u32 *, 8) = temp_r3_12;
    if (temp_r3_12 == 0) {
        fn_801AB68C((s32) ((u8 *)&lbl_802199F0 + 0x1D0));
        if (temp_r31 != NULL) {
            fn_801AC1C4((u32) temp_r31, 0U, ((s32)0), ((s32)0), ((s32)0));
            fn_801AC364((u32) temp_r31, 0U);
            var_r30_4 = temp_r31;
            var_r29_4 = 0;
loop_60:
            if (var_r29_4 < (s8) M2C_FIELD(temp_r31, u8 *, 2)) {
                temp_r3_13 = M2C_FIELD(var_r30_4, void ***, 0x38);
                if (temp_r3_13 != NULL) {
                    temp_r4_3 = *temp_r3_13;
                    M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *), 0xC)(temp_r4_3);
                }
                temp_r3_14 = M2C_FIELD(var_r30_4, void **, 0x10);
                if (temp_r3_14 != NULL) {
                    fn_801ACF98(temp_r3_14);
                }
                fn_801AB718();
                temp_r3_15 = M2C_FIELD(var_r30_4, void **, 8);
                if (temp_r3_15 != NULL) {
                    fn_8014CB88(temp_r3_15);
                    fn_801461C4((s32) M2C_FIELD(var_r30_4, void **, 8));
                }
                fn_801AB6F8();
                var_r30_4 += 4;
                var_r29_4 += 1;
                goto loop_60;
            }
            memset(temp_r31, 0, 0xE8);
        }
        return 0U;
    }
    fn_801AB718();
    temp_r3_16 = M2C_FIELD(var_r27, u32 *, 8);
    if (temp_r3_16 != 0) {
        fn_8014BD0C((void *) temp_r3_16, 3, M2C_FIELD(temp_r31, s32 *, 0x84), M2C_FIELD(temp_r31, s32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x98), 0x40, M2C_FIELD(temp_r31, s32 *, 0x90), M2C_FIELD(temp_r31, s32 *, 0x9C));
    }
    fn_801AB6F8();
    var_r28 += 1;
    var_r27 += 4;
    var_r26 += 1;
    goto loop_66;
}
