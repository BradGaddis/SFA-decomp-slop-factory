#include "types.h"

extern f32 fn_8_271E0();                    /* extern */
extern f32 fn_8_4AA88();            /* extern */
extern M2C_UNK fn_8_4B2A8(); /* extern */
extern f32 memcpy();                       /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern s32 lbl_8_bss_1C;
__declspec(section ".data") extern s32 lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ADC;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B04;

void fn_8_43FF8(u8 *arg0, void **arg1) {
    void *sp24;
    void *sp18;
    void *sp14;
    void *sp10;
    void *spC;
    void *sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f1;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_r31;
    s32 var_r6;
    s32 var_r6_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r7;
    u32 temp_r7_2;
    void **temp_r4;
    void **temp_r4_3;
    void **var_r3;
    void **var_r4;
    void *temp_r29;
    void *temp_r29_2;
    void *temp_r4_2;
    void *temp_r4_4;

    if ((u8) M2C_FIELD(arg0, u8 *, 8) == 0) {
        M2C_FIELD(arg0, u8 *, 8) = 1U;
        temp_f1 = fn_8_271E0(&sp24, arg0 + 0xC);
        sp10 = (void *)-1U;
        if (sp24 < 0U) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, temp_f1);
            abort();
        }
        var_r4 = &sp10;
        sp14 = sp24;
        if (sp24 < sp10) {
            var_r4 = &sp14;
        }
        temp_r29 = *var_r4;
        if ((void *) (arg0 + 0x1C) == &sp24) {
            fn_8_4B2A8(0, 0, 0, 0);
            var_f1 = fn_8_4AA88(arg0 + 0x1C, temp_r29, 1);
        } else {
            fn_8_4AA88(temp_r29, NULL);
            var_f1 = memcpy(M2C_FIELD(arg0, s32 *, 0x24), sp2C, temp_r29);
        }
        temp_cr0_eq = sp2C == 0U;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3 = sp2C - 0x10;
            if (temp_r3 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, var_f1);
            } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, var_f1);
            } else if ((sp2C < (u32) lbl_8_bss_10) || (sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, var_f1);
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
                var_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7 >= (u32) lbl_8_bss_34) {
                    var_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3 + var_r6)) {
                    lbl_8_bss_18 = temp_r3;
                    lbl_8_bss_1C += var_r6;
                } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                    if ((void *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3;
                    }
                    M2C_FIELD(temp_r3, void ***, 4) = NULL;
                    M2C_FIELD(temp_r3, void **, 0) = (void *) lbl_8_bss_28;
                    lbl_8_bss_28 = (void *) temp_r3;
                } else {
                    M2C_FIELD(temp_r3, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7 * 4));
                    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
                }
            }
        }
    }
    temp_f1_2 = M2C_FIELD(*arg1, f32 (**)(void **, void **), 0x58)(&sp18, arg1);
    sp8 = (void *)-1U;
    if (sp18 < 0U) {
        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B04, temp_f1_2);
        abort();
    }
    var_r3 = &sp8;
    spC = sp18;
    if (sp18 < sp8) {
        var_r3 = &spC;
    }
    temp_r29_2 = *var_r3;
    if (temp_r29_2 != NULL) {
        temp_r31 = M2C_FIELD(arg0, s32 *, 0x1C);
        fn_8_4AA88(arg0 + 0x1C, temp_r31 + temp_r29_2, 1);
        memcpy(M2C_FIELD(arg0, s32 *, 0x24) + temp_r31, sp20, temp_r29_2);
    }
    temp_cr0_eq_2 = sp20 == 0U;
    if ((temp_cr0_eq_2 == 0) && (temp_cr0_eq_2 == 0)) {
        temp_r3_2 = sp20 - 0x10;
        if (temp_r3_2 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304);
            return;
        }
        if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330);
            return;
        }
        if ((sp20 < (u32) lbl_8_bss_10) || (sp20 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364);
            return;
        }
        temp_r4_3 = M2C_FIELD(temp_r3_2, void ***, 4);
        if (temp_r4_3 != NULL) {
            *temp_r4_3 = M2C_FIELD(temp_r3_2, void **, 0);
        }
        temp_r4_4 = M2C_FIELD(temp_r3_2, void **, 0);
        if (temp_r4_4 != NULL) {
            M2C_FIELD(temp_r4_4, void ***, 4) = (void **) M2C_FIELD(temp_r3_2, void ***, 4);
        }
        if ((void *) lbl_8_bss_2C == temp_r3_2) {
            lbl_8_bss_2C = M2C_FIELD(temp_r3_2, void **, 0);
        }
        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
        var_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            var_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((u32) lbl_8_bss_18 == (u32) (temp_r3_2 + var_r6_2)) {
            lbl_8_bss_18 = temp_r3_2;
            lbl_8_bss_1C += var_r6_2;
            return;
        }
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            if ((void *) lbl_8_bss_28 != NULL) {
                M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
            }
            M2C_FIELD(temp_r3_2, void ***, 4) = NULL;
            M2C_FIELD(temp_r3_2, void **, 0) = (void *) lbl_8_bss_28;
            lbl_8_bss_28 = (void *) temp_r3_2;
            return;
        }
        M2C_FIELD(temp_r3_2, void **, 0) = (void *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
    }
}