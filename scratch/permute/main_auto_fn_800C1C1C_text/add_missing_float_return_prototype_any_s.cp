#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80015AB8(M2C_UNK);
extern "C" M2C_UNK fn_8001DBB8(M2C_UNK);
extern "C" M2C_UNK fn_800C25B8(M2C_UNK);
extern "C" M2C_UNK fn_8015F430();

s32 fn_800C25B8(M2C_UNK);                           /* extern */
extern "C" s32 fn_80126778(M2C_UNK);                           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern "C" u8 *lbl_80386118;
extern "C" s32 lbl_80386124;
extern "C" const f32 lbl_80388FE8;
extern "C" const f32 lbl_80389038;
extern "C" const f32 lbl_803890C8;

extern "C" u32 fn_800C1C1C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    f32 temp_f2;
    s32 var_r7;
    void *temp_r3_3;
    s32 temp_r3_7;
    s32 var_r0;
    s32 var_r26;
    s32 var_r4_4;
    s32 var_r5_3;
    s32 var_r5_6;
    s32 var_r5_7;
    u32 temp_r3_4;
    s32 var_r7_2;
    s32 var_r7_4;
    s32 var_r7_5;
    s32 var_r7_8;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_3;
    s32 var_r8_4;
    s32 var_r8_5;
    u16 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r3;
    s16 var_r0_2;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 var_ctr;
    u32 var_ctr_2;
    u32 var_ctr_3;
    u32 var_r27;
    u32 var_r28;
    u32 var_r6;
    u32 var_r6_2;
    u32 var_r6_3;
    u32 var_r6_4;
    u32 var_r6_5;
    u8 temp_r6;
    u8 temp_r6_2;
    u8 temp_r6_3;
    void **var_r4;
    void **var_r4_2;
    void **var_r4_3;
    void **var_r9;
    void **var_r9_2;
    void **var_r9_3;
    void **var_r9_4;
    void **var_r9_5;
    void *temp_r3_2;
    s32 temp_r24;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r3_3;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r5_4;
    u8 *var_r5_5;
    u8 *var_r5_8;
    u8 *var_r7_3;
    u8 *var_r7_6;
    u8 *var_r7_7;

    temp_r3 = fn_8001DBB8(0U);
    if (temp_r3 == 0) {
        return 0U;
    }
    var_r27 = arg0;
    var_r28 = 0U;
loop_188:
    if (var_r28 < arg1) {
        if (((u8) M2C_FIELD(var_r27, u8 *, 0xD) != 0) || (M2C_FIELD(var_r27, f32 *, 0x18) > lbl_80388FE8)) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            temp_r0 = M2C_FIELD(var_r27, u16 *, 4);
            switch (temp_r0) {
            case 5:
                var_r26 = 0;
                if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0xD) {
                    if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0xD) {
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0xA) {
                            goto block_116;
                        }
                        if (M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) <= 0) {
                            var_r26 = 1;
                        } else {
                            temp_r3_2 = M2C_FIELD(temp_r3, void **, 0x100);
                            if ((temp_r3_2 != NULL) && ((u16) M2C_FIELD(temp_r3_2, u16 *, 0xEA) == 0) && ((u8) M2C_FIELD(var_r27, u8 *, 0xF) == 0)) {
                                /* add `extern f32 fn_80126778(s32);` at file scope if retail shows a bare `bl` with no conversion */
                                temp_r24 = fn_80126778(0x59);
                                if ((fn_80126778(0xD) + temp_r24) == 0) {
                                    if (((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x90) || ((s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xBC) == 0x91)) {
                                        if (((s32) lbl_80386124 != 0) && ((void *) lbl_80386118 != NULL)) {
                                            var_r9 = (void **) (lbl_80386118 + 0x40);
                                            if (var_r9 != NULL) {
                                                lbl_80386124 = 0;
                                                var_r7 = 0;
                                                var_r8 = 0;
loop_36:
                                                if (var_r7 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                                                    var_r5 = (unsigned char *) (*var_r9);
                                                    var_r6 = 0U;
loop_34:
                                                    if (var_r6 < (u32) *(var_r8 + (lbl_80386118 + 0x58))) {
                                                        if ((s32) M2C_FIELD(var_r5, u8 *, 0xD) != 1) {

                                                        } else {
                                                            M2C_FIELD(var_r5, u8 *, 0xD) = 0U;
                                                        }
                                                        var_r6 += 1;
                                                        var_r5 += 0x20;
                                                        goto loop_34;
                                                    }
                                                    var_r8 += 4;
                                                    var_r7 += 1;
                                                    var_r9 += 4;
                                                    goto loop_36;
                                                }
                                            }
                                        }
                                        fn_800C25B8(0x1FA);
                                    } else {
                                        var_r26 = 1;
                                    }
                                } else {
                                    var_r26 = 1;
                                }
                                M2C_FIELD(var_r27, u8 *, 0xF) = (u8) (M2C_FIELD(var_r27, u8 *, 0xF) + 1);
                            }
                        }
                    } else if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0x17) {
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0x15) {
                            goto block_116;
                        }
                        if (((u8) M2C_FIELD(var_r27, u8 *, 0xF) == 0) && ((u16) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u16 *, 0xEA) == 0)) {
                            if (((s32) lbl_80386124 != 0) && ((void *) lbl_80386118 != NULL)) {
                                var_r9_2 = (void **) (lbl_80386118 + 0x40);
                                if (var_r9_2 != NULL) {
                                    lbl_80386124 = 0;
                                    var_r7_2 = 0;
                                    var_r8_2 = 0;
loop_104:
                                    if (var_r7_2 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                                        var_r5_2 = (unsigned char *) (*var_r9_2);
                                        var_r6_2 = 0U;
loop_102:
                                        if (var_r6_2 < (u32) *(var_r8_2 + (lbl_80386118 + 0x58))) {
                                            if ((s32) M2C_FIELD(var_r5_2, u8 *, 0xD) != 1) {

                                            } else {
                                                M2C_FIELD(var_r5_2, u8 *, 0xD) = 0U;
                                            }
                                            var_r6_2 += 1;
                                            var_r5_2 += 0x20;
                                            goto loop_102;
                                        }
                                        var_r8_2 += 4;
                                        var_r7_2 += 1;
                                        var_r9_2 += 4;
                                        goto loop_104;
                                    }
                                }
                            }
                            fn_800C25B8(0x42A);
                            M2C_FIELD(var_r27, u8 *, 0xF) = (u8) (M2C_FIELD(var_r27, u8 *, 0xF) + 1);
                        }
                        var_r7_3 = lbl_80386118;
                        var_r5_3 = 0;
                        temp_r6 = M2C_FIELD(var_r7_3, u8 *, 0x68);
                        var_r4 = (void **) (var_r7_3 + 0x40);
loop_112:
                        if (var_r5_3 >= (s32) temp_r6) {
                            var_r3 = (u8 *) 0;
                        } else {
                            temp_r0_2 = M2C_FIELD(var_r7_3, u32 *, 0x58);
                            var_r3 = (unsigned char *) (*var_r4);
                            var_ctr = temp_r0_2;
                            if (temp_r0_2 > 0U) {
loop_108:
                                if ((s32) M2C_FIELD(var_r3, u16 *, 4) == 0x42A) {

                                } else {
                                    var_r3 += 0x20;
                                    var_ctr -= 1;
                                    if (var_ctr == 0U) {
                                        goto block_111;
                                    }
                                    goto loop_108;
                                }
                            } else {
block_111:
                                var_r7_3 += 4;
                                var_r5_3 += 1;
                                var_r4 += 4;
                                goto loop_112;
                            }
                        }
                        if ((u8) M2C_FIELD(var_r3, u8 *, 0xD) == 4) {
                            fn_800C25B8(0x42C);
                        }
                    } else {
block_116:
                        if (M2C_FIELD(&lbl_802A2B60, s16 *, 0x18) <= 0) {
                            var_r26 = 1;
                        }
                    }
                } else {
                    if (((u8) M2C_FIELD(var_r27, u8 *, 0xF) == 0) && ((u16) M2C_FIELD(M2C_FIELD(temp_r3, void **, 0x100), u16 *, 0xEA) == 0)) {
                        if (fn_80015AB8(0) & 1) {
                            if (((s32) lbl_80386124 != 0) && ((void *) lbl_80386118 != NULL)) {
                                var_r9_3 = (void **) (lbl_80386118 + 0x40);
                                if (var_r9_3 != NULL) {
                                    lbl_80386124 = 0;
                                    var_r7_4 = 0;
                                    var_r8_3 = 0;
loop_55:
                                    if (var_r7_4 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                                        var_r5_4 = (unsigned char *) (*var_r9_3);
                                        var_r6_3 = 0U;
loop_53:
                                        if (var_r6_3 < (u32) *(var_r8_3 + (lbl_80386118 + 0x58))) {
                                            if ((s32) M2C_FIELD(var_r5_4, u8 *, 0xD) != 1) {

                                            } else {
                                                M2C_FIELD(var_r5_4, u8 *, 0xD) = 0U;
                                            }
                                            var_r6_3 += 1;
                                            var_r5_4 += 0x20;
                                            goto loop_53;
                                        }
                                        var_r8_3 += 4;
                                        var_r7_4 += 1;
                                        var_r9_3 += 4;
                                        goto loop_55;
                                    }
                                }
                            }
                            fn_800C25B8(0x28B);
                        } else {
                            if (((s32) lbl_80386124 != 0) && ((void *) lbl_80386118 != NULL)) {
                                var_r9_4 = (void **) (lbl_80386118 + 0x40);
                                if (var_r9_4 != NULL) {
                                    lbl_80386124 = 0;
                                    var_r7_5 = 0;
                                    var_r8_4 = 0;
loop_68:
                                    if (var_r7_5 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                                        var_r5_5 = (unsigned char *) (*var_r9_4);
                                        var_r6_4 = 0U;
loop_66:
                                        if (var_r6_4 < (u32) *(var_r8_4 + (lbl_80386118 + 0x58))) {
                                            if ((s32) M2C_FIELD(var_r5_5, u8 *, 0xD) != 1) {

                                            } else {
                                                M2C_FIELD(var_r5_5, u8 *, 0xD) = 0U;
                                            }
                                            var_r6_4 += 1;
                                            var_r5_5 += 0x20;
                                            goto loop_66;
                                        }
                                        var_r8_4 += 4;
                                        var_r7_5 += 1;
                                        var_r9_4 += 4;
                                        goto loop_68;
                                    }
                                }
                            }
                            fn_800C25B8(0x28D);
                        }
                        M2C_FIELD(var_r27, u8 *, 0xF) = (u8) (M2C_FIELD(var_r27, u8 *, 0xF) + 1);
                    }
                    var_r7_6 = lbl_80386118;
                    var_r5_6 = 0;
                    temp_r6_2 = M2C_FIELD(var_r7_6, u8 *, 0x68);
                    var_r4_2 = (void **) (var_r7_6 + 0x40);
loop_77:
                    if (var_r5_6 >= (s32) temp_r6_2) {
                        var_r3_2 = (u8 *) 0;
                    } else {
                        temp_r0_3 = M2C_FIELD(var_r7_6, u32 *, 0x58);
                        var_r3_2 = (unsigned char *) (*var_r4_2);
                        var_ctr_2 = temp_r0_3;
                        if (temp_r0_3 > 0U) {
loop_73:
                            if ((s32) M2C_FIELD(var_r3_2, u16 *, 4) == 0x28B) {

                            } else {
                                var_r3_2 += 0x20;
                                var_ctr_2 -= 1;
                                if (var_ctr_2 == 0U) {
                                    goto block_76;
                                }
                                goto loop_73;
                            }
                        } else {
block_76:
                            var_r7_6 += 4;
                            var_r5_6 += 1;
                            var_r4_2 += 4;
                            goto loop_77;
                        }
                    }
                    if ((u8) M2C_FIELD(var_r3_2, u8 *, 0xD) == 4) {
                        fn_800C25B8(0x28C);
                    }
                    var_r7_7 = lbl_80386118;
                    var_r5_7 = 0;
                    temp_r6_3 = M2C_FIELD(var_r7_7, u8 *, 0x68);
                    var_r4_3 = (void **) (var_r7_7 + 0x40);
loop_87:
                    if (var_r5_7 >= (s32) temp_r6_3) {
                        var_r3_3 = (u8 *) 0;
                    } else {
                        temp_r0_4 = M2C_FIELD(var_r7_7, u32 *, 0x58);
                        var_r3_3 = (unsigned char *) (*var_r4_3);
                        var_ctr_3 = temp_r0_4;
                        if (temp_r0_4 > 0U) {
loop_83:
                            if ((s32) M2C_FIELD(var_r3_3, u16 *, 4) == 0x28D) {

                            } else {
                                var_r3_3 += 0x20;
                                var_ctr_3 -= 1;
                                if (var_ctr_3 == 0U) {
                                    goto block_86;
                                }
                                goto loop_83;
                            }
                        } else {
block_86:
                            var_r7_7 += 4;
                            var_r5_7 += 1;
                            var_r4_3 += 4;
                            goto loop_87;
                        }
                    }
                    if ((u8) M2C_FIELD(var_r3_3, u8 *, 0xD) == 4) {
                        fn_800C25B8(0x28E);
                    }
                }
                if (var_r26 != 0) {
                    M2C_FIELD(var_r27, s16 *, 6) = (s16) ((fn_8015F430() % 3) + 5);
                    if (((s32) lbl_80386124 != 0) && ((void *) lbl_80386118 != NULL)) {
                        var_r9_5 = (void **) (lbl_80386118 + 0x40);
                        if (var_r9_5 != NULL) {
                            lbl_80386124 = 0;
                            var_r7_8 = 0;
                            var_r8_5 = 0;
loop_130:
                            if (var_r7_8 < (s32) M2C_FIELD(lbl_80386118, u8 *, 0x68)) {
                                var_r5_8 = (unsigned char *) (*var_r9_5);
                                var_r6_5 = 0U;
loop_128:
                                if (var_r6_5 < (u32) *(var_r8_5 + (lbl_80386118 + 0x58))) {
                                    if ((s32) M2C_FIELD(var_r5_8, u8 *, 0xD) != 1) {

                                    } else {
                                        M2C_FIELD(var_r5_8, u8 *, 0xD) = 0U;
                                    }
                                    var_r6_5 += 1;
                                    var_r5_8 += 0x20;
                                    goto loop_128;
                                }
                                var_r8_5 += 4;
                                var_r7_8 += 1;
                                var_r9_5 += 4;
                                goto loop_130;
                            }
                        }
                    }
                    if (fn_800C25B8(5) < 0) {
                        fn_800C25B8(4);
                    }
                }
                break;
            case 14:
                if (temp_r3 != 0) {
                    temp_r3_3 = M2C_FIELD(temp_r3, void **, 0x104);
                    if (temp_r3_3 != NULL) {
                        var_r4_4 = 0;
                        if (M2C_FIELD(temp_r3_3, s16 *, 0x228) != 0) {
                            var_r4_4 = 1;
                            if (M2C_FIELD(temp_r3_3, s16 *, 0x22A) != 0) {
                                var_r4_4 = 2;
                                if (M2C_FIELD(temp_r3_3, s16 *, 0x22C) != 0) {
                                    var_r4_4 = 3;
                                }
                            }
                        }
                        if ((var_r4_4 >= 3) && ((s32) (fn_8015F430() % 10) >= 4)) {
                            temp_r3_4 = fn_8015F430() % 6;
                            var_r0_2 = temp_r3_4 + 0x11;
                            if (temp_r3_4 >= 3U) {
                                var_r0_2 = temp_r3_4 + 0xB;
                            }
                            M2C_FIELD(var_r27, s16 *, 6) = var_r0_2;
                            fn_800C25B8(0xE);
                        }
                    }
                }
                break;
            case 21:
                if ((temp_r3 != 0) && (lbl_80388FE8 != M2C_FIELD(temp_r3, f32 *, 0x264))) {
                    temp_f2 = M2C_FIELD(var_r27, f32 *, 0x1C);
                    if (temp_f2 < lbl_80388FE8) {
                        M2C_FIELD(var_r27, f32 *, 0x1C) = (f32) lbl_80388FE8;
                    } else if (temp_f2 > lbl_803890C8) {
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) == 0) {
                            M2C_FIELD(var_r27, s16 *, 6) = (s16) ((fn_8015F430() % 3) + 0x15);
                        } else {
                            temp_r3_5 = fn_8015F430();
                            temp_r3_6 = temp_r3_5 >> 0x1FU;
                            temp_r0_5 = (temp_r3_5 << 0x1E) - temp_r3_6;
                            temp_r3_7 = ((temp_r0_5 << 2) | (temp_r0_5 >> 0x1EU)) + temp_r3_6;
                            if (temp_r3_7 != 3) {
                                M2C_FIELD(var_r27, s16 *, 6) = (s16) (temp_r3_7 + 0x15);
                            } else {
                                M2C_FIELD(var_r27, s16 *, 6) = 0xB1;
                            }
                        }
                        fn_800C25B8(0x15);
                        M2C_FIELD(var_r27, f32 *, 0x1C) = (f32) lbl_80389038;
                    }
                } else {
                    M2C_FIELD(var_r27, f32 *, 0x1C) = (f32) lbl_80389038;
                }
                break;
            case 1:
                if ((u8) M2C_FIELD(var_r27, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r27, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r27, u8 *, 0xF) = 0U;
                }
                if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 1) {
                    if ((s32) M2C_FIELD(var_r27, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0x17) {
                            if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) < 0x15) {
                                goto block_165;
                            }
                            fn_800C25B8(0x2CC);
                        } else {
block_165:
                            fn_800C25B8(1);
                        }
                        M2C_FIELD(var_r27, u8 *, 0xF) = (u8) (M2C_FIELD(var_r27, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(var_r27, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r27, u16 *, 0x10) = 0U;
                }
                break;
            case 3:
                if ((u8) M2C_FIELD(var_r27, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r27, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r27, u8 *, 0xF) = 0U;
                }
                if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 2) {
                    if ((s32) M2C_FIELD(var_r27, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        if ((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) != 0xD) {
                            fn_800C25B8(3);
                        } else {
                            fn_800C25B8(0x294);
                        }
                        M2C_FIELD(var_r27, u8 *, 0xF) = (u8) (M2C_FIELD(var_r27, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(var_r27, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r27, u16 *, 0x10) = 0U;
                }
                break;
            case 2:
                if ((u8) M2C_FIELD(var_r27, u8 *, 0xF) != 0) {
                    M2C_FIELD(var_r27, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                    M2C_FIELD(var_r27, u8 *, 0xF) = 0U;
                }
                if ((s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) == 3) {
                    if ((s32) M2C_FIELD(var_r27, u16 *, 0x10) != (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20)) {
                        fn_800C25B8(2);
                        M2C_FIELD(var_r27, u8 *, 0xF) = (u8) (M2C_FIELD(var_r27, u8 *, 0xF) + 1);
                    }
                    M2C_FIELD(var_r27, u16 *, 0x10) = (u16) M2C_FIELD(&lbl_802A2D20, u8 *, 0x20);
                } else {
                    M2C_FIELD(var_r27, u16 *, 0x10) = 0U;
                }
                break;
            }
        }
        var_r28 += 1;
        var_r27 += 0x20;
        goto loop_188;
    }
    return 0U;
}
