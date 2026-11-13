#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8020B294;
__declspec(section ".data") extern M2C_UNK lbl_80223560;
__declspec(section ".data") extern M2C_UNK lbl_8022A870;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802BD0A0;
__declspec(section ".data") extern M2C_UNK lbl_802C0328;
extern M2C_UNK lbl_803853A0;
extern M2C_UNK lbl_803853A8;
extern void *lbl_80385DD0;
extern f32 lbl_80385E08;
extern s16 lbl_80385E2C;
extern u32 lbl_80385E98;
extern s16 lbl_80385EC8;
extern const f32 lbl_8038805C;
extern const f32 lbl_8038809C;

    extern M2C_UNK fn_800723E0;
void fn_8007323C(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    s32 sp68;
    s32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    s32 sp50;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    u32 sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp18;
    u8 *var_r22_4;
    s16 sp12;
    s16 sp10;
    M2C_UNK sp8;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    s16 temp_r25;
    s16 temp_r26;
    s16 temp_r30;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r3_5;
    s16 temp_r4_2;
    s16 temp_r4_4;
    s16 var_r22_5;
    s32 temp_r24;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r22_2;
    s32 var_r22_6;
    s32 var_r23;
    s32 var_r24;
    s32 var_r29;
    s32 var_r6_2;
    s32 var_r7;
    s8 *var_r6;
    u32 *var_r5_2;
    u32 temp_r3;
    u32 temp_r3_10;
    u32 temp_r3_2;
    u32 temp_r3_6;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 temp_r6;
    u32 temp_r6_2;
    u32 temp_r6_3;
    u8 *var_r5;
    u32 var_r3;
    void *temp_r22;
    void *temp_r22_2;
    void *temp_r24_2;
    void *temp_r25_2;
    void *temp_r26_2;
    u8 *temp_r31;
    void *temp_r3_11;
    void *temp_r3_7;
    void *temp_r3_9;
    u8 *temp_r4_3;
    u8 *var_r22;
    u8 *var_r22_3;
    s16 sp14;
    u8 *var_r23_2;
    u8 *var_r24_2;
    u8 *var_r25;
    u8 *var_r4;
    u32 var_r23_3;
    u8 *var_r9;

    u8 *sp20;
    u8 *sp1C;
    temp_r31 = (unsigned char *) (*((u8 *)&lbl_803853A0 + ((arg0 * 4) & 4)));
    temp_r24 = arg0 & 1;
    if (temp_r31 != NULL) {
        temp_r30 = M2C_FIELD(temp_r31, s16 *, 0x38);
        M2C_FIELD(&lbl_802C0328, s8 *, 0) = 0;
        var_r6 = (signed char *) ((u8 *)&lbl_802C0328 + 0x2A);
        M2C_FIELD(&lbl_802C0328, s8 *, 1) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 2) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 3) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 4) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 5) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 6) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 7) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 8) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 9) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0xA) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0xB) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0xC) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0xD) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0xE) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0xF) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x10) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x11) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x12) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x13) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x14) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x15) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x16) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x17) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x18) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x19) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x1A) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x1B) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x1C) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x1D) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x1E) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x1F) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x20) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x21) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x22) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x23) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x24) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x25) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x26) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x27) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x28) = 0;
        M2C_FIELD(&lbl_802C0328, s8 *, 0x29) = 0;
        var_ctr = 0x2E - 0x2A;
        if (0x2A < 0x2E) {
            do {
                *var_r6 = 0;
                var_r6 += 1;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        lbl_80385EC8 = 0;
        sp30 = 0U;
        sp34 = 0;
        sp38 = 0;
        sp3C = 0;
        sp40 = 0;
        sp44 = 0;
        sp48 = 0;
        sp4C = 0;
        sp50 = 0;
        sp54 = 0;
        sp58 = 0;
        sp5C = 0;
        sp60 = 0;
        sp64 = 0;
        sp68 = 0;
        fn_80096E2C();
        fn_8001747C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        if ((temp_r24 == 0) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) != 2) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xB))) {
            var_r22 = M2C_FIELD(((u8 *)&lbl_8022A870 + 0x648 + (temp_r30 * 0x14)), void **, 4);
            if (var_r22 != NULL) {
                temp_f30 = lbl_8038805C;
loop_12:
                temp_f31 = M2C_FIELD(var_r22, f32 *, 0x14);
                if (temp_f31 > temp_f30) {
                    temp_r25 = M2C_FIELD(var_r22, s16 *, 0x1A);
                    temp_r26 = M2C_FIELD(var_r22, s16 *, 0x18);
                    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, (s32) temp_r31, -1, 0x70);
                    if (temp_r3 != 0) {
                        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x70;
                        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B294;
                        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float)) (fn_800723E0);
                        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                        fn_800139B8(temp_r3 + 0x38, (s32) (var_r22 + 0xC), 4, (s32) var_r22);
                        M2C_FIELD(temp_r3, f32 *, 0x68) = temp_f31;
                        M2C_FIELD(temp_r3, s16 *, 0x6C) = temp_r26;
                        M2C_FIELD(temp_r3, s16 *, 0x6E) = temp_r25;
                    }
                    var_r22 += 0x1C;
                    goto loop_12;
                }
            }
        }
        switch (temp_r24) {                         /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            fn_80090D38();
            var_r25 = M2C_FIELD(lbl_80385DD0, void **, 0x14);
loop_23:
            if ((s16) M2C_FIELD(var_r25, s16 *, 0) >= 0) {
                if ((u32) M2C_FIELD(var_r25, u32 *, 4) != 0U) {
                    var_r24 = 0;
                    var_r22_2 = 0;
loop_21:
                    if (var_r24 < (s16) M2C_FIELD(var_r25, s16 *, 2)) {
                        fn_8009145C((u32) M2C_FIELD(var_r25, s16 *, 0), M2C_FIELD(var_r25, u32 *, 4) + var_r22_2, 0U, (u32) temp_r31, ((s32)0), ((s32)0), ((s32)0), M2C_FIELD(var_r25, f32 *, 8), lbl_8038805C);
                        var_r22_2 += 0xC;
                        var_r24 += 1;
                        goto loop_21;
                    }
                }
                var_r25 += 0xC;
                goto loop_23;
            }
            fn_8008A020((u32) temp_r31);
            if ((u8) M2C_FIELD(((u8 *)&lbl_80223560 + (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) * 0x14)), u8 *, 7) != 0) {
                M2C_FIELD(&lbl_802BD0A0, s16 *, 0) = 0x400;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 2) = 0x400;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 4) = 0x400;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 6) = 0x400;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 8) = 0x400;
            } else {
                M2C_FIELD(&lbl_802BD0A0, s16 *, 0) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 2) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 4) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 6) = 0x800;
                M2C_FIELD(&lbl_802BD0A0, s16 *, 8) = 0x800;
            }
            lbl_80385E2C = M2C_FIELD(&lbl_802BD0A0, s16 *, 0);
            if ((void *) lbl_80385DD0 != NULL) {
                var_r22_3 = M2C_FIELD(lbl_80385DD0, void **, 0xC);
                var_r29 = 0;
                temp_r24_2 = (u8 *)&lbl_8022A870 + 0x648 + (temp_r30 * 0x14);
loop_43:
                if (var_r29 < (s16) M2C_FIELD(lbl_80385DD0, s16 *, 0x22)) {
                    temp_r4 = M2C_FIELD(temp_r24_2, u32 *, 8);
                    if ((temp_r4 != 0U) && ((s16) M2C_FIELD(var_r22_3, s16 *, 0) == 2) && ((s16) M2C_FIELD(var_r22_3, s16 *, 2) == (s16) M2C_FIELD(temp_r24_2, s16 *, 0xE))) {
                        fn_8008EA5C((s32) temp_r31, (s32) temp_r4);
                    } else {
                        temp_r4_2 = M2C_FIELD(var_r22_3, s16 *, 0);
                        if ((temp_r4_2 == 2) && ((s16) M2C_FIELD(var_r22_3, s16 *, 2) == (s16) M2C_FIELD(temp_r24_2, s16 *, 0xC))) {
                            fn_8008E3C4((s32) temp_r31);
                        } else {
                            temp_r3_2 = fn_80072D9C((u32) temp_r31, (u32) temp_r4_2, (u32) M2C_FIELD(var_r22_3, s16 *, 2), M2C_FIELD(var_r22_3, u32 *, 4));
                            if ((temp_r30 == 0xA) && ((s16) M2C_FIELD(var_r22_3, s16 *, 0) == 3)) {
                                var_r5 = (u8 *)&lbl_8022A870 + 0x928;
                                var_r6_2 = 0;
                                var_ctr_2 = 0xF;
loop_39:
                                if ((s16) M2C_FIELD(var_r22_3, s16 *, 2) == (s8) M2C_FIELD(var_r5, u8 *, 1)) {
                                    (&sp30)[var_r6_2] = temp_r3_2 + 0x40;
                                } else {
                                    var_r5 += 2;
                                    var_r6_2 += 1;
                                    var_ctr_2 -= 1;
                                    if (var_ctr_2 != 0) {
                                        goto loop_39;
                                    }
                                }
                            }
                        }
                    }
                    var_r29 += 1;
                    var_r22_3 += 8;
                    goto loop_43;
                }
                if (temp_r30 == 0xA) {
                    var_r9 = M2C_FIELD(lbl_80385DD0, void **, 0xC);
                    var_r7 = 0;
loop_59:
                    if (var_r7 < (s16) M2C_FIELD(lbl_80385DD0, s16 *, 0x22)) {
                        if ((s16) M2C_FIELD(var_r9, s16 *, 0) == 3) {
                            var_r5_2 = &sp30;
                            var_r4 = (u8 *)&lbl_8022A870 + 0x928;
                            for (var_ctr_3 = 0; var_ctr_3 < 5; var_ctr_3++) {
                                temp_r3_3 = M2C_FIELD(var_r9, s16 *, 2);
                                if (temp_r3_3 == (s8) M2C_FIELD(var_r4, u8 *, 0)) {
                                    temp_r6 = M2C_FIELD(var_r5_2, u32 *, 0);
                                    if (temp_r6 != 0U) {
                                        *(temp_r31 + ((temp_r3_3 * 4) + 0x3C)) = temp_r6;
                                    }
                                }
                                temp_r4_3 = var_r4 + 2;
                                temp_r3_4 = M2C_FIELD(var_r9, s16 *, 2);
                                if (temp_r3_4 == (s8) M2C_FIELD(var_r4, u8 *, 2)) {
                                    temp_r6_2 = M2C_FIELD(var_r5_2, u32 *, 4);
                                    if (temp_r6_2 != 0U) {
                                        *(temp_r31 + ((temp_r3_4 * 4) + 0x3C)) = temp_r6_2;
                                    }
                                }
                                temp_r3_5 = M2C_FIELD(var_r9, s16 *, 2);
                                if (temp_r3_5 == (s8) M2C_FIELD(temp_r4_3, u8 *, 2)) {
                                    temp_r6_3 = M2C_FIELD(var_r5_2, u32 *, 8);
                                    if (temp_r6_3 != 0U) {
                                        *(temp_r31 + ((temp_r3_5 * 4) + 0x3C)) = temp_r6_3;
                                    }
                                }
                                var_r4 = temp_r4_3 + 2 + 2;
                                var_r5_2 += 0xC;
                            }
                        }
                        var_r7 += 1;
                        var_r9 += 8;
                        goto loop_59;
                    }
                }
                var_r22_4 = M2C_FIELD(temp_r24_2, void **, 0);
                if (var_r22_4 != NULL) {
loop_63:
                    temp_r4_4 = M2C_FIELD(var_r22_4, s16 *, 0x12);
                    if (temp_r4_4 >= 0) {
                        fn_800889C4((u32) temp_r31, (u32) temp_r4_4, (u32) var_r22_4, (u32) (var_r22_4 + 0xC), (u32) M2C_FIELD(var_r22_4, s16 *, 0x14));
                        var_r22_4 += 0x18;
                        goto loop_63;
                    }
                }
            }
            if (temp_r30 < 0x12) {
                fn_80057414(temp_r31);
                fn_800A3804(temp_r31);
            } else {
                fn_8011AA4C((s32) temp_r31, (s32) temp_r30);
            }
            var_r23 = 0;
            lbl_80385E98 = 0;
            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u32) temp_r30 <= 0x1AU)) {
                switch (temp_r30) {                 /* switch 2 */
                case 1:                             /* switch 2 */
                    fn_800983A8((u32) temp_r31, 0U, 0U, (u32) ((u8 *)&lbl_8022A870 + 0x900), (u32) &lbl_803853A8, 4U);
                    fn_800983A8((u32) temp_r31, 1U, 0U, (u32) ((u8 *)&lbl_8022A870 + 0x900), (u32) &lbl_803853A8, 4U);
                    fn_800983A8((u32) temp_r31, 2U, 0U, (u32) ((u8 *)&lbl_8022A870 + 0x90C), (u32) &lbl_803853A8, 4U);
                    temp_r3_6 = fn_8007919C((s32) temp_r31, 2, (s32) ((u8 *)&lbl_8022A870 + 0x8C8), (s32) ((u8 *)&lbl_8022A870 + 0x8EC));
                    lbl_80385E98 = temp_r3_6;
                    temp_r3_7 = M2C_FIELD(temp_r3_6, void **, 0x130);
                    if (temp_r3_7 != NULL) {
                        fn_800885A4(temp_r3_7, (u8 *)&lbl_8022A870 + 0x8C8, ((s32)0));
                        return;
                    }
                    break;
                case 10:                            /* switch 2 */
                    temp_r22 = (u8 *)&lbl_8022A870 + 0x8C8 + 0xC;
                    temp_r3_8 = fn_8007919C((s32) temp_r31, 3, (s32) temp_r22, (s32) ((u8 *)&lbl_8022A870 + 0x8EC + 6));
                    lbl_80385E98 = temp_r3_8;
                    temp_r3_9 = M2C_FIELD(temp_r3_8, void **, 0x130);
                    if (temp_r3_9 != NULL) {
                        fn_800885A4(temp_r3_9, temp_r22, ((s32)0));
                    }
                    fn_8009E8CC((u32) temp_r31);
                    return;
                case 6:                             /* switch 2 */
                    temp_r22_2 = (u8 *)&lbl_8022A870 + 0x8C8 + 0x18;
                    temp_r3_10 = fn_8007919C((s32) temp_r31, 3, (s32) temp_r22_2, (s32) ((u8 *)&lbl_8022A870 + 0x8EC + 0xC));
                    lbl_80385E98 = temp_r3_10;
                    temp_r3_11 = M2C_FIELD(temp_r3_10, void **, 0x130);
                    if (temp_r3_11 != NULL) {
                        fn_800885A4(temp_r3_11, temp_r22_2, ((s32)0));
                        return;
                    }
                    break;
                case 21:                            /* switch 2 */
                    fn_8009A360((s32) temp_r31);
                    return;
                case 26:                            /* switch 2 */
                    sp10 = 0;
                    temp_f30_2 = lbl_8038809C;
                    sp24 = lbl_8038805C;
                    sp28 = lbl_8038805C;
                    sp2C = lbl_8038805C;
                    sp12 = 0;
                    sp14 = 0;
                    do {
                        sp2C = temp_f30_2 * (f32) var_r23;
                        fn_800888C4((s32) temp_r31, (s32) &sp24, (s32) &sp10, 0x246, 0x1FF);
                        var_r23 += 1;
                    } while (var_r23 < 2);
                    return;
                }
            }
            break;
        case 1:                                     /* switch 1 */
            if ((void *) lbl_80385DD0 != NULL) {
                var_r22_5 = M2C_FIELD(lbl_80385DD0, s16 *, 0x22);
                var_r23_2 = M2C_FIELD(lbl_80385DD0, u8 **, 0xC) + (var_r22_5 * 8);
loop_84:
                if (var_r22_5 < (s16) M2C_FIELD(lbl_80385DD0, s16 *, 0x20)) {
                    fn_80072D9C((u32) temp_r31, (u32) M2C_FIELD(var_r23_2, s16 *, 0), (u32) M2C_FIELD(var_r23_2, s16 *, 2), M2C_FIELD(var_r23_2, u32 *, 4));
                    var_r22_5 += 1;
                    var_r23_2 += 8;
                    goto loop_84;
                }
            }
            if ((u32) temp_r30 <= 0x19U) {
                switch (temp_r30) {                 /* switch 3 */
                case 1:                             /* switch 3 */
                    temp_r25_2 = (u8 *)&lbl_8022A870 + 0x968;
                    temp_r26_2 = (u8 *)&lbl_8022A870 + 0x950;
                    var_r23_3 = 0;
loop_92:
                    if (fn_8006F028(0xBU, var_r23_3, (u32) &sp18, (u32) &sp8) == 0) {
                        M2C_FIELD(&lbl_8022A870, f32 *, 0x950) = (f32) (sp18 + M2C_FIELD(&lbl_8022A870, f32 *, 0x968));
                        M2C_FIELD((u32) temp_r26_2, f32 *, 4) = (f32) ((u32) sp1C + M2C_FIELD(temp_r25_2, f32 *, 4));
                        M2C_FIELD((u32) temp_r26_2, f32 *, 8) = (f32) ((u32) sp20 + M2C_FIELD(temp_r25_2, f32 *, 8));
                        var_r3 = fn_8002075C(0x13, (s32) temp_r31, (s32) ((u8 *)&lbl_8022A870 + 0x95C));
                        if (var_r3 != 0) {
                            var_r22_6 = 0;
                            var_r24_2 = (u8 *)&lbl_8022A870 + 0x974;
                            do {
                                M2C_FIELD(&lbl_8022A870, f32 *, 0x950) = (f32) (sp18 + M2C_FIELD(var_r24_2, f32 *, 0));
                                M2C_FIELD((u32) temp_r26_2, f32 *, 4) = (f32) ((u32) sp1C + M2C_FIELD(var_r24_2, f32 *, 4));
                                M2C_FIELD((u32) temp_r26_2, f32 *, 8) = (f32) ((u32) sp20 + M2C_FIELD(var_r24_2, f32 *, 8));
                                /* add `extern f32 fn_8002075C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                                var_r3 = fn_8002075C(0x14, (s32) var_r3, (s32) ((u8 *)&lbl_8022A870 + 0x95C));
                                var_r22_6 += 1;
                                var_r24_2 += 0xC;
                            } while (var_r22_6 < 6);
                        }
                        var_r23_3 += 1;
                        goto loop_92;
                    }
                    return;
                case 10:                            /* switch 3 */
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                        fn_800925BC((s32) temp_r31);
                        return;
                    }
                    break;
                case 2:                             /* switch 3 */
                    fn_8009CB80((u32) temp_r31);
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xE) {
                        fn_8001FED0(0x34, (s32) temp_r31, 0);
                    }
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xB) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xC)) {
                        fn_80089718((u32) temp_r31, 1U, 0U);
                    }
                    fn_80089718((u32) temp_r31, 2U, 1U);
                    return;
                case 6:                             /* switch 3 */
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                        fn_80097E14((u32) temp_r31);
                        return;
                    }
                    break;
                case 9:                             /* switch 3 */
                    fn_80089718((u32) temp_r31, 4U, 0U);
                    return;
                case 18:                            /* switch 3 */
                    fn_800896BC(0, (s32) (u32) (u64) fn_80089718((u32) temp_r31, 5U, 0U), ((s32)0));
                    lbl_80385E08 = lbl_8038805C;
                    return;
                case 25:                            /* switch 3 */
                    fn_8009DC08((s32) temp_r31);
                    return;
                case 21:                            /* switch 3 */
                    fn_8001FE20(0x2A, (s32) temp_r31, 0);
                    fn_8001FE20(0x2B, (s32) temp_r31, 0);
                    return;
                case 19:                            /* switch 3 */
                    fn_8001FE20(0x29, (s32) temp_r31, 0);
                    return;
                case 23:                            /* switch 3 */
                    fn_8001FE20(0x25, (s32) temp_r31, 0);
                    fn_8009A6B8(temp_r31);
                    break;
                }
            }
            break;
        }
    }
}
