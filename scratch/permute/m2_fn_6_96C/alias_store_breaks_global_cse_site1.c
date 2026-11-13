#include "types.h"

extern u32 fn_8009F84C();                               /* extern */
extern void *lbl_6_bss_260;

s32 fn_6_96C(s32 arg0) {
    M2C_UNK sp8;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r31;
    s32 temp_r3;
    u32 temp_r25;
    u32 temp_r26;
    void *temp_r24;
    u8 *temp_r29;
    u8 *temp_r30;
    s32 phi_r31;
    s32 phi_r28;
    u32 phi_r21;
    u32 phi_r20;
    u32 phi_r20_2;
    s32 phi_r27;

    u8 *sp40;
    fn_8001A598(arg0, &sp8);
    phi_r27 = 0;
    if ((u32) sp40 == 3) {
        if ((arg0 != 1) && (arg0 < 1)) {
            if (arg0 < 0) {

            } else {
                temp_r30 = lbl_6_bss_260;
                M2C_FIELD(temp_r30, s32 *, 0x12C) = 0x10010000;
                temp_r29 = temp_r30 + 0x1D8;
                M2C_FIELD(temp_r30, s32 *, 0x130) = 0x10020000;
                phi_r31 = 0;
                phi_r28 = 0;
                do {
                    fn_8009F818(M2C_FIELD(temp_r30, s32 *, 0x48), phi_r31);
                    temp_r3 = M2C_FIELD(temp_r30, s32 *, 0x48);
                    if (phi_r31 == 0) {
                        fn_8009F818(temp_r3, 0);
                        fn_8017AF20(((s32)0), 0U, 0U, 0xFAU);
                    } else {
                        temp_r24 = temp_r29 + phi_r28;
                        fn_8009F818(temp_r3, phi_r31);
                        fn_8009F818(((s32)0), 0);
                        temp_r22 = ((s32)0);
                        fn_8009F818(((s32)0), 1);
                        temp_r23 = ((s32)0);
                        temp_r25 = fn_8009F84C(temp_r22);
                        temp_r26 = fn_8009F84C(temp_r23);
                        M2C_FIELD(temp_r24, u32 *, 8) = fn_8015FFD4(temp_r25 * 4);
                        phi_r21 = 0U;
                        phi_r20 = 0U;
loop_10:
                        if (phi_r21 < temp_r25) {
                            *(M2C_FIELD(temp_r24, u8 ***, 8) + phi_r20) = (unsigned char *) (M2C_FIELD(temp_r30, u32 *, 0x12C));
                            fn_8009F818(temp_r22, (s32) phi_r21);
                            fn_8017AF20(((s32)0), M2C_FIELD(temp_r30, u32 *, 0x12C), 1U, 0xFAU);
                            M2C_FIELD(temp_r30, u32 *, 0x12C) = (u32) (M2C_FIELD(temp_r30, u32 *, 0x12C) + 1);
                            phi_r21 += 1;
                            phi_r20 += 4;
                            goto loop_10;
                        }
                        phi_r20_2 = 0U;
loop_13:
                        if (phi_r20_2 < temp_r26) {
                            fn_8009F818(temp_r23, (s32) phi_r20_2);
                            fn_8017AF20(((s32)0), M2C_FIELD(temp_r30, u32 *, 0x130), 1U, 0xFAU);
                            M2C_FIELD(temp_r30, u32 *, 0x130) = (u32) (M2C_FIELD(temp_r30, u32 *, 0x130) + 1);
                            phi_r20_2 += 1;
                            goto loop_13;
                        }
                    }
                    temp_r31 = phi_r31 + 1;
                    *((s32 *) &phi_r31) = temp_r31;
                    phi_r28 += 0x14;
                } while (temp_r31 < 0xA);
            }
        }
    } else {
        phi_r27 = -1;
    }
    return phi_r27;
}
