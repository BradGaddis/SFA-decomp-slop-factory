#include "types.h"

extern M2C_UNK fn_11_391B4();
M2C_UNK fn_11_3E944(s32, void *, M2C_UNK, s32, void *, void *, M2C_UNK); /* extern */
s32 fn_11_3F3F4(void *);                            /* extern */
__declspec(section ".data") extern const f32 lbl_11_rodata_164C;
__declspec(section ".data") extern f32 lbl_11_rodata_1650;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802A2D20;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;
extern u8 *lbl_80386450;

void fn_11_3EDB4(u8 *arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r5;
    s32 var_r0;
    u32 temp_r3_2;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u8 temp_r4_2;
    void *temp_r30;
    void *temp_r31;
    void *temp_r31_2;
    void *temp_r3;
    void *temp_r3_4;
    void *temp_r3_3;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x44);
    temp_r31 = M2C_FIELD(arg0, void **, 0x3C);
    temp_r30 = M2C_FIELD(arg0, void **, 0x50);
    if (temp_r0 != 4) {
        if (temp_r0 < 4) {
            if (temp_r0 != 2) {
                if (!(temp_r0 >= 2)) {
                    return;
                }
                if ((s32) M2C_FIELD(arg0, s32 *, 0x7C) == 1) {
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 4U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 6U) && ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB8) == 0)) {
                        temp_r3 = (void *) (fn_80022DC4((s32) (arg0 + 0x60), (s32) (u8) M2C_FIELD(arg0, s32 *, 0x40)));
                        if (temp_r3 != NULL) {
                            M2C_FIELD(arg0, s32 *, 0x48) = (s32) M2C_FIELD(temp_r3, u8 *, 4);
                            M2C_FIELD(arg0, void **, 0x50) = temp_r3;
                            M2C_FIELD(arg0, s32 *, 0x7C) = 0;
                            return;
                        }
                        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                    }
                } else {
                    if (((s32) M2C_FIELD(temp_r30, u8 *, 4) != (s32) M2C_FIELD(arg0, s32 *, 0x48)) || (temp_r3_2 = M2C_FIELD(temp_r30, u32 *, 0), (((u32) (temp_r3_2 + 0x10000) == -1U) != 0)) || (temp_r3_2 != (u32) M2C_FIELD(arg0, u32 *, 0x4C))) {
                        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x40);
                        if ((temp_r0_2 == 0x17) || (temp_r0_2 == 0x18)) {
                            if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 3U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 1U)) {
                                M2C_FIELD(arg0, s32 *, 0x48) = 0;
                                M2C_FIELD(arg0, void **, 0x50) = NULL;
                                M2C_FIELD(arg0, s32 *, 0x7C) = 1;
                                return;
                            }
                            if (temp_r31 != NULL) {
                                if (M2C_FIELD(temp_r31, u8 *, 1) & 2) {
                                    fn_11_391B4(M2C_FIELD(arg0, s32 *, 0x10), temp_r31, M2C_FIELD(temp_r31, s16 *, 0xC));
                                }
                                temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x40);
                                if ((temp_r0_3 == 0x19) || (temp_r0_3 == 0x1A)) {
                                    temp_r3_3 = lbl_80386450 + ((M2C_FIELD(lbl_80386450, s32 *, 0x814) * 8) + 0x714);
                                    if (temp_r31 != NULL) {
                                        M2C_FIELD(temp_r3_3, void **, 0) = temp_r31;
                                        M2C_FIELD(temp_r3_3, s32 *, 4) = -1;
                                    }
                                    M2C_FIELD(lbl_80386450, s32 *, 0x814) = (s32) (M2C_FIELD(lbl_80386450, s32 *, 0x814) + 1);
                                }
                            }
                            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                            return;
                        }
                        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) <= 3U) && ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) >= 2U)) {
                            M2C_FIELD(arg0, s32 *, 0x48) = 0;
                            M2C_FIELD(arg0, void **, 0x50) = NULL;
                            M2C_FIELD(arg0, s32 *, 0x7C) = 1;
                            return;
                        }
                        if (temp_r31 != NULL) {
                            if (M2C_FIELD(temp_r31, u8 *, 1) & 2) {
                                fn_11_391B4(M2C_FIELD(arg0, s32 *, 0x10), temp_r31, M2C_FIELD(temp_r31, s16 *, 0xC));
                            }
                            temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x40);
                            if ((temp_r0_4 == 0x19) || (temp_r0_4 == 0x1A)) {
                                temp_r3_4 = lbl_80386450 + ((M2C_FIELD(lbl_80386450, s32 *, 0x814) * 8) + 0x714);
                                if (temp_r31 != NULL) {
                                    M2C_FIELD(temp_r3_4, void **, 0) = temp_r31;
                                    M2C_FIELD(temp_r3_4, s32 *, 4) = -1;
                                }
                                M2C_FIELD(lbl_80386450, s32 *, 0x814) = (s32) (M2C_FIELD(lbl_80386450, s32 *, 0x814) + 1);
                            }
                        }
                        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                        return;
                    }
                    if (temp_r31 != NULL) {
                        temp_r0_5 = M2C_FIELD(arg0, s32 *, 0x40);
                        if (temp_r0_5 != 0x1B) {
                            if (temp_r0_5 < 0x1B) {
                                if (temp_r0_5 < 0x11) {
                                    if (temp_r0_5 < 0xE) {
                                        goto block_74;
                                    }
                                } else if (temp_r0_5 < 0x14) {
                                    goto block_74;
                                }
                            } else {
                                if (temp_r0_5 < 0x1D) {
                                    return;
                                }
                                goto block_74;
                            }
                        } else {
block_74:
                            temp_r4 = M2C_FIELD(temp_r31, u8 *, 0xE) & 0xF0;
                            if (temp_r4 != 0) {
                                if (temp_r4 != (s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0)) {
                                    fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r30);
                                    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                                }
                            } else {
                                temp_r4_2 = M2C_FIELD(temp_r31, u8 *, 0xF);
                                if (((s8) temp_r4_2 != 0) && ((s32) M2C_FIELD(lbl_80386450, u8 *, 0xC4) >= (s32) ((s8) temp_r4_2 * 0x10))) {
                                    fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r30);
                                    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                                }
                            }
                        }
                    }
                }
            } else {
                if (((s32) M2C_FIELD(temp_r30, u8 *, 4) != (s32) M2C_FIELD(arg0, s32 *, 0x48)) || (temp_r3_5 = M2C_FIELD(temp_r30, u32 *, 0), (((u32) (temp_r3_5 + 0x10000) == -1U) != 0)) || (temp_r3_5 != (u32) M2C_FIELD(arg0, u32 *, 0x4C))) {
                    fn_11_391B4(M2C_FIELD(arg0, s32 *, 0x10), temp_r31, M2C_FIELD(temp_r31, s16 *, 0xC));
                    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                    return;
                }
                /* add `extern f32 fn_8001DBB8(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3_6 = fn_8001DBB8(0U);
                if (temp_r3_6 == 0) {
                    var_r0 = -1;
                } else {
                    temp_r31_2 = M2C_FIELD(arg0, void **, 0x50);
                    if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13C) == 8) {
                        if ((u32) M2C_FIELD(temp_r3_6, u32 *, 0x100) == 0U) {
                            M2C_FIELD(arg0, f32 *, 0x38) = (f32) (M2C_FIELD(arg0, f32 *, 0x38) + lbl_80385B08);
                            if (M2C_FIELD(arg0, f32 *, 0x38) > lbl_11_rodata_164C) {
                                fn_11_391B4(M2C_FIELD(arg0, s32 *, 0x10), (void *)3U);
                                if ((u8) M2C_FIELD(temp_r31_2, u8 *, 4) == 7) {
                                    M2C_FIELD(temp_r31_2, s8 *, 0xF9) = 1;
                                }
                                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                                var_r0 = -1;
                            } else {
                                goto block_21;
                            }
                        } else {
                            M2C_FIELD(arg0, f32 *, 0x38) = (f32) lbl_11_rodata_1650;
                            goto block_21;
                        }
                    } else {
block_21:
                        var_r0 = 0;
                    }
                }
                if (var_r0 >= 0) {
                    temp_r0_6 = M2C_FIELD(arg0, s32 *, 0x54);
                    if ((temp_r0_6 != 0) && ((s32) M2C_FIELD(lbl_80386450, u8 *, 0xC4) > (s32) (temp_r0_6 * 0x10))) {
                        if (temp_r30 != NULL) {
                            M2C_FIELD(temp_r30, s8 *, 0xF9) = 1;
                        }
                        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                    }
                }
            }
        } else if (temp_r0 < 8) {
            if (temp_r0 < 6) {
                return;
            }
            temp_r0_7 = M2C_FIELD(arg0, s32 *, 0x54);
            if ((temp_r0_7 != 0) && ((s32) M2C_FIELD(lbl_80386450, u8 *, 0xC4) > (s32) (temp_r0_7 * 0x10))) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r30);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r30);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            temp_r4_3 = M2C_FIELD(temp_r31, u8 *, 0xE) & 0xF0;
            if ((temp_r4_3 != 0) && (temp_r4_3 != (s32) (M2C_FIELD(lbl_80386450, u8 *, 0xC4) & 0xF0))) {
                fn_8003CE84((u32) &lbl_802B2900, (u32) temp_r30);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) temp_r30);
                fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
                return;
            }
            if (fn_11_3F3F4(arg0) < 0) {

            }
        }
    } else {
        temp_r5 = M2C_FIELD(arg0, s32 *, 0x40);
        if (((temp_r5 == 0x11) || (temp_r5 == 0x12)) && (((s32) M2C_FIELD(temp_r30, u8 *, 4) != (s32) M2C_FIELD(arg0, s32 *, 0x48)) || (temp_r3_7 = M2C_FIELD(temp_r30, u32 *, 0), (((u32) (temp_r3_7 + 0x10000) == -1U) != 0)) || (temp_r3_7 != (u32) M2C_FIELD(arg0, u32 *, 0x4C)))) {
            M2C_FIELD(temp_r31, u8 *, 1) = (u8) (M2C_FIELD(temp_r31, u8 *, 1) | 2);
            fn_11_3E944(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, void **, 0x3C), 3, ((s32) ~((0x11 - temp_r5) | (temp_r5 - 0x11)) >> 0x1F) + 0x18, arg0 + 0x60, arg0 + 0x70, 0);
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}
