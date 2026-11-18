#include "types.h"

extern f32 fn_8_271E0();                    /* extern */
extern f32 fn_8_4AA88();            /* extern */
extern M2C_UNK fn_8_4B2A8(); /* extern */
extern f32 memcpy();                       /* extern */
extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_ADC;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B04;

void fn_8_43FF8(u8 *arg0, u8 **arg1) {
    u32 sp20;
    u32 sp2C;
    u8 *sp24;
    u8 *sp18;
    u8 *sp14;
    u8 *sp10;
    u8 *spC;
    u8 *sp8;
    f32 temp_f1;
    f32 __attribute__((aligned(16))) temp_f1_2;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_r31;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u8 **temp_r4;
    u8 **temp_r4_3;
    u8 *temp_r29;
    u8 *temp_r29_2;
    u8 *temp_r4_2;
    u8 *temp_r4_4;
    u8 **phi_r4;
    f32 phi_f1;
    s32 phi_r6;
    u8 **phi_r3;
    s32 phi_r6_2;

    if ((u8) M2C_FIELD(arg0, u8 *, 8) == 0) {
        M2C_FIELD(arg0, u8 *, 8) = 1U;
        temp_f1 = fn_8_271E0(&sp24, arg0 + 0xC);
        sp10 = (u8 *)-1U;
        if ((u32)(sp24) < (u32)(0U)) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_ADC, temp_f1);
            abort();
        }
        sp14 = sp24;
        phi_r4 = &sp10;
        if (sp24 < sp10) {
            phi_r4 = &sp14;
        }
        temp_r29 = *phi_r4;
        if ((u8 *) (arg0 + 0x1C) == (u8 *)(&sp24)) {
            fn_8_4B2A8(0, 0, 0, 0);
            /* add `extern f32 fn_8_4AA88(s32);` at file scope if retail shows a bare `bl` with no conversion */
            phi_f1 = fn_8_4AA88(arg0 + 0x1C, temp_r29, 1);
        } else {
            fn_8_4AA88(temp_r29, 0);
            phi_f1 = memcpy(M2C_FIELD(arg0, s32 *, 0x24), sp2C, temp_r29);
        }
        temp_cr0_eq = sp2C == 0U;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3 = sp2C - 0x10;
            if (temp_r3 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1);
            } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1);
            } else if ((sp2C < (u32) lbl_8_bss_10) || (sp2C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1);
            } else {
                temp_r4 = M2C_FIELD(temp_r3, u8 ***, 4);
                if (temp_r4 != 0) {
                    *temp_r4 = M2C_FIELD(temp_r3, u8 **, 0);
                }
                temp_r4_2 = M2C_FIELD(temp_r3, u8 **, 0);
                if (temp_r4_2 != 0) {
                    M2C_FIELD(temp_r4_2, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3, u8 ***, 4);
                }
                if ((u32)((u8 *) lbl_8_bss_2C) == (u32)(temp_r3)) {
                    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3, u8 **, 0));
                }
                temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7 >= (u32) lbl_8_bss_34) {
                    phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3 + phi_r6)) {
                    lbl_8_bss_18 = temp_r3;
                    lbl_8_bss_1C += phi_r6;
                } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                    if ((u8 *) lbl_8_bss_28 != 0) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3;
                    }
                    M2C_FIELD(temp_r3, u8 ***, 4) = 0;
                    M2C_FIELD(temp_r3, u8 **, 0) = (u8 *) lbl_8_bss_28;
                    lbl_8_bss_28 = (u8 *) temp_r3;
                } else {
                    M2C_FIELD(temp_r3, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7 * 4));
                    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
                }
            }
        }
    }
    temp_f1_2 = M2C_FIELD(*arg1, f32 (*)(u8 **, u8 **), 0x58)(&sp18, arg1);
    sp8 = (u8 *)-1U;
    if ((u32)(sp18) < (u32)(0U)) {
        fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B04, temp_f1_2);
        abort();
    }
    spC = sp18;
    phi_r3 = &sp8;
    if (sp18 < sp8) {
        phi_r3 = &spC;
    }
    temp_r29_2 = *phi_r3;
    if (temp_r29_2 != 0) {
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
        temp_r4_3 = M2C_FIELD(temp_r3_2, u8 ***, 4);
        if (temp_r4_3 != 0) {
            *temp_r4_3 = M2C_FIELD(temp_r3_2, u8 **, 0);
        }
        temp_r4_4 = M2C_FIELD(temp_r3_2, u8 **, 0);
        if (temp_r4_4 != 0) {
            M2C_FIELD(temp_r4_4, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_2, u8 ***, 4);
        }
        if ((u32)((u8 *) lbl_8_bss_2C) == (u32)((unsigned int)(temp_r3_2))) {
            lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_2, u8 **, 0));
        }
        temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
        phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
        }
        if ((u32) lbl_8_bss_18 == (u32) (temp_r3_2 + phi_r6_2)) {
            lbl_8_bss_18 = temp_r3_2;
            lbl_8_bss_1C += phi_r6_2;
            return;
        }
        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
            if ((u8 *) lbl_8_bss_28 != 0) {
                M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
            }
            M2C_FIELD(temp_r3_2, u8 ***, 4) = 0;
            M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) lbl_8_bss_28;
            lbl_8_bss_28 = (u8 *) temp_r3_2;
            return;
        }
        M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
        *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
    }
}
