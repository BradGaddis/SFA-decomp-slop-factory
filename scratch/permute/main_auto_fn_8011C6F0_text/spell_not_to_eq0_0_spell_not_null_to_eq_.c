#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025FC6C;
__declspec(section ".data") extern M2C_UNK lbl_8025FD20;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385750;
extern s32 lbl_80385758;
extern const f32 lbl_8038A6D8;

    extern M2C_UNK fn_8011CFF4;
    extern M2C_UNK fn_80121664;
    extern M2C_UNK fn_801216F8;
    extern M2C_UNK fn_801218F0;
    extern M2C_UNK fn_8011CB4C;
u32 fn_8011C6F0(u32 arg0) {
    u8 sp_frame[116] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s16 *)(sp_frame - 0xC))
#define arg_sp18 (*(u16 *)(sp_frame - 0x8))
#define arg_sp1C (*(s16 *)(sp_frame - 0x4))
#define arg_sp20 (*(u16 *)(sp_frame + 0x0))
#define arg_sp24 (*(s16 *)(sp_frame + 0x4))
#define arg_sp28 (*(s16 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))

    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r24;
    u32 temp_r25;
    u32 temp_r25_4;
    u32 temp_r27;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r5;
    u32 temp_ret;
    u8 temp_r30;
    u8 *temp_r25_2;
    u8 *temp_r25_3;
    u8 *temp_r30_2;
    u8 *temp_r3_3;
    s32 *phi_r24;
    u32 phi_r25;
    s32 phi_r25_2;
    u8 *phi_r27;
    u32 phi_r29;
    M2C_UNK *phi_r27_2;
    u8 *phi_r25_3;
    s32 phi_r24_2;
    s32 *phi_r28;
    s32 phi_r24_3;
    u8 *phi_r25_4;
    M2C_UNK *phi_r24_4;
    s32 *phi_r29_2;
    s32 phi_r27_3;
    u32 phi_r3;
    u8 *phi_r31;
    u32 phi_r25_5;
    u32 phi_r3_2;
    u8 *phi_r30;
    u8 *phi_r30_2;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0x160);
    temp_r3 = temp_ret;
    phi_r3_2 = temp_r3;
    if (temp_r3 != 0) {
        fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_8011CB4C);
        M2C_FIELD(temp_r3, u32 (**)(u32, f32), 0x2C) = (unsigned int (*)(unsigned int, float)) (fn_801218F0);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_801216F8);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u8 *, 0xC4) = 9U;
        phi_r24 = &lbl_80385750;
        phi_r25 = 0U;
        phi_r28 = &lbl_80385750;
        do {
            temp_r25 = phi_r25 + 1;
            M2C_FIELD(temp_r3, u8 *, 0xC4) = (u8) (fn_8006F160(*phi_r24) + M2C_FIELD(temp_r3, u8 *, 0xC4) + 1);
            phi_r24 += 4;
            phi_r25 = temp_r25;
        } while (temp_r25 < 2U);
        temp_r30 = M2C_FIELD(temp_r3, u8 *, 0xC4);
        temp_r3_2 = fn_8015FFD4((s8) temp_r30 * 0xC0);
        phi_r29 = temp_r3_2;
        if ((temp_r3_2 == 0)) {
            phi_r29 = 0U;
        } else {
            temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
            temp_f28 = lbl_8038A6D8;
            temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
            temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
            phi_r25_2 = 0;
            phi_r27 = (void *) temp_r3_2;
loop_7:
            if (phi_r25_2 < (s8) temp_r30) {
                memcpy(phi_r27, temp_r3, 0x38);
                M2C_FIELD(phi_r27, s32 *, 0x34) = -1;
                M2C_FIELD(phi_r27, f32 *, 0x80) = temp_f28;
                M2C_FIELD(phi_r27, f32 *, 0x84) = temp_f28;
                M2C_FIELD(phi_r27, f32 *, 0x88) = temp_f28;
                M2C_FIELD(phi_r27, s32 *, 0x90) = 0;
                M2C_FIELD(phi_r27, s32 *, 0x94) = 0;
                M2C_FIELD(phi_r27, s32 *, 0x98) = 0;
                memcpy(phi_r27 + 0x40, (u32) &lbl_8021D1E0, 0x40);
                M2C_FIELD(phi_r27, f32 *, 0x9C) = temp_f29;
                M2C_FIELD(phi_r27, f32 *, 0xA0) = temp_f30;
                M2C_FIELD(phi_r27, f32 *, 0xA4) = temp_f31;
                M2C_FIELD(phi_r27, s32 *, 0xA8) = 0;
                M2C_FIELD(phi_r27, s8 *, 0xAC) = 0;
                M2C_FIELD(phi_r27, s16 *, 0xB0) = 0;
                phi_r25_2 += 1;
                phi_r27 += 0xC0;
                goto loop_7;
            }
        }
        M2C_FIELD(temp_r3, u32 *, 0xC0) = phi_r29;
        temp_r5 = M2C_FIELD(temp_r3, u32 *, 0xC0);
        if (temp_r5 == NULL) {
            return fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        }
        M2C_FIELD(temp_r3, u32 (**)(u32), 0xC8) = (unsigned int (*)(unsigned int)) (fn_8011CFF4);
        phi_r27_2 = &lbl_8025FC6C;
        phi_r25_3 = (void *) temp_r5;
        phi_r24_2 = 0;
        do {
            temp_r3_3 = phi_r25_3 + 0x80;
            M2C_FIELD(phi_r25_3, f32 *, 0x80) = (f32) M2C_FIELD(phi_r27_2, f32 *, 8);
            M2C_FIELD(phi_r25_3, f32 *, 0x84) = (f32) M2C_FIELD(phi_r27_2, f32 *, 0xC);
            M2C_FIELD(phi_r25_3, f32 *, 0x88) = (f32) M2C_FIELD(phi_r27_2, f32 *, 0x10);
            fn_8015E8DC(temp_r3_3, temp_r3_3, ((s32)0));
            arg_sp1C = (s16) M2C_FIELD(phi_r25_3, s32 *, 0x90);
            arg_sp1C = (s16) M2C_FIELD(phi_r25_3, s32 *, 0x94);
            arg_sp20 = (s16) M2C_FIELD(phi_r25_3, s32 *, 0x98);
            fn_80014E84((u32) (phi_r25_3 + 0x40), (u32) &arg_sp1C, (u32) M2C_FIELD(phi_r25_3, u8 *, 0xAC), (u32) (phi_r25_3 + 0x80));
            M2C_FIELD(phi_r25_3, u32 *, 0x34) = fn_80067D2C(M2C_FIELD(phi_r27_2, u32 *, 4), (u32) phi_r25_3, 0U, (u32) (phi_r25_3 + 0x40), 0x20FEU);
            temp_r24 = phi_r24_2 + 1;
            M2C_FIELD(phi_r25_3, s32 *, 0xA8) = (s32) M2C_FIELD(phi_r27_2, s32 *, 0);
            M2C_FIELD(phi_r25_3, u8 *, 0xB1) = (u8) (M2C_FIELD(phi_r25_3, u8 *, 0xB1) | 0x10);
            temp_r25_2 = phi_r25_3 + 0xC0;
            phi_r27_2 += 0x14;
            phi_r25_3 = temp_r25_2;
            phi_r24_2 = temp_r24;
            phi_r25_4 = temp_r25_2;
        } while (temp_r24 < 9);
        phi_r29_2 = &lbl_80385758;
        phi_r27_3 = 0;
        phi_r30 = (void *) temp_r3;
        phi_r30_2 = (void *) temp_r3;
        do {
            arg_sp10 = fn_8006F160(*phi_r28) + 1;
            phi_r24_3 = 0;
            phi_r31 = phi_r30;
loop_19:
            if (phi_r24_3 < arg_sp10) {
                if (fn_8006F028((u32) *phi_r28, (u32) phi_r24_3, (u32) &arg_sp50, (u32) &arg_sp24) >= 0) {
                    M2C_FIELD(phi_r25_4, f32 *, 0x80) = arg_sp50;
                    M2C_FIELD(phi_r25_4, f32 *, 0x84) = arg_sp54;
                    M2C_FIELD(phi_r25_4, f32 *, 0x88) = arg_sp58;
                    M2C_FIELD(phi_r25_4, s32 *, 0x90) = (s32) arg_sp24;
                    M2C_FIELD(phi_r25_4, s32 *, 0x94) = (s32) arg_sp24;
                    M2C_FIELD(phi_r25_4, s32 *, 0x98) = (s32) arg_sp28;
                    arg_sp14 = (s16) M2C_FIELD(phi_r25_4, s32 *, 0x90);
                    arg_sp14 = (s16) M2C_FIELD(phi_r25_4, s32 *, 0x94);
                    arg_sp18 = (s16) M2C_FIELD(phi_r25_4, s32 *, 0x98);
                    fn_80014E84(phi_r25_4 + 0x40, (u32) &arg_sp14, (u32) M2C_FIELD(phi_r25_4, u8 *, 0xAC), phi_r25_4 + 0x80);
                    temp_r30_2 = phi_r30_2 + 4;
                    M2C_FIELD(phi_r31, f32 *, 0xD0) = (f32) (fn_80015AFC(2) & 0xF);
                    M2C_FIELD(phi_r25_4, s32 *, 0xA8) = (s32) *phi_r29_2;
                    phi_r31 += 4;
                    phi_r3 = 6U;
                    phi_r30 = temp_r30_2;
                    phi_r30_2 = temp_r30_2;
                    phi_r30_2 = temp_r30_2;
                    if (phi_r27_3 == 0) {
                        phi_r3 = 5U;
                    }
                    M2C_FIELD(phi_r25_4, u32 *, 0x34) = fn_80067D2C(phi_r3, (u32) phi_r25_4, 0U, (u32) (phi_r25_4 + 0x40), 0x20FEU);
                    M2C_FIELD(phi_r25_4, u8 *, 0xB1) = (u8) (M2C_FIELD(phi_r25_4, u8 *, 0xB1) | 0x10);
                    temp_r25_3 = phi_r25_4 + 0xC0;
                    phi_r25_4 = temp_r25_3;
                    phi_r25_4 = temp_r25_3;
                }
                phi_r24_3 += 1;
                goto loop_19;
            }
            temp_r27 = phi_r27_3 + 1;
            phi_r28 += 4;
            phi_r29_2 += 4;
            phi_r27_3 = (s32) temp_r27;
        } while (temp_r27 < 2U);
        phi_r24_4 = &lbl_8025FD20;
        phi_r25_5 = 0U;
        do {
            arg_sp40 = M2C_FIELD(phi_r24_4, f32 *, 0);
            arg_sp44 = M2C_FIELD(phi_r24_4, f32 *, 4);
            arg_sp48 = M2C_FIELD(phi_r24_4, f32 *, 8);
            fn_8015E8DC(&arg_sp40, &arg_sp40, ((s32)0));
            arg_sp30 = (s32) M2C_FIELD(phi_r24_4, s16 *, 0xC);
            arg_sp34 = (s32) M2C_FIELD(phi_r24_4, s16 *, 0xE);
            arg_sp38 = (s32) M2C_FIELD(phi_r24_4, s16 *, 0x10);
            temp_r25_4 = phi_r25_5 + 1;
            phi_r24_4 += 0x14;
            phi_r25_5 = temp_r25_4;
            phi_r3_2 = fn_8011D0F4(temp_r3, (u32) &arg_sp40, (u32) &arg_sp30, (u32) M2C_FIELD(phi_r24_4, s16 *, 0x12));
        } while (temp_r25_4 < 6U);
        /* Duplicate return node #23. Try simplifying control flow for better match */
        return phi_r3_2;
    }
    return phi_r3_2;
}
