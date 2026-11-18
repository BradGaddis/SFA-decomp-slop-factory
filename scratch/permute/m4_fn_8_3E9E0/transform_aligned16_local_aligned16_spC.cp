#include "types.h"





#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" M2C_UNK abort();

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801F7510(M2C_UNK, M2C_UNK, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" M2C_UNK fn_801F75F0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

extern "C" M2C_UNK fn_8_87C0(void *, M2C_UNK);                  /* extern */
extern "C" M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern "C" s32 *lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern "C" M2C_UNK **lbl_8_bss_24;
extern "C" s32 *lbl_8_bss_28;
extern "C" s32 *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B70;

extern "C" void fn_8_3E9E0(void *arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    void *sp10;
    s32 __attribute__((aligned(16))) spC;
    u32 sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK *temp_r4;
    M2C_UNK *temp_r4_3;
    s32 temp_r3;
    s32 temp_r3_4;
    s32 temp_r6;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_ctr;
    u32 temp_ctr_2;
    u32 temp_r0;
    u32 temp_r11;
    u32 temp_r3_2;
    u32 temp_r4_4;
    u32 temp_r5;
    u32 temp_r6_2;
    u32 temp_r7_3;
    void *temp_r3_3;
    u8 *temp_r5_2;
    void *temp_r6_3;
    M2C_UNK *phi_r3;
    u32 phi_ctr;
    s32 phi_r6;
    s32 phi_r3_2;
    s32 phi_r7;
    M2C_UNK *phi_r8;
    M2C_UNK *phi_r4;
    void *phi_r6_2;
    u8 *phi_r6_3;
    u8 *phi_r5;
    u32 phi_ctr_2;
    s32 phi_r5_2;
    M2C_UNK **phi_r7_2;
    s32 phi_r8_2;
    s32 phi_r6_4;

    if (arg1 > (u32) M2C_FIELD(arg0, u32 *, 0)) {
        phi_ctr = lbl_8_bss_34;
        phi_r6 = 0;
        phi_r7_2 = lbl_8_bss_24;
        phi_r6_4 = 0;
        phi_r8_2 = lbl_8_bss_30;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                phi_r3 = *phi_r7_2;
                phi_r5_2 = 0;
loop_4:
                if (phi_r3 != NULL) {
                    phi_r3 = (int *) (*phi_r3);
                    phi_r5_2 += 1;
                    goto loop_4;
                }
                temp_r6 = phi_r6_4 + (((1 << (phi_r8_2 + 1)) + 0x10) * phi_r5_2);
                temp_ctr = phi_ctr - 1;
                phi_ctr = temp_ctr;
                phi_r6 = temp_r6;
                phi_r7_2 += 4;
                phi_r6_4 = temp_r6;
                phi_r8_2 += 1;
            } while (temp_ctr != 0U);
        }
        if (arg1 > (u32) (phi_r6 + lbl_8_bss_1C)) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B70, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r5 = arg1 * 0x38;
        sp8 = 0;
        spC = 0;
        sp10 = (void *) 0;
        phi_r3_2 = 0;
        if (temp_r5 == 0) {
            fn_801F75F0((u32) &lbl_8_rodata_284, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            phi_r6_2 = (void *) 0;
            phi_r6_3 = (u8 *) 0;
        } else {
            temp_r0 = (u32) (temp_r5 - 1) >> lbl_8_bss_30;
            if (temp_r0 == 0) {

            } else {
                temp_r3 = 0x1F - CLZ(temp_r0);
                phi_r3_2 = temp_r3;
                if (temp_r3 >= (s32) lbl_8_bss_34) {
                    phi_r3_2 = -1;
                }
            }
            if ((phi_r3_2 != -1) && (temp_r7 = phi_r3_2 * 4, temp_r4 = *(lbl_8_bss_24 + temp_r7), phi_r4 = temp_r4, ((temp_r4 == NULL) == 0))) {
                if (((unsigned int) (u32) temp_r4 < (u32) lbl_8_bss_10) || ((unsigned int) (u32) temp_r4 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_2A0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    phi_r6_2 = (void *) 0;
                    phi_r6_3 = (u8 *) 0;
                } else {
                    *(lbl_8_bss_24 + temp_r7) = (int *) (*temp_r4);
                    goto block_40;
                }
            } else {
                phi_r7 = 1 << (lbl_8_bss_30 + (phi_r3_2 + 1));
                phi_r4 = lbl_8_bss_18;
                if (phi_r3_2 == -1) {
                    phi_r7 = (temp_r5 + 0xF) & 0xFFFFFFF0;
                }
                temp_r11 = phi_r7 + 0x10;
                if (temp_r11 > (u32) lbl_8_bss_1C) {
                    phi_r8 = lbl_8_bss_28;
loop_35:
                    if (phi_r8 != NULL) {
                        temp_r7_2 = M2C_FIELD(phi_r8, s32 *, 8);
                        temp_r6_2 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r11;
                        if (temp_r6_2 == 0U) {
                            temp_r4_2 = M2C_FIELD(phi_r8, s32 ***, 4);
                            if (temp_r4_2 != NULL) {
                                *temp_r4_2 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            if (temp_r4_3 != NULL) {
                                M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(phi_r8, M2C_UNK ***, 4);
                            }
                            if ((M2C_UNK *) lbl_8_bss_28 == phi_r8) {
                                lbl_8_bss_28 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            }
                            phi_r4 = phi_r8;
                        } else if (temp_r6_2 > 0x10U) {
                            M2C_FIELD(phi_r8, s32 *, 8) = (s32) (temp_r7_2 - temp_r11);
                            phi_r4 = phi_r8 + temp_r6_2;
                        } else {
                            phi_r8 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                            goto loop_35;
                        }
                    }
                    if (phi_r8 == NULL) {
                        fn_801F75F0((u32) &lbl_8_rodata_2D0, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        phi_r6_2 = (void *) 0;
                        phi_r6_3 = (u8 *) 0;
                    } else {
                        goto block_40;
                    }
                } else {
                    temp_r7_3 = lbl_8_bss_1C - temp_r11;
                    lbl_8_bss_1C = temp_r7_3;
                    lbl_8_bss_18 += temp_r11;
                    if (temp_r7_3 < (u32) lbl_8_bss_20) {
                        lbl_8_bss_20 = temp_r7_3;
                    }
block_40:
                    if (phi_r3_2 == -1) {
                        M2C_FIELD(phi_r4, u32 *, 8) = temp_r5;
                    } else {
                        M2C_FIELD(phi_r4, u32 *, 8) = (u32) phi_r3_2;
                    }
                    M2C_FIELD(phi_r4, s32 *, 4) = 0;
                    if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                        M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = phi_r4;
                    }
                    temp_r6_3 = phi_r4 + 0x10;
                    M2C_FIELD(phi_r4, M2C_UNK **, 0) = lbl_8_bss_2C;
                    lbl_8_bss_2C = phi_r4;
                    M2C_FIELD(phi_r4, s32 *, 0xC) = 0;
                    phi_r6_2 = temp_r6_3;
                    phi_r6_3 = (unsigned char *) (temp_r6_3);
                }
            }
        }
        sp10 = phi_r6_2;
        sp8 = arg1;
        temp_r5_2 = (unsigned char *) (M2C_FIELD(arg0, void **, 8));
        temp_r4_4 = (unsigned int) (temp_r5_2 + (M2C_FIELD(arg0, s32 *, 4) * 0x38));
        phi_r5 = temp_r5_2;
        phi_ctr_2 = (u32) ((temp_r4_4 + 0x37) - (u32) temp_r5_2) / 56U;
        if ((u32) temp_r5_2 < (unsigned int) temp_r4_4) {
            do {
                if (phi_r6_3 != NULL) {
                    M2C_FIELD(phi_r6_3, s32 *, 0) = (s32) M2C_FIELD(phi_r5, s32 *, 0);
                    M2C_FIELD(phi_r6_3, s32 *, 4) = (s32) M2C_FIELD(phi_r5, s32 *, 4);
                    M2C_FIELD(phi_r6_3, s32 *, 8) = (s32) M2C_FIELD(phi_r5, s32 *, 8);
                    M2C_FIELD(phi_r6_3, s32 *, 0xC) = (s32) M2C_FIELD(phi_r5, s32 *, 0xC);
                    M2C_FIELD(phi_r6_3, s32 *, 0x10) = (s32) M2C_FIELD(phi_r5, s32 *, 0x10);
                    M2C_FIELD(phi_r6_3, s32 *, 0x14) = (s32) M2C_FIELD(phi_r5, s32 *, 0x14);
                    M2C_FIELD(phi_r6_3, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5, s32 *, 0x18);
                    M2C_FIELD(phi_r6_3, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r5, s32 *, 0x1C);
                    M2C_FIELD(phi_r6_3, s32 *, 0x20) = (s32) M2C_FIELD(phi_r5, s32 *, 0x20);
                    M2C_FIELD(phi_r6_3, s32 *, 0x24) = (s32) M2C_FIELD(phi_r5, s32 *, 0x24);
                    M2C_FIELD(phi_r6_3, s32 *, 0x28) = (s32) M2C_FIELD(phi_r5, s32 *, 0x28);
                    M2C_FIELD(phi_r6_3, s32 *, 0x2C) = (s32) M2C_FIELD(phi_r5, s32 *, 0x2C);
                    M2C_FIELD(phi_r6_3, s32 *, 0x30) = (s32) M2C_FIELD(phi_r5, s32 *, 0x30);
                    M2C_FIELD(phi_r6_3, s32 *, 0x34) = (s32) M2C_FIELD(phi_r5, s32 *, 0x34);
                }
                spC += 1;
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r6_3 += 0x38;
                phi_r5 += 0x38;
                phi_ctr_2 = temp_ctr_2;
            } while (temp_ctr_2 != 0);
        }
        if (&sp8 != arg0) {
            temp_r3_2 = sp8;
            sp8 = M2C_FIELD(arg0, u32 *, 0);
            M2C_FIELD(arg0, u32 *, 0) = temp_r3_2;
            temp_r3_3 = sp10;
            sp10 = M2C_FIELD(arg0, void **, 8);
            M2C_FIELD(arg0, void **, 8) = temp_r3_3;
  temp_r3_4 = spC;
   spC = M2C_FIELD(arg0, s32 *, 4);
            M2C_FIELD(arg0, s32 *, 4) = temp_r3_4;
        }
        fn_8_87C0((void *)((void *)(&sp8)),-1);
    }
}
