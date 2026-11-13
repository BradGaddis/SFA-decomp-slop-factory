#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025F220;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802D7E28;
__declspec(section ".data") extern M2C_UNK lbl_802D7E38;
extern s32 lbl_80385B14;
extern const f32 lbl_8038A21C;
extern const f32 lbl_8038A220;
extern const f32 lbl_8038A224;
extern const f32 lbl_8038A228;
extern const f32 lbl_8038A22C;
extern const f32 lbl_8038A230;
extern const f32 lbl_8038A234;
extern const f32 lbl_8038A238;
extern f32 lbl_8038A23C;
extern f32 lbl_8038A240;
extern f32 lbl_8038A244;
extern const f32 lbl_8038A248;
extern const f32 lbl_8038A24C;
extern f32 lbl_8038A250;
extern f32 lbl_8038A254;

u32 fn_8010C850(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    M2C_UNK *var_r3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    f32 temp_f8_5;
    f32 temp_f8_6;
    f32 var_f30;
    s32 temp_r0;
    s32 temp_r23;
    s32 temp_r28;
    s32 temp_r4;
    s32 var_r22;
    s32 var_r29;
    s32 var_r29_2;
    u32 temp_r21;
    void *temp_r26;
    void *temp_r27;
    void *temp_r29;
    void *temp_r5;
    void *temp_r8;
    void *temp_r8_2;
    void *temp_r8_3;

    u32 saved_reg_f30;
    var_f30 = saved_reg_f30;
    var_r3 = &lbl_802A2E54;
    *((s32 *) &temp_r23) = lbl_80385B14;
    temp_r21 = arg0 + 0x40;
    if ((u8) M2C_FIELD(&lbl_802A2E54, u8 *, 1) == 1) {
        var_r3 = &lbl_802A2B60;
        temp_r0 = M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x10;
        temp_r4 = M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x40;
        if (temp_r0 == 0) {
            if (temp_r4 != 0) {
                return (u32) &lbl_802A2B60;
            }
            if (temp_r0 == 0) {
                if (temp_r4 != 0) {
                    return (u32) &lbl_802A2B60;
                }
                if (temp_r0 == 0) {
                    if (temp_r4 != 0) {
                        return (u32) &lbl_802A2B60;
                    }
                    if (temp_r0 == 0) {
                        if (temp_r4 != 0) {
                            return (u32) &lbl_802A2B60;
                        }
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x168) == 0) {
                            if (temp_r23 < 4) {
                                temp_r29 = (void *) (arg0 + temp_r23);
                                if ((s8) M2C_FIELD(temp_r29, u8 *, 0x90) >= 2) {
                                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x153) == 2) {
                                            var_f30 = lbl_8038A224;
                                        }
                                    }
                                    temp_r28 = temp_r23 * 4;
                                    sp8 = lbl_8038A220;
                                    spC = lbl_8038A220;
                                    temp_r8 = (void *) (arg0 + temp_r28);
                                    sp10 = lbl_8038A220;
                                    sp14 = lbl_8038A220;
                                    sp18 = lbl_8038A220;
                                    fn_800FAE3C(M2C_FIELD(temp_r8, f32 *, 0xB4) + *((u8 *)&lbl_802D7E28 + temp_r28), M2C_FIELD(temp_r8, f32 *, 0xC4) + *((u8 *)&lbl_802D7E38 + temp_r28), lbl_8038A228, lbl_8038A22C, lbl_8038A230, lbl_8038A21C, lbl_8038A21C, lbl_8038A220);
                                    fn_8016F89C(temp_r21);
                                    temp_r5 = (void *) (temp_r28 + arg0);
                                    sp8 = lbl_8038A234;
                                    spC = lbl_8038A220;
                                    sp10 = lbl_8038A220;
                                    sp14 = lbl_8038A220;
                                    sp18 = lbl_8038A220;
                                    fn_800FAE3C(M2C_FIELD(temp_r5, f32 *, 0xD4) + *((u8 *)&lbl_802D7E28 + temp_r28), var_f30 + (M2C_FIELD(temp_r5, f32 *, 0xE4) + *((u8 *)&lbl_802D7E38 + temp_r28)), lbl_8038A228, lbl_8038A22C, lbl_8038A230, lbl_8038A21C, lbl_8038A21C, lbl_8038A220);
                                    fn_8016F89C(temp_r21);
                                    sp8 = lbl_8038A220;
                                    temp_r8_2 = (void *) (arg0 + temp_r28);
                                    spC = lbl_8038A220;
                                    sp10 = lbl_8038A220;
                                    sp14 = lbl_8038A220;
                                    sp18 = lbl_8038A220;
                                    fn_800FAE3C(M2C_FIELD(temp_r8_2, f32 *, 0xF4) + *((u8 *)&lbl_802D7E28 + temp_r28), M2C_FIELD(temp_r8_2, f32 *, 0x104) + *((u8 *)&lbl_802D7E38 + temp_r28), lbl_8038A238, lbl_8038A23C, lbl_8038A230, lbl_8038A21C, lbl_8038A21C, lbl_8038A220);
                                    fn_8016F89C(temp_r21);
                                    sp8 = lbl_8038A234;
                                    temp_r8_3 = (void *) (arg0 + temp_r28);
                                    spC = lbl_8038A220;
                                    sp10 = lbl_8038A220;
                                    sp14 = lbl_8038A220;
                                    sp18 = lbl_8038A220;
                                    fn_800FAE3C(M2C_FIELD(temp_r8_3, f32 *, 0x114) + *((u8 *)&lbl_802D7E28 + temp_r28), var_f30 + (M2C_FIELD(temp_r8_3, f32 *, 0x124) + *((u8 *)&lbl_802D7E38 + temp_r28)), lbl_8038A238, lbl_8038A23C, lbl_8038A230, lbl_8038A21C, lbl_8038A21C, lbl_8038A234);
                                    var_r3 = (int *) (fn_8016F89C(temp_r21));
                                    if ((s32) M2C_FIELD(temp_r29, u8 *, 0x90) == 4) {
                                        var_r3 = &lbl_8025F220;
                                        var_r22 = 0;
                                        temp_f31 = lbl_8038A21C;
                                        temp_r27 = (u8 *)&lbl_8025F220 + (temp_r23 * 0x10);
                                        temp_r26 = (void *) (arg0 + temp_r28);
                                        do {
                                            temp_f8 = M2C_FIELD(temp_r26, f32 *, 0x134);
                                            ((s32)0);
                                            if (temp_f8 == temp_f31) {
                                                sp8 = temp_f8;
                                                spC = lbl_8038A220;
                                                sp10 = lbl_8038A220;
                                                sp14 = lbl_8038A220;
                                                sp18 = lbl_8038A220;
                                                fn_800FAE3C(lbl_8038A240 + *((u8 *)&lbl_802D7E28 + temp_r28), lbl_8038A244 + *((u8 *)&lbl_802D7E38 + temp_r28), lbl_8038A248, lbl_8038A24C, lbl_8038A24C, temp_f31, temp_f31, temp_f8);
                                                M2C_FIELD(temp_r21, f32 *, 0x30) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                                                M2C_FIELD(temp_r21, f32 *, 0x34) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                                                M2C_FIELD(temp_r21, f32 *, 0x38) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r27, f32 *, 0xC);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r26, f32 *, 0x164);
                                                fn_8016F89C(temp_r21);
                                                temp_f8_2 = M2C_FIELD(temp_r26, f32 *, 0x134);
                                                sp8 = temp_f8_2;
                                                spC = lbl_8038A220;
                                                sp10 = lbl_8038A220;
                                                sp14 = lbl_8038A220;
                                                sp18 = lbl_8038A220;
                                                fn_800FAE3C(lbl_8038A250 + *((u8 *)&lbl_802D7E28 + temp_r28), var_f30 + (lbl_8038A254 + *((u8 *)&lbl_802D7E38 + temp_r28)), lbl_8038A248, lbl_8038A24C, lbl_8038A24C, lbl_8038A21C, lbl_8038A21C, temp_f8_2);
                                                M2C_FIELD(temp_r21, f32 *, 0x30) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                                                M2C_FIELD(temp_r21, f32 *, 0x34) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                                                M2C_FIELD(temp_r21, f32 *, 0x38) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r27, f32 *, 0xC);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r26, f32 *, 0x164);
                                                var_r3 = (int *) (fn_8016F89C(temp_r21));
                                            }
                                            var_r22 += 1;
                                        } while (var_r22 < 4);
                                        var_r29 = 0;
                                        temp_f31_2 = lbl_8038A21C;
                                        do {
                                            temp_f8_3 = M2C_FIELD(temp_r26, f32 *, 0x144);
                                            ((s32)0);
                                            if (temp_f8_3 == temp_f31_2) {
                                                sp8 = temp_f8_3;
                                                spC = lbl_8038A220;
                                                sp10 = lbl_8038A220;
                                                sp14 = lbl_8038A220;
                                                sp18 = lbl_8038A220;
                                                fn_800FAE3C(lbl_8038A240 + *((u8 *)&lbl_802D7E28 + temp_r28), lbl_8038A244 + *((u8 *)&lbl_802D7E38 + temp_r28), lbl_8038A248, lbl_8038A24C, lbl_8038A24C, temp_f31_2, temp_f31_2, temp_f8_3);
                                                M2C_FIELD(temp_r21, f32 *, 0x30) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                                                M2C_FIELD(temp_r21, f32 *, 0x34) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                                                M2C_FIELD(temp_r21, f32 *, 0x38) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r27, f32 *, 0xC);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r26, f32 *, 0x174);
                                                fn_8016F89C(temp_r21);
                                                temp_f8_4 = M2C_FIELD(temp_r26, f32 *, 0x144);
                                                sp8 = temp_f8_4;
                                                spC = lbl_8038A220;
                                                sp10 = lbl_8038A220;
                                                sp14 = lbl_8038A220;
                                                sp18 = lbl_8038A220;
                                                fn_800FAE3C(lbl_8038A250 + *((u8 *)&lbl_802D7E28 + temp_r28), var_f30 + (lbl_8038A254 + *((u8 *)&lbl_802D7E38 + temp_r28)), lbl_8038A248, lbl_8038A24C, lbl_8038A24C, lbl_8038A21C, lbl_8038A21C, temp_f8_4);
                                                M2C_FIELD(temp_r21, f32 *, 0x30) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                                                M2C_FIELD(temp_r21, f32 *, 0x34) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                                                M2C_FIELD(temp_r21, f32 *, 0x38) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r27, f32 *, 0xC);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r26, f32 *, 0x174);
                                                var_r3 = (int *) (fn_8016F89C(temp_r21));
                                            }
                                            var_r29 += 1;
                                        } while (var_r29 < 4);
                                        var_r29_2 = 0;
                                        temp_f31_3 = lbl_8038A21C;
                                        do {
                                            temp_f8_5 = M2C_FIELD(temp_r26, f32 *, 0x154);
                                            ((s32)0);
                                            if (temp_f8_5 == temp_f31_3) {
                                                sp8 = temp_f8_5;
                                                spC = lbl_8038A220;
                                                sp10 = lbl_8038A220;
                                                sp14 = lbl_8038A220;
                                                sp18 = lbl_8038A220;
                                                fn_800FAE3C(lbl_8038A240 + *((u8 *)&lbl_802D7E28 + temp_r28), lbl_8038A244 + *((u8 *)&lbl_802D7E38 + temp_r28), lbl_8038A248, lbl_8038A24C, lbl_8038A24C, temp_f31_3, temp_f31_3, temp_f8_5);
                                                M2C_FIELD(temp_r21, f32 *, 0x30) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                                                M2C_FIELD(temp_r21, f32 *, 0x34) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                                                M2C_FIELD(temp_r21, f32 *, 0x38) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r27, f32 *, 0xC);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r26, f32 *, 0x184);
                                                fn_8016F89C(temp_r21);
                                                temp_f8_6 = M2C_FIELD(temp_r26, f32 *, 0x154);
                                                sp8 = temp_f8_6;
                                                spC = lbl_8038A220;
                                                sp10 = lbl_8038A220;
                                                sp14 = lbl_8038A220;
                                                sp18 = lbl_8038A220;
                                                fn_800FAE3C(lbl_8038A250 + *((u8 *)&lbl_802D7E28 + temp_r28), var_f30 + (lbl_8038A254 + *((u8 *)&lbl_802D7E38 + temp_r28)), lbl_8038A248, lbl_8038A24C, lbl_8038A24C, lbl_8038A21C, lbl_8038A21C, temp_f8_6);
                                                M2C_FIELD(temp_r21, f32 *, 0x30) = (f32) M2C_FIELD(temp_r27, f32 *, 0);
                                                M2C_FIELD(temp_r21, f32 *, 0x34) = (f32) M2C_FIELD(temp_r27, f32 *, 4);
                                                M2C_FIELD(temp_r21, f32 *, 0x38) = (f32) M2C_FIELD(temp_r27, f32 *, 8);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r27, f32 *, 0xC);
                                                M2C_FIELD(temp_r21, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r26, f32 *, 0x184);
                                                var_r3 = (int *) (fn_8016F89C(temp_r21));
                                            }
                                            var_r29_2 += 1;
                                        } while (var_r29_2 < 4);
                                    }
                                }
                            }
                        }
                        /* Duplicate return node #32. Try simplifying control flow for better match */
                        return (u32) var_r3;
                    }
                    /* Duplicate return node #32. Try simplifying control flow for better match */
                    return (u32) var_r3;
                }
                /* Duplicate return node #32. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
            /* Duplicate return node #32. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        /* Duplicate return node #32. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
