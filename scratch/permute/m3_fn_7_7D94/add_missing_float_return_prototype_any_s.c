#include "types.h"

extern u32 fn_8009F84C();                                  /* extern */
extern s32 fn_8009F928();                               /* extern */
extern M2C_UNK fn_800A7208();                           /* extern */
extern M2C_UNK fn_8_4D70();                       /* extern */
extern M2C_UNK fn_8_4E04();                             /* extern */
extern M2C_UNK fn_8_4E54();                        /* extern */
extern s32 fn_8_68C8();                         /* extern */
extern M2C_UNK fn_8_7CDC();   /* extern */
extern void fn_7_84D0();
extern void *lbl_7_bss_10;
__declspec(section ".data") extern M2C_UNK lbl_7_data_71C;
__declspec(section ".data") extern M2C_UNK lbl_7_data_73C;

s32 fn_7_7D94(s32 arg0) {
    void *spC;
    M2C_UNK sp8;
    s32 temp_r26_2;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r31;
    s32 temp_r31_2;
    u32 temp_r26;
    u32 temp_r29;
    u32 temp_r29_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u8 temp_r0;
    void *temp_r28;
    void *temp_r30;
    u32 phi_r27;
    u32 phi_r26;
    u32 phi_r27_3;
    u32 phi_r27_2;

    if (arg0 != 1) {
        if (arg0 < 1) {
            if (arg0 < 0) {

            } else {
                temp_r30 = lbl_7_bss_10;
                temp_r31 = M2C_FIELD(temp_r30, s32 *, 0x48);
                fn_8009F818(temp_r31, 0);
                temp_r3 = fn_8009F84C();
                M2C_FIELD(temp_r30, u32 *, 0x2D8) = fn_8015FFD4(temp_r3 * 4);
                phi_r27 = 0U;
                phi_r26 = 0U;
loop_6:
                if (phi_r27 < temp_r3) {
                    *(M2C_FIELD(temp_r30, u8 ***, 0x2D8) + phi_r26) = (unsigned char *) ((s8) M2C_FIELD(temp_r30, u8 *, 0x22E) + 0x10010000);
                    fn_8009F818(((s32)0), (s32) phi_r27);
                    fn_8017AF20(((s32)0), (s8) M2C_FIELD(temp_r30, u8 *, 0x22E) + 0x10010000, 1U, 0xFAU);
                    M2C_FIELD(temp_r30, u8 *, 0x22E) = (u8) (M2C_FIELD(temp_r30, u8 *, 0x22E) + 1);
                    phi_r27 += 1;
                    phi_r26 += 4;
                    goto loop_6;
                }
                fn_8009F818(temp_r31, 1);
                /* add `extern f32 fn_8009F84C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r29 = fn_8009F84C();
                phi_r27_2 = 0U;
loop_9:
                if ((phi_r27_2 < temp_r29) != 0) {
                    fn_8009F818(((s32)0), (s32) phi_r27_2);
                    fn_8017AF20(((s32)0), (s8) M2C_FIELD(temp_r30, u8 *, 0x22F) + 0x10020000, 1U, 0xFAU);
                    M2C_FIELD(temp_r30, u8 *, 0x22F) = (u8) (M2C_FIELD(temp_r30, u8 *, 0x22F) + 1);
                    phi_r27_2 += 1;
                    goto loop_9;
                }
                fn_8009F818(temp_r31, 2);
                temp_r26 = ((s32)0);
                if ((temp_r26 > 1U) != 0) {
                    temp_r29_2 = fn_8009F84C();
                    phi_r27_3 = 0U;
loop_13:
                    if (phi_r27_3 < temp_r29_2) {
                        fn_8009F818((s32) temp_r26, (s32) phi_r27_3);
                        fn_8017AF20(((s32)0), 0U, 0U, 0xFAU);
                        phi_r27_3 += 1;
                        goto loop_13;
                    }
                }
            }
        }
    } else {
        temp_r31_2 = fn_8009F928(M2C_FIELD(lbl_7_bss_10, s32 *, 0x48));
        fn_8009F818(M2C_FIELD(lbl_7_bss_10, s32 *, 0x48), 1);
        fn_8009F818(M2C_FIELD(lbl_7_bss_10, s32 *, 0x48), 0);
        fn_8018CF2C(((s32)0), ((s32)0), (u32) &sp8);
        M2C_FIELD(lbl_7_bss_10, u32 *, 0x40) = fn_8015FFD4(0x5000);
        fn_8_7CDC(M2C_FIELD(lbl_7_bss_10, u32 *, 0x40), 0x5000, lbl_7_bss_10, &lbl_7_bss_10);
        fn_8009F818(M2C_FIELD(lbl_7_bss_10, s32 *, 0x48), 2);
        M2C_FIELD(lbl_7_bss_10, s32 *, 0x2D4) = (s32) ((s32)0);
        temp_r27 = fn_8_68C8(M2C_FIELD(lbl_7_bss_10, s32 *, 0x2D4), lbl_7_bss_10);
        fn_8_4D70(&fn_7_84D0);
        fn_8_4E04(temp_r27);
        M2C_FIELD(lbl_7_bss_10, s32 *, 0x2D0) = temp_r27;
        fn_8_4E54(M2C_FIELD(lbl_7_bss_10, s32 *, 0x2D0), M2C_FIELD(lbl_7_bss_10, s32 *, 0x2D8));
        temp_r0 = M2C_FIELD(lbl_7_bss_10, u8 *, 0xAA);
        if ((s8) temp_r0 != 2) {
            if ((s8) temp_r0 < 2) {
                if ((s8) temp_r0 < 1) {

                } else {
                    M2C_FIELD(lbl_7_bss_10, M2C_UNK **, 0x2E0) = &lbl_7_data_71C;
                }
            }
        } else {
            M2C_FIELD(lbl_7_bss_10, M2C_UNK **, 0x2E0) = &lbl_7_data_73C;
        }
        fn_8009F818(M2C_FIELD(lbl_7_bss_10, s32 *, 0x48), 3);
        M2C_FIELD(lbl_7_bss_10, s32 *, 0x210) = (s32) ((s32)0);
        if ((s32) M2C_FIELD(lbl_7_bss_10, u8 *, 0xAA) == 2) {
            fn_8009F818(M2C_FIELD(lbl_7_bss_10, s32 *, 0x48), 4);
            M2C_FIELD(lbl_7_bss_10, s32 *, 0x2FC) = (s32) ((s32)0);
            fn_8009F818(M2C_FIELD(lbl_7_bss_10, s32 *, 0x2FC), 0);
            fn_80177F4C(&spC, ((s32)0));
            temp_r27_2 = (s32) M2C_FIELD(spC, u16 *, 2) >> 1;
            fn_8009F818(M2C_FIELD(lbl_7_bss_10, s32 *, 0x2FC), 0);
            temp_r26_2 = temp_r27_2 << 7;
            temp_r28 = lbl_7_bss_10;
            temp_r3_2 = fn_8015FFD4(temp_r26_2);
            M2C_FIELD(temp_r28, u32 *, 0x204) = temp_r3_2;
            if (temp_r3_2 != 0) {
                temp_r3_3 = fn_8015FFD4(temp_r26_2);
                M2C_FIELD(temp_r28, u32 *, 0x208) = temp_r3_3;
                if (temp_r3_3 == 0) {
                    fn_80160030((s32) M2C_FIELD(temp_r28, u32 *, 0x204));
                } else {
                    temp_r3_4 = fn_8015FFD4((temp_r27_2 * 2) << 5);
                    M2C_FIELD(temp_r28, u32 *, 0x200) = temp_r3_4;
                    if (!temp_r3_4) {
                        fn_80160030(M2C_FIELD(lbl_7_bss_10, s32 *, 0x204));
                        fn_80160030(M2C_FIELD(lbl_7_bss_10, s32 *, 0x208));
                    } else {
                        fn_800B0340(((s32)0), M2C_FIELD(temp_r28, u32 *, 0x208), M2C_FIELD(temp_r28, u32 *, 0x204), M2C_FIELD(temp_r28, u32 *, 0x200));
                    }
                }
            }
        }
        fn_800A7208((temp_r31_2 + (fn_80017B64() + 0x1F)) & 0xFFFFFFE0);
        M2C_FIELD(lbl_7_bss_10, s32 *, 0xAC) = 0;
        M2C_FIELD(lbl_7_bss_10, s32 *, 0xC8) = 0;
        fn_800A16B4(0);
        fn_800A6ECC(0);
        fn_800A8D5C(NULL);
        if ((void *) M2C_FIELD(lbl_7_bss_10, void **, 0x58) == NULL) {
            M2C_FIELD(lbl_7_bss_10, void **, 0x58) = (void *) (fn_800C3A04(lbl_7_bss_10));
            fn_800C3E38((s32) M2C_FIELD(lbl_7_bss_10, void **, 0x58));
        }
        M2C_FIELD(lbl_7_bss_10, s8 *, 0xA9) = 1;
    }
    return 0;
}
