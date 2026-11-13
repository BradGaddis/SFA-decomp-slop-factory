#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);
extern "C" M2C_UNK fn_8001DBB8(M2C_UNK);
extern "C" M2C_UNK fn_800B14D8(void *, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_800C2D64(M2C_UNK);
extern "C" M2C_UNK fn_800FCD0C(M2C_UNK);
extern "C" M2C_UNK fn_80106DBC(void *, void *);
extern "C" M2C_UNK fn_80110754(M2C_UNK);
extern "C" M2C_UNK fn_80126B18(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_80126E1C(M2C_UNK);

extern "C" M2C_UNK fn_800C25B8(M2C_UNK);                       /* extern */
extern "C" s32 fn_80126758(M2C_UNK);                           /* extern */
extern "C" s32 fn_80126778(M2C_UNK);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80252FC4;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern "C" s32 lbl_803854C8;
extern "C" void *lbl_80386450;
extern "C" const f32 lbl_80388FE8;
extern "C" const f32 lbl_80388FEC;
extern "C" const f32 lbl_80388FF0;
extern "C" const f32 lbl_80389014;
extern "C" f32 lbl_80389038;
extern "C" const f32 lbl_80389054;
extern "C" const f32 lbl_80389074;
extern "C" f32 lbl_80389080;
extern "C" f32 lbl_80389098;
extern "C" const f32 lbl_803890C4;
extern "C" f32 lbl_803890D4;

extern "C" u32 fn_800B76E8(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp14;
    f32 sp10;
    s32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r23;
    s32 temp_r23_2;
    s32 temp_r23_3;
    s32 temp_r23_4;
    s32 temp_r23_5;
    s32 temp_r23_7;
    s32 temp_r24;
    s32 temp_r25;
    s32 temp_r29;
    s32 temp_r3_3;
    s32 temp_r3_6;
    s32 temp_r3_8;
    u16 temp_r0_2;
    u16 temp_r0_6;
    u16 temp_r0_7;
    u16 temp_r23_6;
    u16 temp_r24_2;
    u16 temp_r24_3;
    u16 temp_r3_2;
    u16 temp_r3_4;
    u32 temp_r3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r3_7;
    u8 temp_r4;
    u8 temp_r5;
    void *temp_r3_5;
    void *temp_r4_2;
    void *temp_r6;
    s32 phi_r27;
    M2C_UNK *phi_r26;
    s32 phi_r0;
    s32 phi_r3;
    s32 phi_r3_2;

    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 == 0) {
        return 0U;
    }
    if ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) <= 0) {
        return 0U;
    }
    temp_r23 = fn_80126758(0x35);
    temp_r29 = fn_80126778(0x35);
    temp_r25 = (s32) (temp_r29 * 0x64) / temp_r23;
    phi_r27 = 0;
    phi_r26 = &lbl_80252FC4;
loop_397:
    if (phi_r27 < (s32) lbl_803854C8) {
        if (((u8) M2C_FIELD(phi_r26, u8 *, 0xD) != 0) || (M2C_FIELD(phi_r26, f32 *, 0x18) > lbl_80388FE8)) {
            phi_r0 = 1;
        } else {
            phi_r0 = 0;
        }
        if (phi_r0 == 0) {
            temp_r3_2 = M2C_FIELD(phi_r26, u16 *, 4);
            switch (temp_r3_2) {                    /* switch 1 */
            case 0x411:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_f1 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1 > lbl_80388FF0) {
                        fn_800C25B8(0x411);
                    }
                }
                break;
            case 0x3E7:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x411), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3E7);
                }
                break;
            case 0x3E5:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3E7), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3E5);
                }
                break;
            case 0x3E6:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3E5), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3E6);
                }
                break;
            case 0x3EF:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 == 0)) {
                    temp_f1_2 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_2 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_2 > lbl_80389080) {
                        fn_800C25B8(0x3EF);
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    }
                }
                break;
            case 0x3F0:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3EF), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x3F0);
                }
                break;
            case 0x412:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r25 <= 0x32)) {
                    temp_r3_3 = fn_80126E1C(0x35);
                    if ((temp_r3_3 > 0) && ((s32) (temp_r3_3 - M2C_FIELD(phi_r26, u16 *, 0x10)) > 5)) {
                        fn_800C25B8(0x412);
                        M2C_FIELD(phi_r26, u16 *, 0x10) = (u16) temp_r3_3;
                    }
                }
                break;
            case 0x413:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x412), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x413);
                }
                break;
            case 0x3F1:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 == 0) && ((s8) M2C_FIELD(lbl_80386450, u8 *, 0x710) != 0)) {
                    fn_800C25B8(0x3F1);
                }
                break;
            case 0x3EE:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3F1), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x3EE);
                }
                break;
            case 0x3F2:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3EE), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x3F2);
                }
                break;
            case 0x3F3:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 == 0)) {
                    temp_f1_3 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_3 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_3 > lbl_80389074) {
                        fn_800C25B8(0x3F3);
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x3F4:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3F3), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3F4);
                }
                break;
            case 0x3F5:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3F4), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3F5);
                }
                break;
            case 0x3F8:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r29 == 1)) {
                    fn_800C25B8(0x3F8);
                }
                break;
            case 0x3F6:                             /* switch 1 */
                if ((M2C_FIELD & 0xFF)(fn_800C2D64(0x3F8), u8 *, 0xD) == 5) {
                    temp_f1_4 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_4 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_4 > lbl_80388FF0) {
                        fn_800C25B8(0x3F6);
                    }
                }
                break;
            case 0x404:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3F6), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x404);
                }
                break;
            case 0x405:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x404), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x405);
                }
                break;
            case 0x406:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x405), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x406);
                }
                break;
            case 0x40B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    if ((temp_r25 >= 0x28) && (temp_r25 < 0x3C) && !(M2C_FIELD(phi_r26, u8 *, 0xF) & 1)) {
                        fn_800C25B8(0x3EB);
                        M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) | 1);
                    }
                    if ((temp_r25 >= 0x3C) && (temp_r25 < 0x50) && !(M2C_FIELD(phi_r26, u8 *, 0xF) & 2)) {
                        fn_800C25B8(0x3F9);
                        M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) | 2);
                    }
                    if ((temp_r25 >= 0x50) && (temp_r25 < 0x64) && !(M2C_FIELD(phi_r26, u8 *, 0xF) & 4)) {
                        fn_800C25B8(0x3FA);
                        M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) | 4);
                    }
                    if (temp_r25 >= 0x64) {
                        fn_800C25B8(0x40B);
                    }
                }
                break;
            case 0x401:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3EB), u8 *, 0xD) == 5) {
                    temp_f1_5 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_5 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_5 > lbl_80389014) {
                        fn_800C25B8(0x401);
                    }
                }
                break;
            case 0x402:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x401), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x402);
                }
                break;
            case 0x3FD:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3F9), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3FD);
                }
                break;
            case 0x3FC:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3FD), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3FC);
                }
                break;
            case 0x3EC:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3FC), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3EC);
                }
                break;
            case 0x3FB:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3FA), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3FB);
                }
                break;
            case 0x3FE:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3FB), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x3FE);
                }
                break;
            case 0x407:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3FE), u8 *, 0xD) == 5) {
                    temp_f1_6 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_6 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_6 > lbl_803890C4) {
                        fn_800C25B8(0x407);
                    }
                }
                break;
            case 0x408:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x407), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x408);
                }
                break;
            case 0x409:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x408), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x409);
                }
                break;
            case 0x40C:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x40B), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x40C);
                }
                break;
            case 0x40D:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x40C), u8 *, 0xD) == 5) {
                    temp_f1_7 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_7 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_7 > lbl_80389014) {
                        fn_800C25B8(0x40D);
                    }
                }
                break;
            case 0x40E:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x40D), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x40E);
                }
                break;
            case 0x40F:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x40E), u8 *, 0xD) == 4) {
                    if ((fn_80110754(3) != 0) || (fn_80110754(2) != 0)) {
                        M2C_FIELD(phi_r26, u8 *, 0xD) = 5U;
                    } else {
                        fn_800C25B8(0x40F);
                    }
                }
                break;
            case 0x410:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x40C), u8 *, 0xD) == 5) {
                    temp_f1_8 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_8 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_8 > lbl_80389074) {
                        fn_800C25B8(0x410);
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x3FF:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (temp_r25 >= 0x32)) {
                    temp_r23_2 = fn_80126778(0x105);
                    temp_r24 = fn_80126778(0x104);
                    temp_r3_4 = temp_r24 + (temp_r23_2 + fn_80126778(0x107));
                    if ((u16) M2C_FIELD(phi_r26, u16 *, 0x10) == 0) {
                        M2C_FIELD(phi_r26, u16 *, 0x10) = temp_r3_4;
                    }
                    if ((s32) M2C_FIELD(phi_r26, u16 *, 0x10) != (s32) temp_r3_4) {
                        fn_800C25B8(0x3FF);
                    }
                }
                break;
            case 0x400:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x3FF), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x400);
                }
                break;
            case 0x415:                             /* switch 1 */
                if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) && (fn_80126B18(0U, 0x19CU, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)) != 0)) {
                    fn_800C25B8(0x415);
                }
                break;
            case 0x3E8:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 1) {
                    temp_r4 = M2C_FIELD(phi_r26, u8 *, 0xF);
                    temp_r23_3 = (s32) (M2C_FIELD(temp_r3, s16 *, 0xDE) * 0x64) / (s16) M2C_FIELD(temp_r3, s16 *, 0xE0);
                    if (temp_r4 != 0) {
                        if ((s32) temp_r4 != temp_r23_3) {
                            temp_f1_9 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                            if (temp_f1_9 < lbl_80388FE8) {
                                M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if ((temp_f1_9 > lbl_80389054) && ((s32) (temp_r4 - temp_r23_3) > 0xA)) {
                                if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) >= 0x27) {
                                    if (M2C_FIELD(phi_r26, u16 *, 0x10) & 1) {
                                        fn_800C25B8(0x3E8);
                                    } else {
                                        fn_800C25B8(0x3EA);
                                    }
                                    M2C_FIELD(phi_r26, u16 *, 0x10) = (u16) (M2C_FIELD(phi_r26, u16 *, 0x10) + 1);
                                }
                                M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                                M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_3;
                            }
                        }
                    } else {
                        M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_3;
                    }
                }
                break;
            case 0x416:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_f1_10 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_10 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_10 > lbl_80388FEC) {
                        fn_800C25B8(0x416);
                    }
                }
                break;
            case 0x417:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x416), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x417);
                }
                break;
            case 0x418:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x417), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x418);
                }
                break;
            case 0x419:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x418), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x419);
                }
                break;
            case 0x421:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r6 = M2C_FIELD(temp_r3, void **, 0x100);
                    temp_r23_4 = (s32) (M2C_FIELD(temp_r6, u16 *, 0xEA) * 0x64) / (s32) M2C_FIELD(temp_r6, u16 *, 0xEC);
                    fn_80106DBC((void *)(&sp14),(void *)(&sp10));
                    temp_r0 = (s32) (lbl_80389098 * sp10) + (sp14 * 0x64);
                    sp14 = temp_r0;
                    if (temp_r0 > 0xAD2) {
                        M2C_FIELD(fn_800C2D64(0x421), s8 *, 0xD) = 5;
                        if (temp_r23_4 < 0x1E) {
                            fn_800C25B8(0x41F);
                        } else if (temp_r23_4 < 0x3C) {
                            fn_800C25B8(0x420);
                        } else if (temp_r23_4 < 0x5A) {
                            fn_800C25B8(0x433);
                        } else {
                            M2C_FIELD(fn_800C2D64(0x421), s8 *, 0xD) = 0;
                            fn_800C25B8(0x421);
                        }
                    }
                }
                break;
            case 0x44F:                             /* switch 1 */
                fn_800B14D8((void *)((void *)(M2C_UNK)(phi_r26)),0x44F,6);
                break;
            case 0x44E:                             /* switch 1 */
                fn_800B14D8((void *)((void *)(M2C_UNK)(phi_r26)),0x44E,7);
                break;
            case 0x426:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) >= 2U) {
                    temp_f1_11 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_11 < lbl_80388FE8) {
                        if (((u8) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u8 *, 0x10D) >> 7U) & 1) {
                            temp_r0_2 = M2C_FIELD(phi_r26, u16 *, 0x10);
                            switch ((s32) temp_r0_2) { /* switch 2; irregular */
                            default:                /* switch 2 */
                            case 0:                 /* switch 2 */
                                fn_800C25B8(0x426);
                                break;
                            case 1:                 /* switch 2 */
                                fn_800C25B8(0x427);
                                break;
                            case 2:                 /* switch 2 */
                                fn_800C25B8(0x428);
                                break;
                            case 3:                 /* switch 2 */
                                fn_800C25B8(0x429);
                                break;
                            }
                            M2C_FIELD(phi_r26, u16 *, 0x10) = (u16) ((M2C_FIELD(phi_r26, u16 *, 0x10) + 1) & 3);
                            M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                        }
                    } else if (temp_f1_11 > lbl_80389014) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x42B:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    temp_r3_5 = M2C_FIELD(temp_r3, void **, 0x100);
                    if (temp_r3_5 != NULL) {
                        temp_r24_2 = M2C_FIELD(temp_r3_5, u16 *, 0xEA);
                        temp_r23_5 = (s32) (temp_r24_2 * 0x64) / (s32) M2C_FIELD(temp_r3_5, u16 *, 0xEC);
                        if ((u8) M2C_FIELD(phi_r26, u8 *, 0xF) == 0) {
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_5;
                        }
                        if ((s32) M2C_FIELD(phi_r26, u8 *, 0xF) != temp_r23_5) {
                            if ((s32) (M2C_FIELD(phi_r26, u16 *, 0x10) - temp_r24_2) >= 0x64) {
                                temp_r0_3 = fn_80015AB8(0) & 3;
                                switch (temp_r0_3) { /* switch 3; irregular */
                                default:            /* switch 3 */
                                case 0:             /* switch 3 */
                                    fn_800C25B8(0x450);
                                    break;
                                case 1:             /* switch 3 */
                                    fn_800C25B8(0x451);
                                    break;
                                case 2:             /* switch 3 */
                                    fn_800C25B8(0x452);
                                    break;
                                case 3:             /* switch 3 */
                                    fn_800C25B8(0x453);
                                    break;
                                }
                            }
                            if ((temp_r23_5 < 0x32) && ((u8) M2C_FIELD(phi_r26, u8 *, 0xF) >= 0x32U)) {
                                if ((s32) (fn_80015AB8(0) & 1) != 1) {
                                    fn_800C25B8(0x422);
                                } else {
                                    fn_800C25B8(0x423);
                                }
                            }
                            if ((temp_r23_5 < 0x14) && ((u8) M2C_FIELD(phi_r26, u8 *, 0xF) >= 0x14U)) {
                                if ((s32) (fn_80015AB8(0) & 1) != 1) {
                                    fn_800C25B8(0x424);
                                } else {
                                    fn_800C25B8(0x425);
                                }
                            }
                        }
                        M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_5;
                        M2C_FIELD(phi_r26, u16 *, 0x10) = temp_r24_2;
                    }
                }
                break;
            case 0x44C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 2) {
                    fn_80106DBC((void *)(&spC),(void *)(&sp8));
                    spC = (s32) (lbl_80389098 * sp8) + (spC * 0x64);
                    if ((u16) M2C_FIELD(phi_r26, u16 *, 0x10) == 0) {
                        M2C_FIELD(phi_r26, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC);
                    }
                    temp_r0_4 = M2C_FIELD(phi_r26, u8 *, 0xF);
                    temp_r3_6 = M2C_FIELD(&lbl_802A2D20, s32 *, 0xC) - M2C_FIELD(phi_r26, u16 *, 0x10);
                    switch ((s32) temp_r0_4) {      /* switch 4; irregular */
                    case 0:                         /* switch 4 */
                        if (spC > 0x4E2) {
                            if ((temp_r3_6 >= 0x3C) && (temp_r3_6 < 0x5A)) {
                                fn_800C25B8(0x43F);
                            } else if (temp_r3_6 >= 0x5A) {
                                fn_800C25B8(0x443);
                            }
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    case 1:                         /* switch 4 */
                        if (spC > 0x708) {
                            if (fn_80110754(3) == 0) {
                                fn_800C25B8(0x43C);
                            }
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 4 */
                        if (spC > 0x81D) {
                            fn_800C25B8(0x436);
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    case 3:                         /* switch 4 */
                        if (spC > 0x9CE) {
                            if (temp_r3_6 >= 0xF5) {
                                fn_800C25B8(0x44D);
                            }
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    case 4:                         /* switch 4 */
                        if (spC > 0xB0E) {
                            if (temp_r3_6 >= 0xFF) {
                                fn_800C25B8(0x44C);
                            }
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    }
                }
                break;
            case 0x437:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x436), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x437);
                }
                break;
            case 0x438:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x437), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x438);
                }
                break;
            case 0x43D:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x43C), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x43D);
                }
                break;
            case 0x43E:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x43D), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x43E);
                }
                break;
            case 0x440:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x43F), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x440);
                }
                break;
            case 0x441:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x440), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x441);
                }
                break;
            case 0x442:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x441), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x442);
                }
                break;
            case 0x444:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x443), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x444);
                }
                break;
            case 0x445:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x444), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x445);
                }
                break;
            case 0x447:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x445), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x447);
                }
                break;
            case 0x449:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x44D), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x449);
                }
                break;
            case 0x44A:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x449), u8 *, 0xD) == 5) {
                    fn_800C25B8(0x44A);
                }
                break;
            case 0x446:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x44C), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x446);
                }
                break;
            case 0x454:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 0xB) {
                    temp_f1_12 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_12 < lbl_80388FE8) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f1_12 > lbl_803890D4) {
                        fn_800C25B8(0x454);
                    }
                }
                break;
            case 0x46B:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x454), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x46B);
                }
                break;
            case 0x455:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x46B), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x455);
                }
                break;
            case 0x46E:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x455), u8 *, 0xD) == 4) {
                    M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                }
                if (M2C_FIELD(phi_r26, f32 *, 0x1C) > lbl_80389054) {
                    fn_800C25B8(0x46E);
                    fn_800FCD0C(1);
                }
                break;
            case 0x458:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x46E), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x458);
                }
                break;
            case 0x47C:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 0xB) {
                    if ((s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xCE) != 0) {
                        phi_r3 = (s32) (M2C_FIELD(&lbl_802A2D20, s16 *, 0xCC) * 0x64) / (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xCE);
                    } else {
                        phi_r3 = 0x64;
                    }
                    temp_r0_5 = M2C_FIELD(phi_r26, u8 *, 0xF);
                    switch ((s32) temp_r0_5) {      /* switch 5; irregular */
                    case 4:                         /* switch 5 */
                        break;
                    case 0:                         /* switch 5 */
                        if (phi_r3 <= 0x4B) {
                            fn_800C25B8(0x471);
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    case 1:                         /* switch 5 */
                        if (phi_r3 <= 0x32) {
                            fn_800C25B8(0x473);
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    case 2:                         /* switch 5 */
                        if (phi_r3 <= 0x19) {
                            fn_800C25B8(0x476);
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    case 3:                         /* switch 5 */
                        if (phi_r3 <= 0xA) {
                            fn_800C25B8(0x47C);
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                        }
                        break;
                    }
                }
                break;
            case 0x472:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x471), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x472);
                }
                break;
            case 0x474:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x473), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x474);
                }
                break;
            case 0x475:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x474), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x475);
                }
                break;
            case 0x477:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x476), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x477);
                }
                break;
            case 0x478:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x47C), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x478);
                }
                break;
            case 0x479:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 0xB) {
                    temp_f1_13 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    if (temp_f1_13 < lbl_80388FE8) {
                        temp_r3_7 = M2C_FIELD(phi_r26, u8 *, 0xF);
                        switch ((s32) temp_r3_7) {  /* switch 6; irregular */
                        case 0:                     /* switch 6 */
                            if ((s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) != 0) {
                                temp_r3_8 = fn_80015AB8(0) % 5;
                                phi_r3_2 = temp_r3_8;
                                if ((s32) M2C_FIELD(phi_r26, u16 *, 0x10) == temp_r3_8) {
                                    phi_r3_2 = (temp_r3_8 + 1) % 5;
                                }
                                switch (phi_r3_2) { /* switch 7; irregular */
                                default:            /* switch 7 */
                                    fn_800C25B8(0x479);
                                    break;
                                case 1:             /* switch 7 */
                                    fn_800C25B8(0x47A);
                                    break;
                                case 2:             /* switch 7 */
                                    fn_800C25B8(0x47B);
                                    break;
                                case 3:             /* switch 7 */
                                    fn_800C25B8(0x47D);
                                    break;
                                case 4:             /* switch 7 */
                                    fn_800C25B8(0x47E);
                                    break;
                                }
                                M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (M2C_FIELD(phi_r26, u8 *, 0xF) + 1);
                                M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                            break;
                        case 1:                     /* switch 6 */
                            if ((s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0xD0) == 0) {
                                M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) (temp_r3_7 - 1);
                            }
                            break;
                        }
                    } else if (temp_f1_13 > lbl_803890C4) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x45A:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 0xB) {
                    temp_f1_14 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    temp_r23_6 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u16 *, 0xEA);
                    if (temp_f1_14 < lbl_80388FE8) {
                        temp_r0_6 = M2C_FIELD(phi_r26, u16 *, 0x10);
                        if (temp_r0_6 == 0) {
                            M2C_FIELD(phi_r26, u16 *, 0x10) = temp_r23_6;
                        } else if ((s32) temp_r0_6 != (s32) temp_r23_6) {
                            if ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x7F) {
                                if (fn_80015AB8(0) & 1) {
                                    fn_800C25B8(0x45A);
                                } else {
                                    fn_800C25B8(0x45B);
                                }
                                M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                            M2C_FIELD(phi_r26, u16 *, 0x10) = temp_r23_6;
                        }
                    } else if (temp_f1_14 > lbl_80389014) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x460:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 0xB) {
                    temp_f1_15 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                    temp_r24_3 = M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u16 *, 0xEA);
                    if (temp_f1_15 < lbl_80388FE8) {
                        temp_r0_7 = M2C_FIELD(phi_r26, u16 *, 0x10);
                        if (temp_r0_7 == 0) {
                            M2C_FIELD(phi_r26, u16 *, 0x10) = temp_r24_3;
                        } else if ((s32) temp_r0_7 != (s32) temp_r24_3) {
                            if (((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x7D) || ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x7C)) {
                                if ((s32) (fn_80015AB8(0) % 100) < 0x32) {
                                    if (fn_80015AB8(0) & 1) {
                                        fn_800C25B8(0x460);
                                    } else {
                                        fn_800C25B8(0x461);
                                    }
                                }
                                M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            }
                            M2C_FIELD(phi_r26, u16 *, 0x10) = temp_r24_3;
                        }
                    } else if (temp_f1_15 > lbl_80389014) {
                        M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                }
                break;
            case 0x46F:                             /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x141) == 0xB) {
                    temp_r4_2 = M2C_FIELD(temp_r3, void **, 0x100);
                    temp_r5 = M2C_FIELD(phi_r26, u8 *, 0xF);
                    temp_r23_7 = (s32) (M2C_FIELD(temp_r4_2, u16 *, 0xEA) * 0x64) / (s32) M2C_FIELD(temp_r4_2, u16 *, 0xEC);
                    if (temp_r5 != 0) {
                        if ((s32) temp_r5 != temp_r23_7) {
                            temp_f1_16 = M2C_FIELD(phi_r26, f32 *, 0x1C);
                            if (temp_f1_16 < lbl_80388FE8) {
                                M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80388FE8;
                            } else if (temp_f1_16 < lbl_80389054) {
                                if ((s32) (temp_r5 - temp_r23_7) >= 8) {
                                    if (M2C_FIELD(phi_r26, u16 *, 0x10) & 1) {
                                        fn_800C25B8(0x46D);
                                    } else {
                                        fn_800C25B8(0x46F);
                                    }
                                    M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                                    M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_7;
                                    M2C_FIELD(phi_r26, u16 *, 0x10) = (u16) (M2C_FIELD(phi_r26, u16 *, 0x10) + 1);
                                }
                            } else {
                                M2C_FIELD(phi_r26, f32 *, 0x1C) = (f32) lbl_80389038;
                                M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_7;
                            }
                        } else {
                            M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_7;
                        }
                    } else {
                        M2C_FIELD(phi_r26, u8 *, 0xF) = (u8) temp_r23_7;
                    }
                }
                break;
            case 0x470:                             /* switch 1 */
                if ((u8) M2C_FIELD(fn_800C2D64(0x46F), u8 *, 0xD) == 4) {
                    fn_800C25B8(0x470);
                }
                break;
            }
        }
        phi_r27 += 1;
        phi_r26 += 0x20;
        goto loop_397;
    }
    return 0U;
}
