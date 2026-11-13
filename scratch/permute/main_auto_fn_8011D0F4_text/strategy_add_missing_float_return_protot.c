#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025FABC;
__declspec(section ".data") extern M2C_UNK lbl_8025FB34;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_8038A6D8;

    extern M2C_UNK fn_80121664;
    extern M2C_UNK fn_8011D944;
    extern M2C_UNK fn_8011D9D0;
    extern M2C_UNK fn_8011D4B8;
u32 fn_8011D0F4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 spC;
    s16 spA;
    u32 temp_r3;
    u32 phi_r3;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_ctr;
    s32 temp_r28;
    s32 temp_r6;
    u32 temp_r0;
    u8 *phi_r7;
    u32 temp_r3_2;
    u32 temp_ret;
    u8 temp_r22;
    void *temp_r3_3;
    u8 *temp_r5;
    s32 phi_r30;
    u8 *phi_r24;
    u32 phi_r23;
    M2C_UNK *phi_r29;
    u8 *phi_r30_2;
    s32 phi_r28;
    u8 *phi_r8;
    s32 phi_r6;
    s16 sp8;
    s32 phi_ctr;
    f32 temp_f28;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x150);
    temp_r3 = temp_ret;
    phi_r3 = temp_r3;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8011D4B8);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_8011D9D0);
        M2C_FIELD(temp_r3, u32 (**)(s32), 0x24) = (unsigned int (*)(int)) (fn_8011D944);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u8 *, 0xC4) = 5U;
        temp_r22 = M2C_FIELD(temp_r3, u8 *, 0xC4);
        /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8015FFD4((s8) temp_r22 * 0xC0);
        phi_r23 = temp_r3_2;
        if (temp_r3_2 == 0) {
            phi_r23 = 0U;
        } else {
            temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
            temp_f28 = lbl_8038A6D8;
            temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
            temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
            phi_r30 = 0;
            phi_r24 = (void *) temp_r3_2;
loop_5:
            if (phi_r30 < (s8) temp_r22) {
                memcpy(phi_r24, temp_r3, 0x38);
                M2C_FIELD(phi_r24, s32 *, 0x34) = -1;
                M2C_FIELD(phi_r24, f32 *, 0x80) = temp_f28;
                M2C_FIELD(phi_r24, f32 *, 0x84) = temp_f28;
                M2C_FIELD(phi_r24, f32 *, 0x88) = temp_f28;
                M2C_FIELD(phi_r24, s32 *, 0x90) = 0;
                M2C_FIELD(phi_r24, s32 *, 0x94) = 0;
                M2C_FIELD(phi_r24, s32 *, 0x98) = 0;
                memcpy(phi_r24 + 0x40, (u32) &lbl_8021D1E0, 0x40);
                M2C_FIELD(phi_r24, f32 *, 0x9C) = temp_f29;
                M2C_FIELD(phi_r24, f32 *, 0xA0) = temp_f30;
                M2C_FIELD(phi_r24, f32 *, 0xA4) = temp_f31;
                M2C_FIELD(phi_r24, s32 *, 0xA8) = 0;
                M2C_FIELD(phi_r24, s8 *, 0xAC) = 0;
                M2C_FIELD(phi_r24, s16 *, 0xB0) = 0;
                phi_r30 += 1;
                phi_r24 += 0xC0;
                goto loop_5;
            }
        }
        M2C_FIELD(temp_r3, u32 *, 0xC0) = phi_r23;
        temp_r0 = M2C_FIELD(temp_r3, u32 *, 0xC0);
        if (temp_r0 == 0) {
            return fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        }
        M2C_FIELD(temp_r3, u32 *, 0xD0) = arg0;
        M2C_FIELD(temp_r3, u8 ***, 0xD4) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
        M2C_FIELD(temp_r3, u8 *, 0xF1) = (u8) arg3;
        phi_r29 = &lbl_8025FABC;
        phi_r30_2 = (void *) temp_r0;
        phi_r28 = 0;
        do {
            if (M2C_FIELD(phi_r29, s16 *, 0x14) != 0) {
                temp_r3_3 = phi_r30_2 + 0x80;
                M2C_FIELD(phi_r30_2, f32 *, 0x80) = (f32) M2C_FIELD(phi_r29, f32 *, 8);
                M2C_FIELD(phi_r30_2, f32 *, 0x84) = (f32) M2C_FIELD(phi_r29, f32 *, 0xC);
                M2C_FIELD(phi_r30_2, f32 *, 0x88) = (f32) M2C_FIELD(phi_r29, f32 *, 0x10);
                fn_8015E8DC(temp_r3_3, temp_r3_3, ((s32)0));
                M2C_FIELD(phi_r30_2, u8 *, 0xB0) = (u8) (M2C_FIELD(phi_r30_2, u8 *, 0xB0) | 0x80);
            } else {
                M2C_FIELD(phi_r30_2, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
                M2C_FIELD(phi_r30_2, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
                M2C_FIELD(phi_r30_2, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
                M2C_FIELD(phi_r30_2, s32 *, 0x90) = (s32) M2C_FIELD(arg2, s32 *, 0);
                M2C_FIELD(phi_r30_2, s32 *, 0x94) = (s32) M2C_FIELD(arg2, s32 *, 4);
                M2C_FIELD(phi_r30_2, s32 *, 0x98) = (s32) M2C_FIELD(arg2, s32 *, 8);
            }
            sp8 = (s16) M2C_FIELD(phi_r30_2, s32 *, 0x90);
            spA = (s16) M2C_FIELD(phi_r30_2, s32 *, 0x94);
            spC = (s16) M2C_FIELD(phi_r30_2, s32 *, 0x98);
            fn_80014E84((u32) (phi_r30_2 + 0x40), (u32) &sp8, (u32) M2C_FIELD(phi_r30_2, u8 *, 0xAC), (u32) (phi_r30_2 + 0x80));
            M2C_FIELD(phi_r30_2, u32 *, 0x34) = fn_80067D2C(M2C_FIELD(phi_r29, u32 *, 4), (u32) phi_r30_2, 0U, (u32) (phi_r30_2 + 0x40), 0x20FEU);
            temp_r28 = phi_r28 + 1;
            M2C_FIELD(phi_r30_2, s32 *, 0xA8) = (s32) M2C_FIELD(phi_r29, s32 *, 0);
            phi_r29 += 0x18;
            phi_r30_2 += 0xC0;
            phi_r28 = temp_r28;
        } while (temp_r28 < 5);
        M2C_FIELD(temp_r3, s8 *, 0xED) = 0;
        temp_r5 = (u8 *)&lbl_8025FB34 + ((M2C_FIELD(temp_r3, u8 *, 0xF1) % 6) * 0x34);
        phi_r8 = (unsigned char *) (temp_r3 + 4);
        phi_r6 = 1;
        phi_r7 = (unsigned char *) (M2C_FIELD(temp_r3, u32 *, 0xC0) + 0xC0);
        phi_ctr = 2;
        phi_r3 = (u32) (temp_r5 + 4);
        do {
            M2C_FIELD(phi_r8, f32 *, 0xD8) = (f32) lbl_8038A6D8;
            switch (phi_r6) {                       /* switch 1; irregular */
            case 1:                                 /* switch 1 */
                M2C_FIELD(phi_r7, f32 *, 0x84) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
                break;
            case 2:                                 /* switch 1 */
                M2C_FIELD(phi_r7, s32 *, 0x94) = (s32) M2C_FIELD(temp_r5, s32 *, 0x14);
                break;
            case 3:                                 /* switch 1 */
                M2C_FIELD(phi_r7, s32 *, 0x98) = (s32) M2C_FIELD(temp_r5, s32 *, 0x24);
                break;
            }
            temp_r6 = phi_r6 + 1;
            M2C_FIELD(phi_r8, f32 *, 0xDC) = (f32) lbl_8038A6D8;
            switch (temp_r6) {                      /* switch 2; irregular */
            case 1:                                 /* switch 2 */
                M2C_FIELD(phi_r7, f32 *, 0x144) = (f32) M2C_FIELD(temp_r5, f32 *, 4);
                break;
            case 2:                                 /* switch 2 */
                M2C_FIELD(phi_r7, s32 *, 0x154) = (s32) M2C_FIELD(temp_r5, s32 *, 0x14);
                break;
            case 3:                                 /* switch 2 */
                M2C_FIELD(phi_r7, s32 *, 0x158) = (s32) M2C_FIELD(temp_r5, s32 *, 0x24);
                break;
            }
            temp_ctr = phi_ctr - 1;
            phi_r8 += 8;
            phi_r6 = temp_r6 + 1;
            phi_r7 += 0x180;
            phi_ctr = temp_ctr;
        } while (temp_ctr != 0);
        /* Duplicate return node #33. Try simplifying control flow for better match */
        return phi_r3;
    }
    return phi_r3;
}
