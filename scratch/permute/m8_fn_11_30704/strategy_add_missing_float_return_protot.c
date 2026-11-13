#include "types.h"

extern M2C_UNK fn_11_31560();                              /* extern */
extern M2C_UNK fn_11_31B1C();                              /* extern */
extern s32 fn_11_32010();               /* extern */
extern M2C_UNK fn_11_34784();                            /* extern */
extern M2C_UNK fn_11_3499C();            /* extern */
extern M2C_UNK fn_11_3569C();                              /* extern */
extern M2C_UNK fn_800C2A5C();                              /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1480;
__declspec(section ".data") extern f32 lbl_11_rodata_1484;
__declspec(section ".data") extern f32 lbl_11_rodata_1488;
extern M2C_UNK lbl_802A2B60;
extern u8 *lbl_80386450;

void fn_11_30704(void *arg0, u32 arg2) {
    f32 temp_f1;
    f32 temp_f1_2;
    s16 temp_r0;
    s16 temp_r0_4;
    s16 temp_r0_5;
    s16 var_ctr_2;
    s32 *var_r7_2;
    s32 temp_r0_3;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r28_3;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_ret;
    s32 temp_ret_2;
    s32 var_ctr;
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r28_3;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r7;
    u32 temp_r0_2;
    u32 temp_r3;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r4;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r6;
    u8 temp_r9;
    u8 *temp_r3_4;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r5;
    u8 *var_r6_2;

    temp_r4 = M2C_FIELD(arg0, u32 *, 0x34);
    switch (temp_r4) {                              /* switch 1 */
    case 0:                                         /* switch 1 */
        if ((void *) lbl_80386450 == NULL) {
            M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
        } else {
            M2C_FIELD(arg0, u32 *, 0x34) = 1U;
        }
        break;
    case 1:                                         /* switch 1 */
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 3U) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0x1E) {
                do {
                    var_r28 = 0;
                    if ((void *) lbl_80386450 != NULL) {
                        temp_r28 = fn_11_32010(arg0, 0U, 2);
                        var_r28 = temp_r28 + fn_11_32010(arg0, M2C_FIELD(lbl_80386450, u8 *, 0xC4), 2);
                    }
                } while (var_r28 != 0);
            }
            if (fn_8001DBB8(0U) != 0) {
                if ((s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF) == 1) {
                    fn_11_31B1C();
                }
                temp_ret = fn_8010C6BC((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C));
                fn_8010C3C4(temp_ret, (u32) (u64) temp_ret, ((s32)0));
                M2C_FIELD(arg0, u32 *, 0x34) = 2U;
            }
        }
        break;
    case 2:                                         /* switch 1 */
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 5U) {
            do {
                var_r28_2 = 0;
                if ((void *) lbl_80386450 != NULL) {
                    temp_r28_2 = fn_11_32010(arg0, 0U, 2);
                    var_r28_2 = temp_r28_2 + fn_11_32010(arg0, M2C_FIELD(lbl_80386450, u8 *, 0xC4), 2);
                }
            } while (var_r28_2 != 0);
            if ((void *) lbl_80386450 != NULL) {
                if ((s32) M2C_FIELD(lbl_80386450, s32 *, 0x11C) == 1) {
                    fn_801048D4(1);
                } else {
                    temp_r0 = M2C_FIELD(lbl_80386450, s16 *, 0xD0);
                    switch (temp_r0) {              /* switch 2; irregular */
                    default:                        /* switch 2 */
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 8) {
                            fn_801048D4(0);
                        } else {
                            fn_801048D4(1);
                        }
                        break;
                    case 6:                         /* switch 2 */
                        fn_801048D4(0);
                        break;
                    case 5:                         /* switch 2 */
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) == 3) {
                            fn_801048D4(1);
                        } else {
                            fn_801048D4(0);
                        }
                        break;
                    }
                }
            }
            M2C_FIELD(lbl_80386450, s16 *, 0xE4) = 0;
            M2C_FIELD(lbl_80386450, s16 *, 0xE6) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
        }
        break;
    case 3:                                         /* switch 1 */
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5) && ((void *) lbl_80386450 != NULL)) {
            temp_r3 = fn_8001DBB8(0U);
            if ((temp_r3 != 0) && ((s16) M2C_FIELD(temp_r3, s16 *, 0xDE) > 0)) {
                fn_11_32010(arg0, 0U, 2);
                if ((u8) M2C_FIELD(lbl_80386450, u8 *, 0xC4) != 0) {
                    fn_11_32010(arg0, 2U);
                }
            }
        }
        if ((u8) M2C_FIELD(lbl_80386450, u8 *, 0xC4) != (u8) M2C_FIELD(lbl_80386450, u8 *, 0xC6)) {
            M2C_FIELD(arg0, u32 *, 0x34) = 4U;
        }
        break;
    case 4:                                         /* switch 1 */
        temp_r6 = M2C_FIELD(lbl_80386450, u8 *, 0xC4);
        temp_r3_2 = M2C_FIELD(lbl_80386450, u8 *, 0xC6);
        if ((s32) (temp_r3_2 - temp_r6) < 0x20) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 7) {
                if (((s8) M2C_FIELD(lbl_80386450, u8 *, 0xDC) == 0) || ((s32) (temp_r6 & 0xF0) != (s32) (temp_r3_2 & 0xF0))) {
                    fn_11_3569C();
                    M2C_FIELD(lbl_80386450, u8 *, 0xDD) = 1U;
                }
                M2C_FIELD(arg0, u32 *, 0x34) = 7U;
            } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 0xB) {
                M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) | 0x20);
                M2C_FIELD(arg0, u32 *, 0x34) = 5U;
            } else {
                M2C_FIELD(arg0, u32 *, 0x34) = 5U;
            }
        } else {
            M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
        }
        break;
    case 5:                                         /* switch 1 */
        if ((s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0) != (s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC6) & 0xF0)) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 7U) {
                M2C_FIELD(arg0, u32 *, 0x34) = 6U;
            }
        } else {
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r4 + 1);
        }
        break;
    case 6:                                         /* switch 1 */
        temp_r7 = M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0;
        temp_r6_2 = M2C_FIELD(lbl_80386450, u8 *, 0xC6) & 0xF0;
        if (temp_r7 != temp_r6_2) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) != 8) {
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) > 7U) {
                    if (((s8) M2C_FIELD(lbl_80386450, u8 *, 0xDC) == 0) || (temp_r7 != temp_r6_2)) {
                        fn_11_3569C();
                        M2C_FIELD(lbl_80386450, u8 *, 0xDD) = 1U;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = 0xAU;
                } else if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 5U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 2U)) {
                    if (((s8) M2C_FIELD(lbl_80386450, u8 *, 0xDC) == 0) || (temp_r7 != temp_r6_2)) {
                        fn_11_3569C();
                        M2C_FIELD(lbl_80386450, u8 *, 0xDD) = 1U;
                    }
                    M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
                }
            } else {
                if (((s8) M2C_FIELD(lbl_80386450, u8 *, 0xDC) == 0) || (temp_r7 != temp_r6_2)) {
                    fn_11_3569C();
                    M2C_FIELD(lbl_80386450, u8 *, 0xDD) = 1U;
                }
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            }
        } else {
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r4 + 1);
        }
        break;
    case 7:                                         /* switch 1 */
        temp_r9 = M2C_FIELD(lbl_80386450, u8 *, 0xC6);
        if ((s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0) != (s32) (temp_r9 & 0xF0)) {
            var_r6 = 0;
            if ((s32) M2C_FIELD(lbl_80386450, u8 *, 0xDD) == 1) {
                var_r5 = lbl_80386450;
                var_r7 = 0;
loop_93:
                if (var_r7 < 8) {
                    temp_r0_2 = M2C_FIELD(var_r5, u32 *, 0);
                    if (temp_r0_2 >= 0x10U) {
                        if (temp_r0_2 != temp_r9) {
                            var_r4 = M2C_FIELD(var_r5, void **, 8);
                            var_r7 = 0;
                            var_ctr = 0x40;
                            do {
                                if (!(M2C_FIELD(var_r4, u8 *, 4) & 2)) {
                                    var_r6 = M2C_FIELD(var_r4, s16 *, 0) + ((s8) M2C_FIELD(var_r4, u8 *, 0xA) + var_r6);
                                }
                                if (!(M2C_FIELD(var_r4, u8 *, 0x10) & 2)) {
                                    var_r6 = M2C_FIELD(var_r4, s16 *, 0xC) + ((s8) M2C_FIELD(var_r4, u8 *, 0x16) + var_r6);
                                }
                                if (!(M2C_FIELD(var_r4, u8 *, 0x1C) & 2)) {
                                    var_r6 = M2C_FIELD(var_r4, s16 *, 0x18) + ((s8) M2C_FIELD(var_r4, u8 *, 0x22) + var_r6);
                                }
                                if (!(M2C_FIELD(var_r4, u8 *, 0x28) & 2)) {
                                    var_r6 = M2C_FIELD(var_r4, s16 *, 0x24) + ((s8) M2C_FIELD(var_r4, u8 *, 0x2E) + var_r6);
                                }
                                var_r7 += 4;
                                var_r4 += 0x30;
                                var_ctr -= 1;
                            } while (var_ctr != 0);
                            goto block_92;
                        }
                    } else {
block_92:
                        var_r7 += 1;
                        var_r5 += 0x18;
                        goto loop_93;
                    }
                }
            }
            temp_r0_3 = CLZ(var_r6);
            if (((((1 << (temp_r0_3 & 0x1F)) & 1) | ((1 >> (0x20 - (temp_r0_3 & 0x1F))) & 1)) > 0) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 5)) {
                M2C_FIELD(lbl_80386450, u8 *, 0xC5) = temp_r9;
                M2C_FIELD(arg0, u32 *, 0x34) = 8U;
            }
        } else {
            M2C_FIELD(lbl_80386450, u8 *, 0xC5) = temp_r9;
            M2C_FIELD(arg0, u32 *, 0x34) = 8U;
        }
        break;
    case 8:                                         /* switch 1 */
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 5U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 3U)) {
            if ((s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0) != (s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC5) & 0xF0)) {
                fn_8010C3C4(0xBU, (u32) lbl_80386450, arg2);
            }
            var_r6_2 = NULL;
            M2C_FIELD(lbl_80386450, u8 *, 0xC4) = (u8) M2C_FIELD(lbl_80386450, u8 *, 0xC5);
            M2C_FIELD(lbl_80386450, u8 *, 0xDD) = 0U;
            temp_r3_3 = M2C_FIELD(lbl_80386450, u8 *, 0xC4);
            if ((void *) lbl_80386450 != NULL) {
                if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 4);
                } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 0x1C);
                } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 0x34);
                } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x48) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 0x4C);
                } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x60) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 0x64);
                } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x78) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 0x7C);
                } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x90) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 0x94);
                } else if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0xA8) == temp_r3_3) {
                    var_r6_2 = M2C_FIELD(lbl_80386450, void **, 0xAC);
                }
                if ((var_r6_2 != NULL) && ((s32) M2C_FIELD(var_r6_2, s32 *, 4) != 0)) {
                    var_r7_2 = (int *) (var_r6_2 + M2C_FIELD(var_r6_2, s32 *, 8));
                    M2C_FIELD(lbl_80386450, f32 *, 0x1E0) = (f32) lbl_11_rodata_1480;
                    var_r5_2 = 0;
                    M2C_FIELD(lbl_80386450, f32 *, 0x1E4) = (f32) lbl_11_rodata_1484;
loop_130:
                    if (var_r5_2 < (s32) M2C_FIELD(var_r6_2, s32 *, 4)) {
                        temp_r3_4 = var_r6_2 + *var_r7_2;
                        temp_r0_4 = M2C_FIELD(temp_r3_4, s16 *, 2);
                        var_r4_2 = temp_r3_4 + 0x20;
                        var_ctr_2 = temp_r0_4;
                        if (temp_r0_4 > 0) {
loop_123:
                            if ((s16) M2C_FIELD(var_r4_2, s16 *, 0) == 0xC) {
                                temp_f1 = M2C_FIELD(var_r4_2, f32 *, 0xC);
                                if (lbl_11_rodata_1488 != temp_f1) {
                                    M2C_FIELD(lbl_80386450, f32 *, 0x1E0) = temp_f1;
                                }
                                temp_f1_2 = M2C_FIELD(var_r4_2, f32 *, 0x10);
                                if (lbl_11_rodata_1488 != temp_f1_2) {
                                    M2C_FIELD(lbl_80386450, f32 *, 0x1E4) = temp_f1_2;
                                }
                            } else {
                                var_r4_2 += 0x20;
                                var_ctr_2 -= 1;
                                if (var_ctr_2 == 0) {
                                    goto block_129;
                                }
                                goto loop_123;
                            }
                        } else {
block_129:
                            var_r7_2 += 4;
                            var_r5_2 += 1;
                            goto loop_130;
                        }
                    }
                }
            }
            fn_11_3499C(M2C_FIELD(lbl_80386450, u8 *, 0xC4), lbl_80386450 + 0xF0, lbl_80386450 + 0x100);
            fn_11_34784(M2C_FIELD(lbl_80386450, u8 *, 0xC4));
            if ((s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF) == 1) {
                fn_11_31B1C();
            }
            if ((void *) lbl_80386450 != NULL) {
                if ((s32) M2C_FIELD(lbl_80386450, s32 *, 0x11C) == 1) {
                    fn_801048D4(1);
                } else {
                    temp_r0_5 = M2C_FIELD(lbl_80386450, s16 *, 0xD0);
                    switch (temp_r0_5) {            /* switch 3; irregular */
                    default:                        /* switch 3 */
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 8) {
                            fn_801048D4(0);
                        } else {
                            fn_801048D4(1);
                        }
                        break;
                    case 6:                         /* switch 3 */
                        fn_801048D4(0);
                        break;
                    case 5:                         /* switch 3 */
                        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x140) == 3) {
                            fn_801048D4(1);
                        } else {
                            fn_801048D4(0);
                        }
                        break;
                    }
                }
            }
            M2C_FIELD(lbl_80386450, s16 *, 0xE4) = 0;
            M2C_FIELD(lbl_80386450, s16 *, 0xE6) = 0;
            M2C_FIELD(arg0, u32 *, 0x34) = 3U;
            if ((void *) lbl_80386450 != NULL) {
                temp_r3_5 = fn_8001DBB8(0U);
                if ((temp_r3_5 != 0) && ((s16) M2C_FIELD(temp_r3_5, s16 *, 0xDE) > 0)) {
                    fn_11_32010(arg0, 0U, 2);
                    if ((u8) M2C_FIELD(lbl_80386450, u8 *, 0xC4) != 0) {
                        fn_11_32010(arg0, 2U);
                    }
                }
            }
        }
        break;
    case 9:                                         /* switch 1 */
        temp_r3_6 = fn_8001DBB8(0U);
        if ((temp_r3_6 != 0) && ((s16) M2C_FIELD(temp_r3_6, s16 *, 0xDE) > 0)) {
            fn_11_31560();
            do {
                var_r28_3 = 0;
                if ((void *) lbl_80386450 != NULL) {
                    temp_r28_3 = fn_11_32010(arg0, 0U, 2);
                    var_r28_3 = temp_r28_3 + fn_11_32010(arg0, M2C_FIELD(lbl_80386450, u8 *, 0xC4), 2);
                }
            } while (var_r28_3 != 0);
            fn_800C2A5C();
            /* add `extern f32 fn_8010C6BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret_2 = fn_8010C6BC((s32) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C));
            fn_8010C3C4(temp_ret_2, (u32) (u64) temp_ret_2, ((s32)0));
            M2C_FIELD(arg0, u32 *, 0x34) = 2U;
        }
        break;
    }
    M2C_FIELD(lbl_80386450, s32 *, 0x494) = -1;
    M2C_FIELD(lbl_80386450, s8 *, 0x710) = 0;
    if ((s8) M2C_FIELD(lbl_80386450, u8 *, 0x711) != 0) {
        fn_80036DC8();
    }
    M2C_FIELD(lbl_80386450, u8 *, 0x711) = 0U;
}
