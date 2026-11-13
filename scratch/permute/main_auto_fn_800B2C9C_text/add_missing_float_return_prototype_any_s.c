#include "types.h"

u32 fn_800C2AC8(u32, f64);                          /* extern */
M2C_UNK memcpy(u32 *, s32);                         /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;
__declspec(section ".data") extern u32 lbl_802D2510;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern void *lbl_80386068;
extern M2C_UNK *lbl_80386118;
extern s32 lbl_80386124;
extern s32 lbl_80386128;
extern const f32 lbl_80388FE4;
extern const f32 lbl_80388FE8;
extern const f32 lbl_80388FEC;
extern const f32 lbl_80388FF0;
extern const f32 lbl_80388FF4;
extern const f32 lbl_80388FFC;
extern const f32 lbl_80389000;
extern const f32 lbl_8038900C;
extern f32 lbl_80389014;
extern const f32 lbl_80389038;
extern const f32 lbl_80389054;
extern const f64 lbl_80389058;
extern const f32 lbl_80389068;
extern const f32 lbl_8038906C;
extern const f32 lbl_80389070;
extern f32 lbl_80389074;
extern const f32 lbl_80389078;
extern f32 lbl_8038907C;
extern f32 lbl_80389080;
extern f32 lbl_80389084;
extern const f32 lbl_80389088;

    extern M2C_UNK jumptable_80259F08;
u32 fn_800B2C9C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK (*temp_r12)();
    M2C_UNK *temp_r26;
    M2C_UNK *temp_r3_4;
    M2C_UNK *temp_r3_5;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_5;
    M2C_UNK *temp_r4_6;
    M2C_UNK *temp_r4_7;
    M2C_UNK *temp_r4_8;
    M2C_UNK *var_r3;
    f32 (*temp_r12_2)(M2C_UNK *);
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f5;
    f32 temp_ret_2;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r3_8;
    s32 temp_ret;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r27;
    s32 var_r28;
    s32 var_r4;
    s32 var_r7;
    s32 var_r8;
    u16 temp_r0_6;
    u16 temp_r0_9;
    u32 *var_r3_5;
    u32 temp_r3;
    u32 var_r29;
    u32 var_r6;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r3_3;
    u8 temp_r3_6;
    u8 temp_r3_7;
    u8 var_r3_2;
    u8 var_r3_3;
    u8 var_r3_4;
    void **var_r30;
    void **var_r9;
    void *temp_r3_2;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    u8 *var_r31;
    u8 *var_r5;

    var_r3 = &lbl_802A2B60;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x200) {
            temp_r26 = lbl_80386118;
            if (temp_r26 != NULL) {
                temp_r3_2 = M2C_FIELD(temp_r26, void **, 0x4C);
                if (temp_r3_2 != NULL) {
                    temp_r0 = M2C_FIELD(temp_r3_2, u8 *, 0xD);
                    if ((temp_r0 != 5) && (temp_r0 != 0)) {
                        M2C_FIELD(temp_r26, f32 *, 0x6C) = (f32) lbl_80388FE8;
                        if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) == 0U) {
                            fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
                        }
                        temp_r4 = M2C_FIELD(temp_r26, void **, 0x4C);
                        temp_r0_2 = M2C_FIELD(temp_r4, u8 *, 0xD);
                        if ((temp_r0_2 != 5) && (temp_r0_2 != 0)) {
                            temp_r3_3 = M2C_FIELD(temp_r4, u8 *, 0xE);
                            if (temp_r3_3 < 0xFFU) {
                                M2C_FIELD(temp_r4, u8 *, 0xE) = (u8) (temp_r3_3 + 1);
                            }
                        }
                        temp_r4_2 = M2C_FIELD(temp_r26, void **, 0x4C);
                        M2C_FIELD(temp_r4_2, f32 *, 0x18) = (f32) (s8) M2C_FIELD(temp_r4_2, u8 *, 0xC);
                        M2C_FIELD(M2C_FIELD(temp_r26, void **, 0x4C), u8 *, 0xD) = 4U;
                    }
                }
                temp_r4_3 = M2C_FIELD(temp_r26, void **, 0x4C);
                if (temp_r4_3 != NULL) {
                    var_r3_2 = 0;
                    if ((s8) M2C_FIELD(temp_r4_3, u8 *, 0xC) == -1) {
                        var_r3_2 = 5;
                    }
                    M2C_FIELD(temp_r4_3, u8 *, 0xD) = var_r3_2;
                    M2C_FIELD(temp_r26, void **, 0x4C) = NULL;
                }
                M2C_FIELD(temp_r26, f32 *, 0x3C) = (f32) lbl_80388FE8;
                M2C_FIELD(temp_r26, s16 *, 0x38) = 0;
                if (((s32) lbl_80386124 != 0) && ((M2C_UNK *) lbl_80386118 != NULL)) {
                    var_r9 = (void **) (lbl_80386118 + 0x40);
                    if (var_r9 != NULL) {
                        lbl_80386124 = 0;
                        var_r7 = 0;
                        var_r8 = 0;
loop_28:
                        if (var_r7 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                            var_r5 = *var_r9;
                            var_r6 = 0U;
loop_26:
                            if (var_r6 < (u32) *(var_r8 + (lbl_80386118 + 0x58))) {
                                if ((s32) M2C_FIELD(var_r5, u8 *, 0xD) != 1) {

                                } else {
                                    M2C_FIELD(var_r5, u8 *, 0xD) = 0U;
                                }
                                var_r6 += 1;
                                var_r5 += 0x20;
                                goto loop_26;
                            }
                            var_r8 += 4;
                            var_r7 += 1;
                            var_r9 += 4;
                            goto loop_28;
                        }
                    }
                }
                var_r3 = lbl_80386118;
                if (var_r3 != NULL) {
                    M2C_FIELD(var_r3, s32 *, 0x388) = 1;
                    return (u32) var_r3;
                }
                /* Duplicate return node #132. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
            /* Duplicate return node #132. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x388) == 0) {
            M2C_FIELD(arg0, f32 *, 0x3C) = (f32) (M2C_FIELD(arg0, f32 *, 0x3C) + lbl_80385B00);
            M2C_FIELD(arg0, f32 *, 0x6C) = (f32) (M2C_FIELD(arg0, f32 *, 0x6C) + lbl_80385B08);
            if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0xFFFFFFF7)) {
                temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(), 0x380);
                if (temp_r12 != NULL) {
                    temp_r12();
                }
            }
            var_f1 = M2C_BITWISE(f32, fn_800C1C1C(M2C_FIELD(arg0, u32 *, 0x40), M2C_FIELD(arg0, u32 *, 0x58), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            var_r28 = 0;
            var_r27 = 0;
            var_r30 = (void **) (lbl_80386118 + 0x40);
loop_56:
            if (var_r28 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                var_r31 = *var_r30;
                var_r29 = 0U;
loop_54:
                if (var_r29 < (u32) *(var_r27 + (lbl_80386118 + 0x58))) {
                    if ((u8) M2C_FIELD(var_r31, u8 *, 0xD) == 4) {
                        var_r3_3 = 0;
                        if ((s8) M2C_FIELD(var_r31, u8 *, 0xC) == -1) {
                            var_r3_3 = 5;
                        }
                        M2C_FIELD(var_r31, u8 *, 0xD) = var_r3_3;
                    } else {
                        temp_f2 = M2C_FIELD(var_r31, f32 *, 0x14);
                        ((s32)0);
                        if (temp_f2 == lbl_80388FE8) {
                            temp_f0 = temp_f2 - lbl_80385B08;
                            M2C_FIELD(var_r31, f32 *, 0x14) = temp_f0;
                            if (temp_f0 < lbl_80388FE8) {
                                var_r3_4 = 0;
                                M2C_FIELD(var_r31, f32 *, 0x14) = (f32) lbl_80389038;
                                if ((s8) M2C_FIELD(var_r31, u8 *, 0xC) == -1) {
                                    var_r3_4 = 5;
                                }
                                M2C_FIELD(var_r31, u8 *, 0xD) = var_r3_4;
                                var_r3_5 = &lbl_802D2510;
                                var_r4 = 0;
                                var_ctr = lbl_80386124;
                                if ((s32) lbl_80386124 > 0) {
loop_46:
                                    if ((u32) *var_r3_5 == (u32) var_r31) {
                                        memcpy(var_r3_5 + 4, ((lbl_80386124 - var_r4) - 1) * 4);
                                        lbl_80386124 -= 1;
                                    } else {
                                        var_r4 += 1;
                                        var_r3_5 += 4;
                                        var_ctr -= 1;
                                        if (var_ctr != 0) {
                                            goto loop_46;
                                        }
                                    }
                                }
                            }
                        }
                        temp_f1 = M2C_FIELD(var_r31, f32 *, 0x18);
                        ((s32)0);
                        if (temp_f1 == lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x18) = (f32) (temp_f1 - lbl_80385B08);
                        }
                        var_f1 = M2C_FIELD(var_r31, f32 *, 0x1C);
                        ((s32)0);
                        if (var_f1 == lbl_80388FE8) {
                            M2C_FIELD(var_r31, f32 *, 0x1C) = (f32) (var_f1 + lbl_80385B08);
                        }
                    }
                    var_r29 += 1;
                    var_r31 += 0x20;
                    goto loop_54;
                }
                var_r27 += 4;
                var_r28 += 1;
                var_r30 += 4;
                goto loop_56;
            }
            temp_r3_4 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
            if (temp_r3_4 != NULL) {
                temp_r0_3 = M2C_FIELD(temp_r3_4, u8 *, 0xD);
                if (temp_r0_3 < 4U) {
                    if (temp_r0_3 < 3U) {
                        var_r0 = 0;
                    } else if ((((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) != 0) && (temp_ret = fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)), var_f1 = M2C_BITWISE(f32, temp_ret), ((temp_ret == 0U) != 0))) || (((u8) M2C_FIELD(&lbl_802A2D0C, u8 *, 5) == 0) && (var_f1 = M2C_FIELD(lbl_80386118, f32 *, 0x3C), (var_f1 < lbl_80388FEC)))) {
                        var_r0 = 0;
                    } else {
                        var_r0 = 1;
                    }
                    if (var_r0 != 0) {
                        temp_r12_2 = M2C_FIELD(arg0, f32 (**)(M2C_UNK *), 0x384);
                        if (temp_r12_2 != NULL) {
                            var_f1 = temp_r12_2(M2C_FIELD(arg0, M2C_UNK **, 0x4C));
                        }
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, u16 *, 0x38) = 7U;
                        temp_r3_5 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                        if (temp_r3_5 != NULL) {
                            temp_r0_4 = M2C_FIELD(temp_r3_5, u8 *, 0xD);
                            if ((temp_r0_4 != 5) && (temp_r0_4 != 0)) {
                                M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_80388FE8;
                                if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) == 0U) {
                                    fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
                                }
                                temp_r4_4 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                                temp_r0_5 = M2C_FIELD(temp_r4_4, u8 *, 0xD);
                                if ((temp_r0_5 != 5) && (temp_r0_5 != 0)) {
                                    temp_r3_6 = M2C_FIELD(temp_r4_4, u8 *, 0xE);
                                    if (temp_r3_6 < 0xFFU) {
                                        M2C_FIELD(temp_r4_4, u8 *, 0xE) = (u8) (temp_r3_6 + 1);
                                    }
                                }
                                temp_r4_5 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                                var_f1 = (f32) lbl_80389058;
                                M2C_FIELD(temp_r4_5, f32 *, 0x18) = (f32) (s8) M2C_FIELD(temp_r4_5, u8 *, 0xC);
                                M2C_FIELD(M2C_FIELD(arg0, M2C_UNK **, 0x4C), u8 *, 0xD) = 4U;
                            }
                        }
                    }
                }
            }
            var_r3 = (int *) (fn_800C2AC8(arg0, (f64) var_f1));
            temp_r0_6 = M2C_FIELD(arg0, u16 *, 0x38);
            if (temp_r0_6 <= 0xCU) {
                var_r3 = &jumptable_80259F08;
                switch (temp_r0_6) {
                case 1:
                    M2C_FIELD(arg0, void **, 0x94) = (void *)0x10100020;
                    M2C_FIELD(arg0, u8 *, 0x70) = 0U;
                    M2C_FIELD(arg0, s8 *, 0x71) = 0;
                    M2C_FIELD(arg0, f32 *, 0x200) = (f32) (lbl_80388FEC + (f32) M2C_FIELD(arg0, u16 *, 0x72));
                    M2C_FIELD(arg0, f32 *, 0x204) = (f32) (lbl_80388FF0 + (f32) M2C_FIELD(arg0, u16 *, 0x74));
                    M2C_FIELD(arg0, f32 *, 0x230) = (f32) (lbl_80388FF4 + (lbl_80388FEC + (f32) M2C_FIELD(arg0, u16 *, 0x72)));
                    M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x200);
                    M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x204);
                    M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x208);
                    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x24C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x30C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg0, f32 *, 0x230);
                    M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg0, f32 *, 0x234);
                    M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(arg0, f32 *, 0x238);
                    M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x27C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x33C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x260);
                    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x264);
                    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x268);
                    M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x36C) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x290);
                    M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x294);
                    M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x298);
                    M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_80388FE8;
                    M2C_FIELD(arg0, u16 *, 0x38) = 2U;
                    var_r3 = (int *) (fn_80091E9C(0xA4U, 0U, 0U, 0U, lbl_80388FE4, lbl_80388FE8));
                    /* fallthrough */
                case 2:
                    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x3C);
                    ((s32)0);
                    if (temp_f1_2 == lbl_80389014) {
                        M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_80389000;
                        M2C_FIELD(arg0, f32 *, 0x24C) = (f32) lbl_80389000;
                        M2C_FIELD(arg0, f32 *, 0x27C) = (f32) lbl_80389000;
                        M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_80389000;
                        M2C_FIELD(arg0, f32 *, 0x200) = (f32) (lbl_80388FEC + (f32) M2C_FIELD(arg0, u16 *, 0x72));
                        M2C_FIELD(arg0, f32 *, 0x260) = (f32) M2C_FIELD(arg0, f32 *, 0x200);
                        var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u16 *, 0x74);
                        M2C_FIELD(arg0, f32 *, 0x204) = (f32) (lbl_80388FF0 + (f32)(u32) var_r3);
                        M2C_FIELD(arg0, u16 *, 0x38) = 3U;
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
                    } else {
                        M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (temp_f1_2 / lbl_80389014);
                    }
                    break;
                case 3:
                    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x3C);
                    if (temp_f1_3 > lbl_80389068) {
                        M2C_FIELD(arg0, f32 *, 0x200) = (f32) (lbl_80388FEC + (f32) M2C_FIELD(arg0, u16 *, 0x72));
                        M2C_FIELD(arg0, f32 *, 0x260) = (f32) M2C_FIELD(arg0, f32 *, 0x200);
                        var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u16 *, 0x74);
                        M2C_FIELD(arg0, f32 *, 0x204) = (f32) (lbl_8038906C + (lbl_80388FF0 + (f32)(u32) var_r3));
                        M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x200);
                        M2C_FIELD(arg0, f32 *, 0x144) = (f32) M2C_FIELD(arg0, f32 *, 0x204);
                        M2C_FIELD(arg0, f32 *, 0x148) = (f32) M2C_FIELD(arg0, f32 *, 0x208);
                        M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg0, f32 *, 0x230);
                        M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg0, f32 *, 0x234);
                        M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(arg0, f32 *, 0x238);
                        M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(arg0, f32 *, 0x260);
                        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(arg0, f32 *, 0x264);
                        M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(arg0, f32 *, 0x268);
                        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) M2C_FIELD(arg0, f32 *, 0x290);
                        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) M2C_FIELD(arg0, f32 *, 0x294);
                        M2C_FIELD(arg0, f32 *, 0x1D8) = (f32) M2C_FIELD(arg0, f32 *, 0x298);
                        M2C_FIELD(arg0, u16 *, 0x38) = 4U;
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
                    } else {
                        var_r3 = (M2C_UNK *) M2C_FIELD(arg0, u16 *, 0x72);
                        M2C_FIELD(arg0, f32 *, 0x200) = (f32) (lbl_80388FEC + (f32)(u32) var_r3);
                        M2C_FIELD(arg0, f32 *, 0x260) = (f32) M2C_FIELD(arg0, f32 *, 0x200);
                        M2C_FIELD(arg0, f32 *, 0x204) = (f32) ((lbl_8038906C * (temp_f1_3 / lbl_80389068)) + (lbl_80388FF0 + (f32) M2C_FIELD(arg0, u16 *, 0x74)));
                    }
                    break;
                case 4:
                    ((s32)0);
                    if (M2C_FIELD(arg0, f32 *, 0x3C) == lbl_80389068) {
                        M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (lbl_80388FEC + M2C_FIELD(arg0, f32 *, 0x200));
                        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (lbl_80389070 + M2C_FIELD(arg0, f32 *, 0x204));
                        M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x170) = (f32) (lbl_80388FEC + M2C_FIELD(arg0, f32 *, 0x230));
                        M2C_FIELD(arg0, f32 *, 0x174) = (f32) (lbl_80389070 + M2C_FIELD(arg0, f32 *, 0x234));
                        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) (lbl_80388FEC + M2C_FIELD(arg0, f32 *, 0x260));
                        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) (lbl_80389070 + M2C_FIELD(arg0, f32 *, 0x264));
                        M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) (lbl_80388FEC + M2C_FIELD(arg0, f32 *, 0x290));
                        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) (lbl_80389070 + M2C_FIELD(arg0, f32 *, 0x294));
                        var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                        M2C_FIELD(arg0, u16 *, 0x38) = (u16) M2C_FIELD(var_r3, u8 *, 0xA);
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
                    } else {
                        M2C_FIELD(arg0, s8 *, 0x71) = 0xFF;
                        temp_f3 = M2C_FIELD(arg0, f32 *, 0x3C) / lbl_80389068;
                        M2C_FIELD(arg0, f32 *, 0x15C) = temp_f3;
                        temp_f1_4 = lbl_80388FEC * temp_f3;
                        temp_f2_2 = lbl_80389070 * temp_f3;
                        M2C_FIELD(arg0, f32 *, 0x140) = (f32) (M2C_FIELD(arg0, f32 *, 0x200) + temp_f1_4);
                        M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x204) + temp_f2_2);
                        M2C_FIELD(arg0, f32 *, 0x18C) = temp_f3;
                        M2C_FIELD(arg0, f32 *, 0x170) = (f32) (M2C_FIELD(arg0, f32 *, 0x230) + temp_f1_4);
                        M2C_FIELD(arg0, f32 *, 0x174) = (f32) (M2C_FIELD(arg0, f32 *, 0x234) + temp_f2_2);
                        M2C_FIELD(arg0, f32 *, 0x1BC) = temp_f3;
                        M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) (M2C_FIELD(arg0, f32 *, 0x260) + temp_f1_4);
                        M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) (M2C_FIELD(arg0, f32 *, 0x264) + temp_f2_2);
                        M2C_FIELD(arg0, f32 *, 0x1EC) = temp_f3;
                        M2C_FIELD(arg0, f32 *, 0x1D0) = (f32) (M2C_FIELD(arg0, f32 *, 0x290) + temp_f1_4);
                        M2C_FIELD(arg0, f32 *, 0x1D4) = (f32) (M2C_FIELD(arg0, f32 *, 0x294) + temp_f2_2);
                    }
                    break;
                case 5:
                    ((s32)0);
                    if (M2C_FIELD(arg0, f32 *, 0x3C) == lbl_80389054) {
                        M2C_FIELD(arg0, void **, 0x94) = (void *)0x10100020;
                        M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x190) = (f32) lbl_80388FF4;
                        M2C_FIELD(arg0, f32 *, 0x194) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) lbl_80388FFC;
                        M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_80388FF4;
                        M2C_FIELD(arg0, f32 *, 0x1F4) = (f32) lbl_80388FFC;
                        var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                        M2C_FIELD(arg0, u16 *, 0x38) = (u16) M2C_FIELD(var_r3, u8 *, 0xA);
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
                    } else {
                        var_r3 = (M2C_UNK *)0x10000000U;
                        M2C_FIELD(arg0, void **, 0x94) = (void *) ((M2C_UNK *)0x10000000U + 2);
                        M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_80389054;
                        M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x190) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x194) = (f32) lbl_80389054;
                        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1C4) = (f32) lbl_80389054;
                        M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1F0) = (f32) lbl_80388FE4;
                        M2C_FIELD(arg0, f32 *, 0x1F4) = (f32) lbl_80389054;
                    }
                    break;
                case 6:
                    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x3C);
                    ((s32)0);
                    if (temp_f1_5 == lbl_80389014) {
                        M2C_FIELD(arg0, f32 *, 0xC4) = (f32) lbl_80388FE8;
                        var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                        if (var_r3 != NULL) {
                            temp_r0_7 = M2C_FIELD(var_r3, u8 *, 0xD);
                            if ((temp_r0_7 != 5) && (temp_r0_7 != 0)) {
                                M2C_FIELD(arg0, f32 *, 0x6C) = (f32) lbl_80388FE8;
                                if (fn_800C3AB8(M2C_FIELD(lbl_80386068, s32 *, 0x3C)) == 0U) {
                                    fn_800C3AF8(M2C_FIELD(lbl_80386068, s32 *, 0x3C));
                                }
                                temp_r4_6 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                                temp_r0_8 = M2C_FIELD(temp_r4_6, u8 *, 0xD);
                                if ((temp_r0_8 != 5) && (temp_r0_8 != 0)) {
                                    temp_r3_7 = M2C_FIELD(temp_r4_6, u8 *, 0xE);
                                    if (temp_r3_7 < 0xFFU) {
                                        M2C_FIELD(temp_r4_6, u8 *, 0xE) = (u8) (temp_r3_7 + 1);
                                    }
                                }
                                temp_r4_7 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                                M2C_FIELD(temp_r4_7, f32 *, 0x18) = (f32) (s8) M2C_FIELD(temp_r4_7, u8 *, 0xC);
                                var_r3 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                                M2C_FIELD(var_r3, u8 *, 0xD) = 4U;
                            }
                        }
                        temp_r4_8 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
                        if (temp_r4_8 != NULL) {
                            var_r3 = NULL;
                            if ((s8) M2C_FIELD(temp_r4_8, u8 *, 0xC) == -1) {
                                var_r3 = (M2C_UNK *)5U;
                            }
                            M2C_FIELD(temp_r4_8, u8 *, 0xD) = (u8) var_r3;
                            M2C_FIELD(arg0, M2C_UNK **, 0x4C) = NULL;
                        }
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, u16 *, 0x38) = 0U;
                    } else {
                        M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (lbl_80388FE4 - (temp_f1_5 / lbl_80389014));
                    }
                    break;
                case 7:
                    ((s32)0);
                    if (M2C_FIELD(arg0, f32 *, 0x3C) == lbl_80389074) {
                        M2C_FIELD(arg0, s32 *, 0x80) = -1;
                        M2C_FIELD(arg0, u16 *, 0x38) = 6U;
                        M2C_FIELD(arg0, f32 *, 0x3C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x15C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x21C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x18C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x24C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x30C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x1BC) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x27C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x33C) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x1EC) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x2AC) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x36C) = (f32) lbl_80388FE8;
                        var_r3 = (int *) (fn_80091E9C(0xA5U, 0U, 0U, 0U, lbl_80388FE4, lbl_80388FE8));
                    } else {
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                        if ((u8) M2C_FIELD(arg0, u8 *, 0x70) < 0xFFU) {
                            var_f1_2 = (M2C_FIELD(arg0, f32 *, 0x3C) - lbl_80389078) / lbl_80389074;
                            if (var_f1_2 < lbl_80388FE8) {
                                var_f1_2 = lbl_80388FE8;
                            } else if (var_f1_2 > lbl_80388FE4) {
                                var_f1_2 = lbl_80388FE4;
                            }
                            M2C_FIELD(arg0, u8 *, 0x70) = (u8) (s32) (lbl_8038907C * var_f1_2);
                            M2C_FIELD(arg0, f32 *, 0x2DC) = (f32) (lbl_8038900C * ((f32) M2C_FIELD(arg0, u8 *, 0x70) / lbl_8038907C));
                            M2C_FIELD(arg0, f32 *, 0x30C) = (f32) (lbl_8038900C * ((f32) M2C_FIELD(arg0, u8 *, 0x70) / lbl_8038907C));
                            M2C_FIELD(arg0, f32 *, 0x33C) = (f32) (lbl_8038900C * ((f32) M2C_FIELD(arg0, u8 *, 0x70) / lbl_8038907C));
                            M2C_FIELD(arg0, f32 *, 0x36C) = (f32) (lbl_8038900C * ((f32) M2C_FIELD(arg0, u8 *, 0x70) / lbl_8038907C));
                        }
                        temp_r3_8 = (s32) ((lbl_80385B00 * (f32) ((0x10000 / (s32) lbl_80385AF4) / 6)) + (f32) lbl_80386128);
                        lbl_80386128 = temp_r3_8;
                        temp_f31 = fn_8015F068(temp_r3_8);
                        /* add `extern f32 fn_8015EFD0(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_ret_2 = fn_8015EFD0(lbl_80386128);
                        temp_f1_6 = temp_ret_2;
                        var_r3 = M2C_BITWISE(M2C_UNK *, (u32) ( temp_ret_2));
                        temp_f5 = (lbl_80389084 * -temp_f1_6) + lbl_80389080;
                        temp_f3_2 = (lbl_80389084 * temp_f31) + lbl_80389080;
                        temp_f1_7 = (lbl_80389084 * temp_f1_6) + lbl_80389080;
                        M2C_FIELD(arg0, f32 *, 0x2E0) = temp_f5;
                        temp_f0_2 = (lbl_80389084 * -temp_f31) + lbl_80389080;
                        M2C_FIELD(arg0, f32 *, 0x2E4) = temp_f3_2;
                        M2C_FIELD(arg0, f32 *, 0x310) = temp_f3_2;
                        M2C_FIELD(arg0, f32 *, 0x314) = temp_f1_7;
                        M2C_FIELD(arg0, f32 *, 0x340) = temp_f0_2;
                        M2C_FIELD(arg0, f32 *, 0x344) = temp_f5;
                        M2C_FIELD(arg0, f32 *, 0x370) = temp_f1_7;
                        M2C_FIELD(arg0, f32 *, 0x374) = temp_f0_2;
                    }
                    break;
                }
            }
            temp_r0_9 = M2C_FIELD(arg0, u16 *, 0x38);
            if ((s32) temp_r0_9 < 7) {
                if ((s32) temp_r0_9 != 4) {
                    return (u32) var_r3;
                }
                goto block_125;
            }
            if ((s32) temp_r0_9 < 0xD) {
block_125:
                temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x88);
                if (lbl_80388FE8 == temp_f0_3) {
                    temp_r3 = fn_8015F430() % 30;
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_r3 + 0x3C);
                    return temp_r3;
                }
                if (temp_f0_3 > lbl_80388FE8) {
                    temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x84) + lbl_80385B00;
                    M2C_FIELD(arg0, f32 *, 0x84) = temp_f1_8;
                    ((s32)0);
                    if (temp_f1_8 == M2C_FIELD(arg0, f32 *, 0x88)) {
                        M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_80388FE8;
                        M2C_FIELD(arg0, f32 *, 0x88) = (f32) lbl_80389088;
                        return (u32) var_r3;
                    }
                    /* Duplicate return node #132. Try simplifying control flow for better match */
                    return (u32) var_r3;
                }
                temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x84) - lbl_80385B00;
                M2C_FIELD(arg0, f32 *, 0x84) = temp_f1_9;
                ((s32)0);
                if (temp_f1_9 == M2C_FIELD(arg0, f32 *, 0x88)) {
                    M2C_FIELD(arg0, f32 *, 0x84) = (f32) lbl_80388FE8;
                    var_r3 = (M2C_UNK *) (fn_8015F430() % 30);
                    M2C_FIELD(arg0, f32 *, 0x88) = (f32)(u32) (var_r3 + 0x3C);
                }
                /* Duplicate return node #132. Try simplifying control flow for better match */
                return (u32) var_r3;
            }
            /* Duplicate return node #132. Try simplifying control flow for better match */
            return (u32) var_r3;
        }
        /* Duplicate return node #132. Try simplifying control flow for better match */
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
