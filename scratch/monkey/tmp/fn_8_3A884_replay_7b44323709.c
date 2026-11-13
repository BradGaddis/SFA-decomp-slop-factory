#include "types.h"

f32 fn_8_4CFB8(void *, void *, M2C_UNK, M2C_UNK, s32 *); /* extern */
M2C_UNK fn_8_7634(void ***, M2C_UNK);               /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void *fn_8_3A884(u8 *arg0, void *arg1) {
    s32 *sp24;
    void **sp20;
    u32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 *spC;
    void **sp8;
    f32 temp_f1;
    f32 temp_ret;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r6;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r4_2;
    void **temp_r4_4;
    u8 *temp_r3;
    u8 *temp_r3_2;
    void *temp_r4_3;
    void *temp_r4_5;
    void *phi_r7;
    u8 phi_r0;
    u8 *phi_r3;
    u8 phi_r0_2;
    void *phi_r31;
    M2C_UNK phi_r30;
    M2C_UNK phi_r29;
    s32 phi_r6;
    f32 phi_f1;
    s32 phi_r6_2;

    temp_r6 = M2C_FIELD(arg1, s32 *, 4);
    phi_r7 = M2C_FIELD(arg0, void **, 4);
    phi_r3 = NULL;
    phi_r31 = arg0 + 4;
    phi_r30 = 1;
    phi_r29 = 1;
loop_14:
    if (phi_r7 != NULL) {
        phi_r31 = phi_r7;
        if ((temp_r6 != -1) && (temp_r5 = M2C_FIELD(phi_r7, s32 *, 0x10), ((temp_r5 == -1) == 0))) {
            phi_r0 = temp_r6 < temp_r5;
        } else if ((temp_r6 != -1) && ((s32) M2C_FIELD(phi_r7, s32 *, 0x10) == -1)) {
            phi_r0 = 1U;
        } else if ((temp_r6 == -1) && ((s32) M2C_FIELD(phi_r7, s32 *, 0x10) != -1)) {
            phi_r0 = 0U;
        } else {
            phi_r0 = (u32) M2C_FIELD(arg1, u32 *, 0xC) < (u32) M2C_FIELD(phi_r7, u32 *, 0x18);
        }
        if (phi_r0 != 0) {
            phi_r7 = M2C_FIELD(phi_r7, void **, 0);
            phi_r30 = 1;
        } else {
            phi_r7 = M2C_FIELD(phi_r7, void **, 4);
            phi_r3 = phi_r7;
            phi_r30 = 0;
            phi_r29 = 0;
        }
        goto loop_14;
    }
    if (phi_r3 != NULL) {
        temp_r4 = M2C_FIELD(phi_r3, s32 *, 0x10);
        if ((temp_r4 != -1) && (temp_r5_2 = M2C_FIELD(arg1, s32 *, 4), ((temp_r5_2 == -1) == 0))) {
            phi_r0_2 = temp_r4 < temp_r5_2;
        } else if ((temp_r4 != -1) && ((s32) M2C_FIELD(arg1, s32 *, 4) == -1)) {
            phi_r0_2 = 1U;
        } else if ((temp_r4 == -1) && ((s32) M2C_FIELD(arg1, s32 *, 4) != -1)) {
            phi_r0_2 = 0U;
        } else {
            phi_r0_2 = (u32) M2C_FIELD(phi_r3, u32 *, 0x18) < (u32) M2C_FIELD(arg1, u32 *, 0xC);
        }
        if (phi_r0_2 != 0) {
            goto block_27;
        }
        return phi_r3 + 0xC;
    }
block_27:
    fn_8_7634(&sp8, 0);
    sp10 = M2C_FIELD(arg1, s32 *, 0);
    sp14 = M2C_FIELD(arg1, s32 *, 4);
    sp18 = M2C_FIELD(arg1, s32 *, 8);
    sp1C = M2C_FIELD(arg1, u32 *, 0xC);
    sp20 = sp8;
    sp24 = spC;
    if (spC != NULL) {
        *spC += 1;
    }
    temp_ret = fn_8_4CFB8(arg0, phi_r31, phi_r30, phi_r29, &sp10);
    temp_f1 = temp_ret;
    phi_f1 = temp_f1;
    if ((&sp20 != NULL) && (sp24 != NULL)) {
        temp_r0 = *sp24 - 1;
        *sp24 = temp_r0;
        if (temp_r0 == 0) {
            if (sp24 != NULL) {
                temp_r3 = sp24 - 0x10;
                if ((s32) temp_r3 & 0xF) {
                    __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw1);
                } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                    __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else if ((sp24 < (u32) lbl_8_bss_10) || (sp24 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                } else {
                    temp_r4_2 = M2C_FIELD(temp_r3, void ***, 4);
                    if (temp_r4_2 != NULL) {
                        *temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                    }
                    temp_r4_3 = M2C_FIELD(temp_r3, void **, 0);
                    if (temp_r4_3 != NULL) {
                        M2C_FIELD(temp_r4_3, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3, void **, 0);
                    }
                    temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                    phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7 >= (u32) lbl_8_bss_34) {
                        phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3 + phi_r6)) {
                        lbl_8_bss_18 = temp_r3;
                        lbl_8_bss_1C += phi_r6;
                    } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3;
                        }
                        M2C_FIELD(temp_r3, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3;
                    } else {
                        M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
                    }
                }
            }
            if (sp20 != NULL) {
                phi_f1 = M2C_FIELD(*sp20, f32 (**)(M2C_UNK), 8)(1);
            }
        }
        sp24 = NULL;
        sp20 = NULL;
    }
    if (spC != NULL) {
        temp_r0_2 = *spC - 1;
        *spC = temp_r0_2;
        if (temp_r0_2 == 0) {
            if (spC != NULL) {
                temp_r3_2 = spC - 0x10;
                if ((s32) temp_r3_2 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else if ((spC < (u32) lbl_8_bss_10) || (spC >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                } else {
                    temp_r4_4 = M2C_FIELD(temp_r3_2, void ***, 4);
                    if (temp_r4_4 != NULL) {
                        *temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
                    }
                    temp_r4_5 = M2C_FIELD(temp_r3_2, void **, 0);
                    if (temp_r4_5 != NULL) {
                        M2C_FIELD(temp_r4_5, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
                    }
                    if ((void *) lbl_8_bss_2C == temp_r3_2) {
                        lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
                    }
                    temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
                    phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                    if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if ((void *) lbl_8_bss_18 == (void *) (temp_r3_2 + phi_r6_2)) {
                        lbl_8_bss_18 = temp_r3_2;
                        lbl_8_bss_1C += phi_r6_2;
                    } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                        if ((void *) lbl_8_bss_28 != NULL) {
                            M2C_FIELD(lbl_8_bss_28, void **, 4) = temp_r3_2;
                        }
                        M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
                        M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
                        lbl_8_bss_28 = temp_r3_2;
                    } else {
                        M2C_FIELD(temp_r3_2, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
                    }
                }
            }
            if (sp8 != NULL) {
                M2C_FIELD(*sp8, M2C_UNK (**)(M2C_UNK), 8)(1);
            }
        }
        spC = NULL;
        sp8 = NULL;
    }
    return (*( s32 *)(void *)&(temp_ret)) + 0xC;
}