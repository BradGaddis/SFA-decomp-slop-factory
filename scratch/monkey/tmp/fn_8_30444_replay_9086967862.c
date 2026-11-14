#include "types.h"

extern f32 fn_8_3B174();                       /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern u8 lbl_8_bss_24[];
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_65C;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_6C0;

s32 fn_8_30444(u8 *arg0, s32 arg1, s32 arg3) {
    s32 *sp10;
    void **spC;
    void *sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_r0;
    s32 temp_r5;
    s32 temp_r6;
    u32 temp_r7;
    void **temp_r4;
    u8 *temp_r3;
    void *temp_r4_2;
    s32 phi_r6;

    temp_f1 = fn_8_3B174(&sp8, arg0 + 0x18);
    if (((u32) sp8 != (u32) (arg0 + 0x1C)) && ((s32) M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 4) == 1)) {
        M2C_FIELD(arg0, s32 *, 0x2C) = arg1;
        M2C_FIELD(arg0, s32 *, 0x30) = 1;
        M2C_FIELD(arg0, s32 *, 0x34) = arg3;
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x30);
        temp_r5 = M2C_FIELD(M2C_FIELD(sp8, void **, 0x1C), s32 *, 8);
        if (temp_r5 < 0) {
            if (temp_r6 < (s32) -temp_r5) {
                fn_801F75F0((u32) &lbl_8_rodata_65C, temp_f1);
            }
        } else if (temp_r5 != temp_r6) {
            fn_801F75F0((u32) &lbl_8_rodata_6C0, temp_f1);
        }
        temp_f1_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), f32 (**)(void ***, void *, M2C_UNK, void *), 0xB0)(&spC, arg0, 1, M2C_FIELD(sp8, void **, 0x1C));
        if (sp10 != NULL) {
            temp_r0 = *sp10 - 1;
            *sp10 = temp_r0;
            if (temp_r0 == 0) {
                if (sp10 != NULL) {
                    temp_r3 = (unsigned char *) (sp10 - 0x10);
                    if ((s32) temp_r3 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, temp_f1_2);
                    } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, temp_f1_2);
                    } else if (((unsigned int) (u32) sp10 < (u32) (unsigned int) lbl_8_bss_10) || ((u32) sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_364, temp_f1_2);
                    } else {
                        temp_r4 = M2C_FIELD(temp_r3, void ***, 4);
                        if (temp_r4 != NULL) {
                            *temp_r4 = M2C_FIELD(temp_r3, void **, 0);
                        }
                        temp_r4_2 = M2C_FIELD(temp_r3, void **, 0);
                        if (temp_r4_2 != NULL) {
                            M2C_FIELD(temp_r4_2, void ***, 4) = (void **) M2C_FIELD(temp_r3, void ***, 4);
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
                            M2C_FIELD(temp_r3, void **, 0) = (void *) M2C_FIELD(lbl_8_bss_24 + (temp_r7 * 4), M2C_UNK *, 0);
                            *(lbl_8_bss_24 + (M2C_FIELD((u32) temp_r3, u32 *, 8) * 4)) = (unsigned char) (temp_r3);
                        }
                    }
                }
                if (spC != NULL) {
                    M2C_FIELD(*spC, M2C_UNK (**)(M2C_UNK), 8)(1);
                }
            }
            sp10 = NULL;
            spC = NULL;
        }
        return 1;
    }
    return 0;
}
