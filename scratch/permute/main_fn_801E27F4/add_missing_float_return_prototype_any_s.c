#include "types.h"

M2C_UNK fn_801D5DC8(void *, M2C_UNK *, u32 *, M2C_UNK, s32, s32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021B150;
__declspec(section ".data") extern M2C_UNK lbl_802981A8;
__declspec(section ".data") extern M2C_UNK lbl_8037F040;

extern void *memcpy(...);
extern M2C_UNK fn_801E3664(...);
    extern M2C_UNK fn_801E420C();
extern M2C_UNK fn_801E0538(...);
    extern M2C_UNK fn_801E3C5C;
extern M2C_UNK fn_801E3E14(...);
extern M2C_UNK fn_801D76D0(...);
extern M2C_UNK fn_801CBF9C(...);
extern M2C_UNK fn_801CEA70(...);
u32 fn_801E27F4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u32 sp94;
    s32 sp90;
    u32 sp8C;
    s32 sp88;
    u32 sp84;
    u32 sp80;
    s32 sp7C;
    s32 sp78;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    u32 sp54;
    M2C_UNK sp50;
    M2C_UNK sp4C;
    u32 sp10;
    M2C_UNK sp8;
    s32 *temp_r3_10;
    s32 *temp_r3_11;
    s32 *temp_r3_12;
    s32 *temp_r3_13;
    s32 *temp_r3_14;
    s32 *temp_r3_15;
    s32 *temp_r3_5;
    s32 *temp_r3_6;
    s32 *temp_r3_7;
    s32 *temp_r3_8;
    s32 *temp_r3_9;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_8;
    s32 temp_r14;
    s32 temp_r14_2;
    s32 temp_r14_3;
    s32 temp_r18;
    s32 temp_r18_2;
    s32 temp_r18_3;
    s32 temp_r19_2;
    s32 temp_r19_3;
    s32 temp_r19_4;
    s32 temp_r21;
    s32 temp_r22_2;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r9;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r17;
    s32 var_r17_2;
    s32 var_r23;
    s32 var_r26;
    s32 var_r4;
    s32 var_r9;
    u32 *var_r20;
    u32 *var_r4_2;
    u32 temp_r0_7;
    u32 temp_r16;
    u32 temp_r16_2;
    u32 temp_r17;
    u32 temp_r19;
    u32 temp_r20;
    u32 temp_r20_2;
    u32 temp_r22;
    u32 temp_r3;
    u32 temp_r3_16;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r8;
    u32 temp_ret;
    u32 var_r19;
    u32 var_r20_2;
    u32 var_r22;
    u32 var_r23_2;
    u32 var_r24;
    u32 var_r25;
    u32 var_r27;
    u32 var_r28;
    u32 var_r3;
    u32 var_r3_10;
    u32 var_r3_2;
    u32 var_r3_4;
    u32 var_r3_5;
    u32 var_r3_6;
    u32 var_r3_7;
    u32 var_r3_8;
    u32 var_r3_9;
    void *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *var_r3_3;
    void *temp_r6_3;

    var_r0 = M2C_FIELD(arg1, s32 *, 0x14);
    temp_r21 = M2C_FIELD(arg1, s32 *, 0);
    temp_r18 = M2C_FIELD(arg1, s32 *, 0x10);
    temp_r17 = M2C_FIELD(arg1, u32 *, 0xC);
    sp94 = M2C_FIELD(arg1, u32 *, 8);
    temp_r3_2 = M2C_FIELD(arg1, s32 *, 4);
    if (var_r0 <= 0) {
        var_r0 = 1;
    }
    if (temp_r21 == 2) {
        M2C_FIELD(&lbl_8037F040, s32 *, 0x60) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x5C) = 0;
        var_r4 = ((temp_r3_2 / 16384) + M2C_CARRY) << 0xB;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x58) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x48) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x4C) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x64) = (s32) (var_r0 * var_r4);
    } else if (temp_r21 == 3) {
        M2C_FIELD(&lbl_8037F040, s32 *, 0x60) = 0;
        temp_r5 = (temp_r3_2 / 16384) + M2C_CARRY;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x58) = 0;
        temp_r6 = temp_r5 << 0xB;
        var_r4 = var_r0 * temp_r6;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x48) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x4C) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x64) = var_r4;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x5C) = (s32) (((s32) (((temp_r5 >> 0x14U) & 1) + temp_r6) >> 1) + 0x800);
    } else {
        temp_r8 = (temp_r3_2 / 16384) + M2C_CARRY;
        temp_r9 = temp_r8 << 0xB;
        var_r4 = 0x5F0C;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x60) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x58) = 0x5DCC;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x64) = (s32) (var_r0 * temp_r9);
        M2C_FIELD(&lbl_8037F040, s32 *, 0x5C) = (s32) (((s32) (((temp_r8 >> 0x14U) & 1) + temp_r9) >> 1) + 0x800);
        M2C_FIELD(&lbl_8037F040, s32 *, 0x48) = 0x5F0C;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x4C) = 0xC1C0;
    }
    if ((s32) M2C_FIELD(&lbl_8037F040, s32 *, 0) != 0) {
        M2C_FIELD(&lbl_8037F040, s32 *, 0x54) = 0;
        M2C_FIELD(&lbl_8037F040, s32 *, 0x50) = 0;
    } else {
        temp_r0 = M2C_FIELD(arg1, s32 *, 0x24);
        temp_r14 = M2C_FIELD(arg1, s32 *, 0x10);
        temp_r20 = M2C_FIELD(arg1, u32 *, 8);
        temp_r19 = M2C_FIELD(arg1, u32 *, 0xC);
        if ((temp_r0 >= 4) || (temp_r0 < 0)) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x41C), var_r4);
        }
        temp_r3_3 = temp_r20 + 0xF;
        temp_r0_2 = temp_r19 + 0xF;
        temp_r6_2 = (temp_r3_3 / 16) * 0x10;
        temp_r7 = (temp_r0_2 / 16) * 0x10;
        temp_r3_4 = (temp_r7 * (((s32) (temp_r6_2 + 0x1F) / 32) << 5)) + ((((s32) (((temp_r0_2 / 2147483648) & 1) + temp_r7) >> 1) * (((s32) (((s32) (((temp_r3_3 / 2147483648) & 1) + temp_r6_2) >> 1) + 0x1F) / 32) << 5) * 2) + 0x20);
        M2C_FIELD(&lbl_8037F040, s32 *, 0x54) = (s32) (temp_r3_4 * 2);
        M2C_FIELD(&lbl_8037F040, s32 *, 0x50) = (s32) (temp_r14 * temp_r3_4);
    }
    temp_r14_2 = M2C_FIELD(&lbl_8037F040, s32 *, 0x60) + (M2C_FIELD(&lbl_8037F040, s32 *, 0x5C) + M2C_FIELD(&lbl_8037F040, s32 *, 0x58) + 0x20);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), M2C_FIELD(&lbl_8037F040, s32 *, 0x58));
        var_r28 = 0U;
    } else if (temp_r14_2 < 0) {
        var_r28 = 0U;
    } else {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r14_2) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                var_r3 = 0U;
            } else {
                var_r3 = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3 + temp_r14_2);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r14_2);
            }
        } else {
            temp_r3_5 = (int *)(fn_801E420C());
            var_r3 = M2C_FIELD(temp_r3_5, u32 (**)(s32, s32), 0x28)(M2C_FIELD(temp_r3_5, s32 *, 0x30), temp_r14_2);
        }
        if (var_r3 != 0U) {
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
        }
        *((s32 *) &var_r28) = var_r3;
    }
    temp_r14_3 = M2C_FIELD(&lbl_8037F040, s32 *, 0x64) + 0x40;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
        var_r27 = 0U;
    } else if (temp_r14_3 < 0) {
        var_r27 = 0U;
    } else {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r14_3) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                var_r3_2 = 0U;
            } else {
                var_r3_2 = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_2 + temp_r14_3);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r14_3);
            }
        } else {
            temp_r3_6 = (int *)(fn_801E420C());
            var_r3_2 = M2C_FIELD(temp_r3_6, u32 (**)(s32, s32), 0x28)(M2C_FIELD(temp_r3_6, s32 *, 0x30), temp_r14_3);
        }
        if (var_r3_2 != 0U) {
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_2;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
        }
        var_r27 = var_r3_2;
    }
    temp_ret = fn_801E3664(arg0, arg1, (u32) &sp8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r4 = (u32) (u64) temp_ret;
    temp_r0_3 = M2C_FIELD(arg1, s32 *, 0x24);
    temp_r19_2 = M2C_FIELD(arg1, s32 *, 0x10);
    var_r26 = 0;
    temp_r22 = M2C_FIELD(arg1, u32 *, 8);
    temp_r20_2 = M2C_FIELD(arg1, u32 *, 0xC);
    if ((temp_r0_3 >= 4) || (temp_r0_3 < 0)) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x41C), (s32) temp_r4);
    }
    temp_r0_4 = temp_r22 + 0xF;
    temp_r0_5 = temp_r20_2 + 0xF;
    temp_r7_2 = (temp_r0_4 / 16) * 0x10;
    temp_r0_6 = (temp_r0_5 / 16) * 0x10;
    temp_r22_2 = (temp_r0_6 * (((s32) (temp_r7_2 + 0x1F) / 32) << 5)) + ((((s32) (((temp_r0_5 / 2147483648) & 1) + temp_r0_6) >> 1) * (((s32) (((s32) (((temp_r0_4 / 2147483648) & 1) + temp_r7_2) >> 1) + 0x1F) / 32) << 5) * 2) + 0x20);
    if ((s32) M2C_FIELD(&lbl_8037F040, s32 *, 0) != 0) {
        if (((s32) M2C_FIELD(&lbl_8037F040, s32 *, 0) < (s32) (temp_r19_2 + 2)) || ((s32) M2C_FIELD(&lbl_8037F040, s32 *, 4) < temp_r22_2)) {
            var_r26 = -1;
        } else {
            var_r3_3 = (u8 *)&lbl_8037F040 + 8;
            var_r4_2 = &sp10;
            var_ctr = temp_r19_2;
            if (temp_r19_2 > 0) {
                do {
                    *var_r4_2 = M2C_FIELD(var_r3_3, u32 *, 8);
                    if ((u32) *var_r4_2 == 0U) {
                        var_r26 = -1;
                    }
                    var_r3_3 += 4;
                    var_r4_2 += 4;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
        }
    } else {
        var_r20 = &sp10;
        var_r23 = 0;
loop_64:
        if (var_r23 < temp_r19_2) {
            if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
                var_r3_4 = 0U;
            } else if (temp_r22_2 < 0) {
                var_r3_4 = 0U;
            } else {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
                    if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r22_2) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                        var_r3_4 = 0U;
                    } else {
                        var_r3_4 = M2C_FIELD(arg0, u32 *, 0x208);
                        M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_4 + temp_r22_2);
                        M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r22_2);
                    }
                } else {
                    temp_r3_7 = (int *)(fn_801E420C());
                    var_r3_4 = M2C_FIELD(temp_r3_7, u32 (**)(s32, s32), 0x28)(M2C_FIELD(temp_r3_7, s32 *, 0x30), temp_r22_2);
                }
                if (var_r3_4 != 0U) {
                    M2C_FIELD(arg0 + ((M2C_FIELD(arg0, s32 *, 0x210) * 4) + 0x214), M2C_UNK *, 0) = var_r3_4;
                    M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
                }
            }
            *var_r20 = var_r3_4;
            if ((u32) *var_r20 == 0U) {
                var_r26 = -1;
            }
            var_r20 += 4;
            var_r23 += 1;
            goto loop_64;
        }
    }
    if ((temp_r21 != 4) && (temp_r21 < 4)) {
        if (2 > temp_r21) {
            goto block_71;
        }
        var_r0_2 = 0;
    } else {
block_71:
        var_r0_2 = 1;
    }
    if (var_r0_2 == 1) {
        temp_r19_3 = M2C_FIELD(&lbl_8037F040, s32 *, 0x48);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
            var_r3_5 = 0U;
        } else if (temp_r19_3 < 0) {
            var_r3_5 = 0U;
        } else {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
                if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r19_3) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                    var_r3_5 = 0U;
                } else {
                    var_r3_5 = M2C_FIELD(arg0, u32 *, 0x208);
                    M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_5 + temp_r19_3);
                    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r19_3);
                }
            } else {
                temp_r3_8 = (int *) (fn_801E420C());
                var_r3_5 = M2C_FIELD(temp_r3_8, u32 (**)(s32, s32), 0x28)(M2C_FIELD(temp_r3_8, s32 *, 0x30), temp_r19_3);
            }
            if (var_r3_5 != 0U) {
                M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_5;
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
            }
        }
        var_r20_2 = var_r3_5;
        temp_r19_4 = M2C_FIELD(&lbl_8037F040, s32 *, 0x4C);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
            var_r3_6 = 0U;
        } else if (temp_r19_4 < 0) {
            var_r3_6 = 0U;
        } else {
            if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
                if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r19_4) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                    var_r3_6 = 0U;
                } else {
                    var_r3_6 = M2C_FIELD(arg0, u32 *, 0x208);
                    M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_6 + temp_r19_4);
                    M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + temp_r19_4);
                }
            } else {
                temp_r3_9 = (int *) (fn_801E420C());
                var_r3_6 = M2C_FIELD(temp_r3_9, u32 (**)(s32, s32), 0x28)(M2C_FIELD(temp_r3_9, s32 *, 0x30), temp_r19_4);
            }
            if (var_r3_6 != 0U) {
                M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_6;
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
            }
        }
        var_r19 = var_r3_6;
    } else {
        var_r20_2 = 0U;
        var_r19 = 0U;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
        var_r25 = 0U;
    } else {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x800) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                var_r3_7 = 0U;
            } else {
                var_r3_7 = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_7 + 0x800);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x800);
            }
        } else {
            temp_r3_10 = (int *) (fn_801E420C());
            var_r3_7 = M2C_FIELD(temp_r3_10, u32 (**)(s32, M2C_UNK), 0x28)(M2C_FIELD(temp_r3_10, s32 *, 0x30), 0x800);
        }
        if (var_r3_7 != 0U) {
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_7;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
        }
        var_r25 = var_r3_7;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
        var_r24 = 0U;
    } else if (0x4000 < 0) {
        var_r24 = 0U;
    } else {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x4000) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                var_r3_8 = 0U;
            } else {
                var_r3_8 = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_8 + 0x4000);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x4000);
            }
        } else {
            temp_r3_11 = (int *) (fn_801E420C());
            var_r3_8 = M2C_FIELD(temp_r3_11, u32 (**)(s32, M2C_UNK), 0x28)(M2C_FIELD(temp_r3_11, s32 *, 0x30), 0x4000);
        }
        if (var_r3_8 != 0U) {
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_8;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
        }
        var_r24 = var_r3_8;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
        var_r23_2 = 0U;
    } else if (0 > 0x700) {
        var_r23_2 = 0U;
    } else {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x700) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                var_r3_9 = 0U;
            } else {
                var_r3_9 = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_9 + 0x700);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x700);
            }
        } else {
            temp_r3_12 = (int *) (fn_801E420C());
            var_r3_9 = M2C_FIELD(temp_r3_12, u32 (**)(s32, M2C_UNK), 0x28)(M2C_FIELD(temp_r3_12, s32 *, 0x30), 0x700);
        }
        if (var_r3_9 != 0U) {
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_9;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
        }
        var_r23_2 = var_r3_9;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x210) >= 0x20) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x6C), ((s32)0));
        var_r22 = 0U;
    } else {
        if ((u32) M2C_FIELD(arg0, u32 *, 0x200) != 0U) {
            if ((u32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x100) > (u32) M2C_FIELD(arg0, u32 *, 0x204)) {
                var_r3_10 = 0U;
            } else {
                var_r3_10 = M2C_FIELD(arg0, u32 *, 0x208);
                M2C_FIELD(arg0, u32 *, 0x208) = (u32) (var_r3_10 + 0x100);
                M2C_FIELD(arg0, s32 *, 0x20C) = (s32) (M2C_FIELD(arg0, s32 *, 0x20C) + 0x100);
            }
        } else {
            temp_r3_13 = (int *) (fn_801E420C());
            var_r3_10 = M2C_FIELD(temp_r3_13, u32 (**)(s32, M2C_UNK), 0x28)(M2C_FIELD(temp_r3_13, s32 *, 0x30), 0x100);
        }
        if (var_r3_10 != 0U) {
            M2C_FIELD((arg0 + (M2C_FIELD(arg0, s32 *, 0x210) * 4)), u32 *, 0x214) = var_r3_10;
            M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) + 1);
        }
        var_r22 = var_r3_10;
    }
    if ((var_r28 == 0U) || (var_r27 == 0U) || (temp_ret != 0) || (var_r26 != 0) || (var_r25 == 0U) || (var_r24 == 0U) || (var_r22 == 0U) || (var_r23_2 == 0U)) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x444), ((s32)0));
        var_r17 = 0;
        do {
            temp_r18_2 = ((0x1F - var_r17) * 4) + 0x214;
            temp_r16 = M2C_FIELD(arg0 + temp_r18_2, M2C_UNK *, 0);
            if (temp_r16 != 0U) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x200) == 0U) {
                    temp_r3_14 = (int *) (fn_801E420C());
                    M2C_FIELD(temp_r3_14, M2C_UNK (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_14, s32 *, 0x30), temp_r16);
                }
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) - 1);
                M2C_FIELD(arg0 + temp_r18_2, M2C_UNK *, 0) = 0;
            }
            var_r17 += 1;
        } while (var_r17 < 0x20);
        return 0U;
    }
    if ((temp_r21 != 4) && (temp_r21 < 4)) {
        if (temp_r21 < 2) {
            goto block_162;
        }
        var_r0_3 = 0;
    } else {
block_162:
        var_r0_3 = 1;
    }
    if ((var_r0_3 == 1) && ((var_r20_2 == 0U) || (var_r19 == 0U))) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x460), ((s32)0));
        var_r17_2 = 0;
        do {
            temp_r18_3 = ((0x1F - var_r17_2) * 4) + 0x214;
            temp_r16_2 = M2C_FIELD(arg0 + temp_r18_3, M2C_UNK *, 0);
            if (temp_r16_2 != 0U) {
                if ((u32) M2C_FIELD(arg0, u32 *, 0x200) == 0U) {
                    temp_r3_15 = (int *) (fn_801E420C());
                    M2C_FIELD(temp_r3_15, M2C_UNK (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_15, s32 *, 0x30), temp_r16_2);
                }
                M2C_FIELD(arg0, s32 *, 0x210) = (s32) (M2C_FIELD(arg0, s32 *, 0x210) - 1);
                M2C_FIELD(temp_r18_3 + arg0, M2C_UNK *, 0) = 0;
            }
            var_r17_2 += 1;
        } while (var_r17_2 < 0x20);
        return 0U;
    }
    temp_r6_3 = (u8 *)&lbl_802981A8 + 0x110;
    M2C_FIELD(&lbl_8037F040, s32 *, 0x68) = (s32) ((var_r27 + 0x3F) & 0xFFFFFFC0);
    temp_r4_2 = (u8 *)&lbl_802981A8 + 0x134;
    temp_r3_16 = M2C_FIELD(arg1, u32 *, 8);
    temp_r0_7 = M2C_FIELD(arg1, u32 *, 0xC);
    M2C_FIELD(temp_r6_3, u32 *, 8) = temp_r3_16;
    M2C_FIELD(temp_r6_3, u32 *, 0xC) = temp_r0_7;
    M2C_FIELD(&lbl_802981A8, s32 *, 0x110) = (s32) (((s32) (((s32) ((temp_r3_16 >> 0x1FU) + temp_r3_16) >> 1) + 0x1F) / 32) << 5);
    M2C_FIELD(temp_r6_3, s32 *, 4) = (s32) ((s32) ((temp_r0_7 >> 0x1FU) + temp_r0_7) >> 1);
    M2C_FIELD(temp_r6_3, s32 *, 0x10) = 0;
    M2C_FIELD(temp_r6_3, u32 *, 0x14) = temp_r3_16;
    M2C_FIELD(temp_r6_3, u32 *, 0x18) = temp_r0_7;
    M2C_FIELD(temp_r6_3, s32 *, 0x1C) = temp_r18;
    M2C_FIELD(temp_r6_3, s32 *, 0x20) = 0;
    M2C_FIELD(temp_r4_2, u32 *, 8) = var_r20_2;
    M2C_FIELD(temp_r4_2, u32 *, 0x18) = var_r19;
    switch (temp_r21) {                             /* switch 1; irregular */
    case 1:                                         /* switch 1 */
        temp_r4_3 = (u8 *)&lbl_802981A8 + 0x40;
        M2C_STRUCT_COPY((s32) &sp4C + 4, (s32) 4 + temp_r4_3, 0x40);
        M2C_FIELD((&sp4C + 0x40), s32 *, 4) = (s32) M2C_FIELD((temp_r4_3 + 0x40), s32 *, 4);
        M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) M2C_FIELD(&lbl_8037F040, s32 *, 0x68);
        M2C_FIELD(arg0, s32 *, 0x1DC) = (s32) (M2C_FIELD(&lbl_8037F040, s32 *, 0x64) - M2C_FIELD(&lbl_802981A8, s32 *, 0x150));
        M2C_FIELD(arg0, s32 *, 0x1E0) = (s32) M2C_FIELD(&lbl_802981A8, s32 *, 0x150);
        break;
    case 2:                                         /* switch 1 */
        temp_r4_4 = (u8 *)&lbl_802981A8 + 0x84;
        M2C_STRUCT_COPY((s32) &sp4C + 4, (s32) temp_r4_4 + 4, 0x40);
        M2C_FIELD((&sp4C + 0x40), s32 *, 4) = (s32) M2C_FIELD((temp_r4_4 + 0x40), s32 *, 4);
        M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) M2C_FIELD(&lbl_8037F040, s32 *, 0x68);
        M2C_FIELD(arg0, s32 *, 0x1DC) = (s32) (M2C_FIELD(&lbl_8037F040, s32 *, 0x64) - 0x800);
        M2C_FIELD(arg0, s32 *, 0x1E0) = 0x800;
        break;
    case 3:                                         /* switch 1 */
        temp_r4_5 = (u8 *)&lbl_802981A8 + 0xC8;
        M2C_STRUCT_COPY((s32) &sp4C + 4, (s32) temp_r4_5 + 4, 0x40);
        M2C_FIELD((&sp4C + 0x40), s32 *, 4) = (s32) M2C_FIELD((temp_r4_5 + 0x40), s32 *, 4);
        M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) M2C_FIELD(&lbl_8037F040, s32 *, 0x68);
        M2C_FIELD(arg0, s32 *, 0x1DC) = (s32) (M2C_FIELD(&lbl_8037F040, s32 *, 0x64) - M2C_FIELD(&lbl_802981A8, s32 *, 0x150));
        M2C_FIELD(arg0, s32 *, 0x1E0) = (s32) M2C_FIELD(&lbl_802981A8, s32 *, 0x150);
        break;
    }
    sp78 = M2C_FIELD(&lbl_802981A8, s32 *, 0x150);
    if ((s32) M2C_FIELD(&lbl_8037F040, s32 *, 0x60) != 0) {
        M2C_FIELD(&lbl_8037F040, s32 *, 0x60) = (s32) (M2C_FIELD(&lbl_8037F040, s32 *, 0x60) - (M2C_FIELD(&lbl_8037F040, s32 *, 0x60) % M2C_FIELD(&lbl_802981A8, s32 *, 0x150)));
    }
    temp_r0_8 = M2C_FIELD(arg1, s32 *, 0x24);
    switch (temp_r0_8) {                            /* switch 2; irregular */
    case 0:                                         /* switch 2 */
        var_r9 = 3;
        break;
    case 1:                                         /* switch 2 */
        var_r9 = 1;
        break;
    case 2:                                         /* switch 2 */
        var_r9 = 2;
        break;
    case 3:                                         /* switch 2 */
        var_r9 = 3;
        break;
    default:                                        /* switch 2 */
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x41C), M2C_FIELD(&lbl_802981A8, s32 *, 0x150));
        var_r9 = 3;
        break;
    }
    sp60 = M2C_FIELD(&lbl_8037F040, s32 *, 0x58);
    sp54 = var_r28;
    sp58 = M2C_FIELD(&lbl_8037F040, s32 *, 0x60);
    sp5C = M2C_FIELD(&lbl_8037F040, s32 *, 0x5C);
    sp7C = temp_r18;
    sp80 = sp94;
    sp84 = temp_r17;
    *((s32 *) &sp88) = var_r9;
    *((s32 *) &sp8C) = var_r24;
    sp90 = 0x4000;
    fn_801D5DC8((u8 *)&lbl_802981A8 + 0x110, &sp8, &sp10, 0x4000, M2C_FIELD(&lbl_8037F040, s32 *, 0x5C), M2C_FIELD(&lbl_8037F040, s32 *, 0x60));
    if (temp_r21 != 1) {
        if (temp_r21 >= 1) {

        }
    } else {
        fn_801CBF9C((u8 *)&lbl_802981A8 + 0x134);
    }
    /* add `extern f32 fn_801D76D0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_801D76D0((u32) &sp50, 0U);
    if (temp_r3 == 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x47C), (s32) (u32) (u64) fn_801E3E14(-0x131));
        return 0U;
    }
    if (fn_801CEA70((void *) temp_r3, (s32) fn_801E3C5C, (s32) arg0) != 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x4A8), (s32) (u32) (u64) fn_801E3E14(-0x12F));
        return 0U;
    }
    M2C_FIELD(arg0, u32 *, 0x1B8) = var_r22;
    M2C_FIELD(arg0, s32 *, 0x1BC) = 0x100;
    M2C_FIELD(arg0, u32 *, 0x180) = var_r25;
    M2C_FIELD(arg0, s32 *, 0x184) = 0x40;
    M2C_FIELD(arg0, s32 *, 0x188) = 0;
    M2C_FIELD(arg0, s32 *, 0x18C) = 0;
    M2C_FIELD(arg0, s32 *, 0x164) = (s32) (var_r25 + 0x40);
    M2C_FIELD(arg0, s32 *, 0x168) = 0x7C0;
    M2C_FIELD(arg0, s32 *, 0x16C) = 0x40;
    M2C_FIELD(arg0, s32 *, 0x17C) = (s32) (arg0 + 0x164);
    return temp_r3;
}
