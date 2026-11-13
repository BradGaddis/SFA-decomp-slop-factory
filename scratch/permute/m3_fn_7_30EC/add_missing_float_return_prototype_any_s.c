#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_7_83B4();            /* extern */
extern s32 fn_7_849C();                                    /* extern */
extern s32 fn_8009F84C();                               /* extern */
extern s32 fn_8009F928();                               /* extern */
extern M2C_UNK fn_800A7208();                           /* extern */
extern M2C_UNK fn_8_4D24();                  /* extern */
extern M2C_UNK fn_8_4D70();                  /* extern */
extern M2C_UNK fn_8_4E04();                             /* extern */
extern M2C_UNK fn_8_4E54();                        /* extern */
extern s32 fn_8_68C8();                                 /* extern */
extern M2C_UNK fn_8_7CDC();   /* extern */
extern void fn_7_3ACC();
extern void fn_7_3AD0();
extern void *lbl_7_bss_0;

s32 fn_7_30EC(s32 arg0) {
    u16 s0;
    M2C_UNK sp8;
    s32 phi_r27_4;
    s32 temp_r28;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r31_2;
    s32 temp_r3;
    u32 temp_r31;
    void *temp_r26;
    void *temp_r26_3;
    void *temp_r28_2;
    s32 phi_r29;
    u32 phi_r31;
    s32 phi_r27;
    u32 phi_r27_2;
    u32 phi_r31_2;
    u32 phi_r27_3;
    s32 phi_r26;
    s32 temp_r26_2;
    u32 b0;

    if (arg0 != 1) {
        if ((arg0 < 1) != 0) {
            if (arg0 < 0) {

            } else {
                temp_r26 = lbl_7_bss_0;
                temp_r28 = M2C_FIELD(temp_r26, s32 *, 0x48);
                fn_8009F818(temp_r28, 0);
                M2C_FIELD(temp_r26, s32 *, 0xB4) = fn_8009F84C();
                M2C_FIELD(temp_r26, u32 *, 0x38) = fn_8015FFD4(M2C_FIELD(temp_r26, s32 *, 0xB4) * 4);
                phi_r29 = 0;
                phi_r31 = 0x10010000U;
                phi_r27 = 0;
                phi_r31_2 = 0x10010000U;
loop_6:
                if (phi_r29 < (s32) M2C_FIELD(temp_r26, s32 *, 0xB4)) {
                    *(M2C_FIELD(temp_r26, u8 ***, 0x38) + phi_r27) = (unsigned char *) (phi_r31);
                    fn_8009F818(((s32)0), phi_r29);
                    temp_r31 = phi_r31 + 1;
                    fn_8017AF20(((s32)0), phi_r31, 1U, 0xFAU);
                    phi_r29 += 1;
                    *((s32 *) &phi_r31) = temp_r31;
                    phi_r27 += 4;
                    phi_r31_2 = temp_r31;
                    goto loop_6;
                }
                fn_8009F818(temp_r28, 1);
                temp_r30 = fn_8009F84C();
                phi_r27_2 = 0U;
loop_9:
                if (phi_r27_2 < (u32) temp_r30) {
                    fn_8009F818(((s32)0), (s32) phi_r27_2);
                    fn_8017AF20(((s32)0), phi_r31_2, 1U, 0xFAU);
                    phi_r27_2 += 1;
                    phi_r31_2 += 1;
                    goto loop_9;
                }
                if (fn_8009F84C(temp_r28) >= 3) {
                    fn_8009F818(temp_r28, 2);
                    /* add `extern f32 fn_8009F84C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                    temp_r30_2 = fn_8009F84C();
                    phi_r27_3 = 0U;
loop_13:
                    if (phi_r27_3 < (u32) temp_r30_2) {
                        fn_8009F818(((s32)0), (s32) phi_r27_3);
                        fn_8017AF20(((s32)0), 0U, 0U, 0xFAU);
                        phi_r27_3 += 1;
                        goto loop_13;
                    }
                }
            }
        }
    } else {
        temp_r31_2 = fn_8009F928(M2C_FIELD(lbl_7_bss_0, s32 *, 0x48));
        fn_8009F818(M2C_FIELD(lbl_7_bss_0, s32 *, 0x48), 0);
        M2C_FIELD(lbl_7_bss_0, s32 *, 0x44) = (s32) ((s32)0);
        M2C_FIELD(lbl_7_bss_0, u32 *, 0x40) = fn_8015FFD4(0x5000);
        fn_8_7CDC(M2C_FIELD(lbl_7_bss_0, u32 *, 0x40), 0x5000, lbl_7_bss_0, &lbl_7_bss_0);
        temp_r28_2 = lbl_7_bss_0;
        M2C_FIELD(temp_r28_2, s32 *, 0x3C) = fn_8_68C8(M2C_FIELD(temp_r28_2, s32 *, 0x44));
        fn_8_4D70(M2C_FIELD(temp_r28_2, s32 *, 0x3C), &fn_7_3AD0);
        fn_8_4D24(M2C_FIELD(temp_r28_2, s32 *, 0x3C), &fn_7_3ACC);
        fn_8_4E04(M2C_FIELD(temp_r28_2, s32 *, 0x3C));
        M2C_FIELD(lbl_7_bss_0, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r28_2, s32 *, 0x3C);
        fn_8_4E54(M2C_FIELD(lbl_7_bss_0, s32 *, 0x3C), M2C_FIELD(lbl_7_bss_0, s32 *, 0x38));
        fn_8009F818(M2C_FIELD(lbl_7_bss_0, s32 *, 0x48), 2);
        if ((u32) ((s32)0) >= 1U) {
            fn_8009F818(M2C_FIELD(lbl_7_bss_0, s32 *, 0x48), 2);
            fn_8009F818(M2C_FIELD(lbl_7_bss_0, s32 *, 0x48), 1);
            fn_8018CF2C(((s32)0), ((s32)0), (u32) &sp8);
        }
        fn_8009F818(M2C_FIELD(lbl_7_bss_0, s32 *, 0x48), 3);
        M2C_FIELD(lbl_7_bss_0, s32 *, 0x2FC) = (s32) ((s32)0);
        phi_r27_4 = 0;
        phi_r26 = 0;
        do {
            fn_8009F818(M2C_FIELD(lbl_7_bss_0, s32 *, 0x2FC), phi_r27_4);
            temp_r3 = fn_7_849C();
            if (temp_r3 > (s32) M2C_FIELD(lbl_7_bss_0, s32 *, 0xDC)) {
                M2C_FIELD(lbl_7_bss_0, s32 *, 0xDC) = temp_r3;
            }
            temp_r26_2 = phi_r26 + 1;
            phi_r27_4 += 5;
            phi_r26 = temp_r26_2;
        } while (temp_r26_2 < 6);
        temp_r26_3 = lbl_7_bss_0;
        fn_8009F818(M2C_FIELD(temp_r26_3, s32 *, 0x2FC), 0);
        fn_7_83B4(lbl_7_bss_0, ((s32)0), M2C_FIELD(temp_r26_3, s32 *, 0xDC));
        fn_8009F818(M2C_FIELD(lbl_7_bss_0, s32 *, 0x48), 4);
        M2C_FIELD(lbl_7_bss_0, s32 *, 0x210) = (s32) ((s32)0);
        fn_800A7208(temp_r31_2 + fn_80017B64());
        M2C_FIELD(lbl_7_bss_0, s8 *, 0xA9) = 1;
    }
    return 0;
}
