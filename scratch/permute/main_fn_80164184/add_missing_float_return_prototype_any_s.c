#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern M2C_UNK memcpy();      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FA0B0;
__declspec(section ".data") extern M2C_UNK lbl_802FA1F0;
__declspec(section ".data") extern M2C_UNK lbl_802FA380;
__declspec(section ".data") extern M2C_UNK lbl_802FA3C0;
__declspec(section ".data") extern M2C_UNK lbl_802FA400;
extern u32 lbl_80385938;
extern s32 lbl_80385940;
extern s32 lbl_80385944;
extern s32 lbl_80385948;
extern s32 lbl_8038594C;
extern f32 lbl_803868F0;
extern f32 lbl_803868F4;
extern f32 lbl_80386944;
extern s32 lbl_80386A68;
extern u32 lbl_80386A6C;
extern const f32 lbl_8038AC60;
extern const f32 lbl_8038AC64;
extern const f32 lbl_8038AC68;
extern const f32 lbl_8038AC6C;
extern const f32 lbl_8038AC70;

void fn_80164184(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0) {
    f32 sp84;
    M2C_UNK sp58;
    u32 sp54;
    s32 sp50;
    u32 sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    M2C_UNK sp20;
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    s32 temp_ctr_2;
    s32 temp_r0;
    u16 temp_r22;
    u16 temp_r4_2;
    u32 temp_ctr;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_ret;
    void *temp_r18;
    s32 phi_r0;
    s32 phi_r24;
    u8 *phi_r29;
    u32 phi_r0_2;
    u32 phi_r27;
    u32 phi_r25;
    f32 phi_f1;
    u8 *phi_r3;
    u32 phi_ctr;
    u32 phi_r4;
    s32 *phi_r5;
    s32 phi_ctr_2;
    s32 phi_r16;
    u8 *phi_r17;
    f32 phi_f1_2;
    s32 phi_r17_2;
    u32 phi_r16_2;
    u32 phi_r18;
    u32 phi_r4_2;

    __typeof__(fn_801884DC((u32) &lbl_802FA1F0, 1U)) __m2c_bw1;
    __typeof__(fn_801884DC((u32) &sp58, 0U)) __m2c_bw2;
    __typeof__(fn_801884DC((u32) &sp58, 0U)) __m2c_bw3;
    __typeof__(fn_801884DC((u32) &lbl_802FA1F0, 0U)) __m2c_bw4;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) >= 4U) {
        if ((M2C_FIELD(&lbl_802FA0B0, f32 *, 0) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 4) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 8) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0xC) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x10) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x14) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x18) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x1C) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x20) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x24) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x28) == lbl_8038AC60) && (M2C_FIELD(&lbl_802FA0B0, f32 *, 0x2C) == lbl_8038AC60)) {
            phi_r0 = -1;
        } else {
            fn_8015CE60(lbl_8038AC60, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_8015CD34();
            fn_8015D214((s32) &lbl_802FA3C0);
            fn_8015DD34(((s32)0), ((s32)0), ((s32)0));
            fn_8015DCC8();
            fn_8015D25C(&lbl_802FA400);
            fn_8015CD98();
            fn_8015CE60(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            phi_r0 = 0;
        }
        if (phi_r0 == 0) {
            temp_r22 = M2C_FIELD(arg0, u16 *, 0xA);
            phi_r24 = 0;
            phi_r29 = (unsigned char *) (arg0 + 0x20);
            phi_r27 = arg5;
            phi_r25 = arg6;
loop_104:
            if (phi_r24 < (s32) temp_r22) {
                temp_f1 = M2C_FIELD(phi_r29, f32 *, 4);
                temp_f2 = M2C_FIELD(phi_r29, f32 *, 0);
                temp_f3 = M2C_FIELD(phi_r29, f32 *, 8);
                temp_f31 = M2C_FIELD(&lbl_802FA3C0, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA3C0, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA3C0, f32 *, 0x18) * temp_f1)));
                phi_f1 = temp_f1;
                if ((u32) lbl_80385938 == 1U) {
                    temp_f1_2 = temp_f31 - M2C_FIELD(phi_r29, f32 *, 0xC);
                    ((s32)0);
                    phi_f1 = temp_f1_2;
                    if (temp_f1_2 == lbl_8038AC60) {
                        phi_r0_2 = 1U;
                    } else {
                        goto block_33;
                    }
                } else if ((u32) lbl_80385938 == 2U) {
                    temp_f0 = M2C_FIELD(phi_r29, f32 *, 0xC);
                    ((s32)0);
                    if ((temp_f31 - temp_f0) == lbl_803868F4) {
                        phi_r0_2 = 1U;
                    } else {
                        ((s32)0);
                        if ((temp_f31 + temp_f0) == lbl_803868F0) {
                            phi_r0_2 = 1U;
                        } else {
                            ((s32)0);
                            if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x30) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x20) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x10) * temp_f1)))) == temp_f0) {
                                phi_r0_2 = 1U;
                            } else {
                                ((s32)0);
                                if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x38) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x28) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 8) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x18) * temp_f1)))) == temp_f0) {
                                    phi_r0_2 = 1U;
                                } else {
                                    ((s32)0);
                                    if ((M2C_FIELD(&lbl_802FA380, f32 *, 0x34) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x24) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 4) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x14) * temp_f1)))) == temp_f0) {
                                        phi_r0_2 = 1U;
                                    } else {
                                        temp_f1_3 = M2C_FIELD(&lbl_802FA380, f32 *, 0x3C) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0x2C) * temp_f3) + ((M2C_FIELD(&lbl_802FA380, f32 *, 0xC) * temp_f2) + (M2C_FIELD(&lbl_802FA380, f32 *, 0x1C) * temp_f1)));
                                        ((s32)0);
                                        phi_f1 = temp_f1_3;
                                        if (temp_f1_3 == temp_f0) {
                                            phi_r0_2 = 1U;
                                        } else {
                                            goto block_33;
                                        }
                                    }
                                }
                            }
                        }
                    }
                } else {
block_33:
                    phi_r0_2 = 0U;
                }
                if (phi_r0_2 == 0U) {
                    fn_801658B0((u32) phi_r29, arg1, arg2, arg3, (u32) &spC, (u32) &sp8, phi_r27, phi_r25, phi_f1);
                    phi_r4 = 0U;
                    phi_r4_2 = 0U;
                    if (arg1 > 0U) {
                        temp_r5 = arg1 - 8;
                        if (arg1 > 8U) {
                            phi_r3 = (void *) arg2;
                            phi_ctr = (u32) (temp_r5 + 7) >> 3U;
                            if (temp_r5 > 0U) {
                                do {
                                    temp_r4 = phi_r4_2 + 8;
                                    M2C_FIELD(phi_r3, s32 *, 0) = (s32) (M2C_FIELD(phi_r3, s32 *, 0) + 0x80);
                                    M2C_FIELD(phi_r3, s32 *, 4) = (s32) (M2C_FIELD(phi_r3, s32 *, 4) + 0x80);
                                    M2C_FIELD(phi_r3, s32 *, 8) = (s32) (M2C_FIELD(phi_r3, s32 *, 8) + 0x80);
                                    M2C_FIELD(phi_r3, s32 *, 0xC) = (s32) (M2C_FIELD(phi_r3, s32 *, 0xC) + 0x80);
                                    M2C_FIELD(phi_r3, s32 *, 0x10) = (s32) (M2C_FIELD(phi_r3, s32 *, 0x10) + 0x80);
                                    M2C_FIELD(phi_r3, s32 *, 0x14) = (s32) (M2C_FIELD(phi_r3, s32 *, 0x14) + 0x80);
                                    M2C_FIELD(phi_r3, s32 *, 0x18) = (s32) (M2C_FIELD(phi_r3, s32 *, 0x18) + 0x80);
                                    M2C_FIELD(phi_r3, s32 *, 0x1C) = (s32) (M2C_FIELD(phi_r3, s32 *, 0x1C) + 0x80);
                                    temp_ctr = phi_ctr - 1;
                                    phi_r3 += 0x20;
                                    phi_ctr = temp_ctr;
                                    phi_r4 = temp_r4;
                                    *((s32 *) &phi_r4_2) = temp_r4;
                                } while (temp_ctr != 0);
                            }
                        }
                        phi_r5 = (int *) (arg2 + (phi_r4 * 4));
                        phi_ctr_2 = arg1 - phi_r4;
                        if (phi_r4 < arg1) {
                            do {
                                *phi_r5 += 0x80;
                                temp_ctr_2 = phi_ctr_2 - 1;
                                phi_r5 += 4;
                                phi_ctr_2 = temp_ctr_2;
                            } while (temp_ctr_2 != 0);
                        }
                    }
                    if (phi_r27 != 0) {
                        temp_r4_2 = M2C_FIELD(phi_r29, u16 *, 0x6C);
                        phi_r27 += M2C_FIELD(phi_r29, u16 *, 0x64) * M2C_FIELD(phi_r29, u8 *, 0x67) * 4;
                        if (temp_r4_2 != 0) {
                            phi_r25 += temp_r4_2 * M2C_FIELD(phi_r29, u8 *, 0x6F) * 4;
                        }
                    }
                    phi_r16 = (s32) M2C_FIELD(phi_r29, u8 *, 0x1B);
                    phi_r17 = M2C_FIELD(phi_r29, void **, 0x20);
loop_53:
                    if (phi_r16 != 0) {
                        temp_r0 = M2C_FIELD(phi_r17, s32 *, 0) & 0x0FFFFF00;
                        if (temp_r0 != 0x300) {
                            if (temp_r0 < 0x300) {
                                if (temp_r0 != 0x200) {

                                } else {
                                    goto block_51;
                                }
                            } else if (temp_r0 != 0x500) {

                            } else {
                                goto block_51;
                            }
                        } else {
block_51:
                            temp_r18 = (void *) (M2C_FIELD(phi_r29, s32 *, 0x1C) + (M2C_FIELD(phi_r17, u8 *, 0x19) * 8));
                            M2C_FIELD(temp_r18, u16 *, 4) = (u16) M2C_FIELD(phi_r29, u16 *, 0x64);
                            M2C_FIELD(temp_r18, s32 *, 0) = fn_8017528C();
                            fn_80175298(M2C_FIELD(temp_r18, s32 *, 0) + (M2C_FIELD(temp_r18, u8 *, 7) * (M2C_FIELD(temp_r18, u16 *, 4) * fn_801656FC(M2C_FIELD(temp_r18, u8 *, 6) & 0xF))));
                            fn_801818A4();
                        }
                        phi_r16 -= 1;
                        phi_r17 += 0x20;
                        goto loop_53;
                    }
                    sp40 = fn_8017528C();
                    fn_80189934();
                    if (M2C_FIELD(&lbl_802FA1F0, f32 *, 0x3C) != lbl_8038AC60) {
                        __m2c_bw1 = (fn_801884DC((u32) &lbl_802FA1F0, 1U));
                        phi_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
                    } else if (M2C_FIELD(phi_r29, u32 *, 0x10) & 0xF0000000) {
                        memcpy(&sp58, &lbl_802FA1F0, 0x40);
                        sp84 = -((lbl_8038AC64 * -sp84 * (f32) ((u32) M2C_FIELD(phi_r29, u32 *, 0x10) >> 0x1CU)) - sp84);
                        __m2c_bw2 = (fn_801884DC((u32) &sp58, 0U));
                        phi_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
                    } else if (arg4 == 2) {
                        memcpy(&sp58, &lbl_802FA1F0, 0x40);
                        sp84 = -((lbl_8038AC68 * (lbl_8038AC64 * -sp84)) - sp84);
                        __m2c_bw3 = (fn_801884DC((u32) &sp58, 0U));
                        phi_f1_2 = (*( f32 *)(void *)&__m2c_bw3);
                    } else {
                        __m2c_bw4 = (fn_801884DC((u32) &lbl_802FA1F0, 0U));
                        phi_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
                    }
                    temp_ret = fn_801695A4((u32) phi_r29, phi_f1_2, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_8016265C(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0), ((s32)0), ((s32)0));
                    fn_8018898C((s32) &lbl_802FA3C0, 0);
                    fn_80188B60((s32) &lbl_802FA400, 0);
                    if ((u32) lbl_80386A6C != 0U) {
                        fn_8018507C(0, 0, 0);
                    } else {
                        fn_8018507C(1, 3, (s32) (u8) lbl_8038594C);
                    }
                    fn_80189950((s32) (u8) lbl_80385940, (s32) (u8) lbl_80385944, (s32) (u8) lbl_80385948);
                    if ((arg4 == 0) && ((u8) M2C_FIELD((u32) phi_r29, u8 *, 0x19) != 0) && (((s32)0), ((farg0 == lbl_8038AC6C) != 0)) && (fn_801624D4((u32) phi_r29) != 0)) {
                        fn_80182178(9, spC, (s32) (u8) (M2C_FIELD(phi_r29, u8 *, 0x67) * fn_801656FC(M2C_FIELD(phi_r29, u8 *, 0x66) & 0xF)));
                        if ((u16) M2C_FIELD(phi_r29, u16 *, 0x6C) != 0) {
                            fn_80182178(0xA, sp8, (s32) (u8) (M2C_FIELD(phi_r29, u8 *, 0x6F) * fn_801656FC(M2C_FIELD(phi_r29, u8 *, 0x6E) & 0xF)));
                        }
                        fn_801818A4();
                        sp44 = fn_8017528C() - sp40;
                        if (((u8) M2C_FIELD(phi_r29, u8 *, 0x7F) == 0) || ((u8) M2C_FIELD(phi_r29, u8 *, 0x18) != 1)) {
                            M2C_FIELD(phi_r29, u8 *, 0x18) = 3U;
                            fn_80181810(M2C_FIELD(phi_r29, s32 *, 0x78), 0x1000);
                            fn_801651D0((u32) phi_r29, (u32) &sp20, 0U, 0U, 0U, 0U, ((s32)0));
                            fn_80169C44(phi_r29, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(phi_r29, f32 *, 0x4C)), ((s32)0)), (s32) &sp20, 0, NULL);
                            M2C_FIELD(phi_r29, u16 *, 0x7C) = fn_80181854();
                            M2C_FIELD(phi_r29, u8 *, 0x7F) = 1U;
                            DCFlushRange((void *) M2C_FIELD(phi_r29, s32 *, 0x78), (s32) M2C_FIELD(phi_r29, u16 *, 0x7C));
                        }
                        sp48 = M2C_FIELD(phi_r29, s32 *, 0x78);
                        sp4C = (u32) M2C_FIELD(phi_r29, u16 *, 0x7C);
                        sp50 = M2C_FIELD(phi_r29, s32 *, 0x58);
                        sp54 = M2C_FIELD(phi_r29, u32 *, 0x5C);
                        phi_r17_2 = 0;
                        phi_r16_2 = 3U;
                        phi_r18 = 1U;
                    } else {
                        M2C_FIELD(phi_r29, u8 *, 0x7F) = 0U;
                        temp_r3 = fn_801651D0((u32) phi_r29, (u32) &sp20, arg4, (u32) &sp10, (u32) spC, (u32) sp8, ((s32)0));
                        phi_r17_2 = (s32) temp_r3;
                        if (temp_r3 != 4) {
                            fn_80169C44(phi_r29, fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(phi_r29, f32 *, 0x4C)), ((s32)0)), (s32) &sp20, (s32) temp_r3, &sp10);
                        }
                        fn_801818A4();
                        sp44 = fn_8017528C() - sp40;
                        sp48 = M2C_FIELD(phi_r29, s32 *, 0x58);
                        sp4C = M2C_FIELD(phi_r29, u32 *, 0x5C);
                        /* add `extern f32 fn_80169BE8(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r3_2 = fn_80169BE8(&sp50);
                        sp54 = temp_r3_2;
                        if (temp_r3_2 != 0U) {
                            phi_r16_2 = 3U;
                            phi_r18 = 5U;
                        } else {
                            phi_r16_2 = 2U;
                            phi_r18 = 1U;
                        }
                    }
                    if (phi_r17_2 != 4) {
                        if (phi_r17_2 < 4) {
                            if (phi_r17_2 < 2) {
                                goto block_84;
                            }
                            fn_80176A14((u32) &sp40, phi_r16_2, phi_r18, -temp_f31);
                        } else {
block_84:
                            if ((u32) lbl_80386A6C != 0U) {
                                fn_80176990(&sp40, (s32) phi_r16_2, (s32) phi_r18);
                            } else {
                                switch ((s32) lbl_80386A68) { /* irregular */
                                case 0:
                                    if (M2C_FIELD(phi_r29, u32 *, 0x10) & 8) {
                                        fn_80176990(&sp40, (s32) phi_r16_2, (s32) phi_r18);
                                    } else if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(phi_r29, f32 *, 0x4C)), ((s32)0)) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(phi_r29, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                        fn_80176A14((u32) &sp40, phi_r16_2, phi_r18, -temp_f31);
                                    } else {
                                        fn_80176834((u32) &sp40, phi_r16_2, phi_r18, -temp_f31);
                                    }
                                    break;
                                case 1:
                                    fn_80176990(&sp40, (s32) phi_r16_2, (s32) phi_r18);
                                    break;
                                case 2:
                                    if ((fn_801EFB1C(lbl_8038AC70 * (farg0 * M2C_FIELD(phi_r29, f32 *, 0x4C)), ((s32)0)) < 0xFFU) || ((u8) M2C_FIELD(M2C_FIELD(phi_r29, void **, 0x20), u8 *, 0x1E) <= 0xFU)) {
                                        fn_80176B70(&sp40, (s32) phi_r16_2, (s32) phi_r18);
                                    } else {
                                        fn_80176834((u32) &sp40, phi_r16_2, phi_r18, lbl_80386944);
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
                phi_r24 += 1;
                phi_r29 += 0x80;
                goto loop_104;
            }
            if (((u32) lbl_80386A6C == 0U) && ((u32) lbl_80386A68 == 2U)) {
                fn_80176BF0(((s32)0));
            }
        }
    }
}
