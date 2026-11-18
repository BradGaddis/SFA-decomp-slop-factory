#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025F7A0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_8038A6D8;
extern const f32 lbl_8038A7BC;

    extern M2C_UNK fn_80121664;
    extern M2C_UNK __attribute__((aligned(16))) fn_801216F8;
    extern M2C_UNK fn_80120BD4;
    extern M2C_UNK fn_80120B68;
u32 fn_801208E8(u32 arg0) {
    u16 s0;
    s16 spC;
    f32 temp_f31_2;
    s16 sp8;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    s16 spA;
    u32 temp_r0;
    u32 temp_r3_2;
    u32 temp_r3;
    u32 temp_ret;
    u8 *phi_r29_2;
    s32 phi_r28;
    u8 *phi_r29;
    u32 phi_r31;
    s32 phi_r28_2;
    u8 temp_r26;
    M2C_UNK *phi_r31_2;
    u32 phi_r3;
    u32 b0;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xD0);
    temp_r3 = temp_ret;
    phi_r3 = temp_r3;
    if (!(temp_r3 != 8)) {
        return phi_r3;
    }
        fn_8002010C(temp_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *)) (fn_80120B68);
        M2C_FIELD(temp_r3, void (**)(void *), 0x2C) = (void (*)(void *)) (fn_80120BD4);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_801216F8);
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u8 *, 0xC4) = 3U;
        temp_r26 = M2C_FIELD(temp_r3, u8 *, 0xC4);
        /* add `extern f32 fn_8015FFD4(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_r3_2 = fn_8015FFD4((s8) temp_r26 * 0xC0);
        phi_r31 = temp_r3_2;
        if (temp_r3_2 == 0) {
        phi_r31 = 0U;
        } else {
        temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
        temp_f28 = lbl_8038A6D8;
        temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 4);
        temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 8);
        phi_r28 = 0;
        phi_r29 = (void *) temp_r3_2;
        loop_5:
        if (phi_r28 < (s8) temp_r26) {
        memcpy(phi_r29, temp_r3, 0x38);
        M2C_FIELD(phi_r29, s32 *, 0x34) = -1;
        M2C_FIELD(phi_r29, f32 *, 0x80) = temp_f28;
        M2C_FIELD(phi_r29, f32 *, 0x84) = temp_f28;
        M2C_FIELD(phi_r29, f32 *, 0x88) = temp_f28;
        M2C_FIELD(phi_r29, s32 *, 0x90) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x94) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x98) = 0;
        memcpy(phi_r29 + 0x40, (u32) &lbl_8021D1E0, 0x40);
        M2C_FIELD(phi_r29, f32 *, 0x9C) = temp_f29;
        M2C_FIELD(phi_r29, f32 *, 0xA0) = temp_f31;
        M2C_FIELD(phi_r29, f32 *, 0xA4) = temp_f30;
        M2C_FIELD(phi_r29, s32 *, 0xA8) = 0;
        M2C_FIELD(phi_r29, s8 *, 0xAC) = 0;
        M2C_FIELD(phi_r29, s16 *, 0xB0) = 0;
        phi_r28 += 1;
        phi_r29 += 0xC0;
        goto loop_5;
        }
        }
        M2C_FIELD(temp_r3, u32 *, 0xC0) = phi_r31;
        temp_r0 = M2C_FIELD(temp_r3, u32 *, 0xC0);
        if (temp_r0 == 0) {
        return fn_8003CFD0((u32) &lbl_802B2900, temp_r3);
        }
        temp_f30_2 = lbl_8038A6D8;
        temp_f31_2 = lbl_8038A7BC;
        phi_r28_2 = 0;
        phi_r29_2 = (void *) temp_r0;
        phi_r31_2 = &lbl_8025F7A0;
        phi_r3 = 0x10000U;
        loop_10:
        if (phi_r28_2 < (s8) M2C_FIELD(temp_r3, u8 *, 0xC4)) {
        M2C_FIELD(phi_r29_2, f32 *, 0x80) = temp_f30_2;
        M2C_FIELD(phi_r29_2, f32 *, 0x84) = temp_f31_2;
        M2C_FIELD(phi_r29_2, f32 *, 0x88) = temp_f30_2;
        M2C_FIELD(phi_r29_2, s32 *, 0x90) = 0;
        M2C_FIELD(phi_r29_2, s32 *, 0x94) = (s32) (0x8000 & ~-((M2C_FIELD(phi_r31_2, s32 *, 4) != 0) & 1));
        M2C_FIELD(phi_r29_2, s32 *, 0x98) = 0;
        sp8 = (s16) M2C_FIELD(phi_r29_2, s32 *, 0x90);
        spA = (s16) M2C_FIELD(phi_r29_2, s32 *, 0x94);
        spC = (s16) M2C_FIELD(phi_r29_2, s32 *, 0x98);
        fn_80014E84((u32) (phi_r29_2 + 0x40), (u32) &sp8, (u32) M2C_FIELD(phi_r29_2, u8 *, 0xAC), (u32) (phi_r29_2 + 0x80));
        M2C_FIELD(phi_r29_2, u32 *, 0x34) = fn_80067D2C(M2C_FIELD(phi_r31_2, u32 *, 0), (u32) phi_r29_2, 0U, (u32) (phi_r29_2 + 0x40), 0x21FFU);
        M2C_FIELD(phi_r29_2, s32 *, 0xA8) = 0;
        M2C_FIELD(phi_r29_2, u8 *, 0xB1) = (u8) (M2C_FIELD(phi_r29_2, u8 *, 0xB1) | 4);
        phi_r28_2 += 1;
        phi_r29_2 += 0xC0;
        phi_r31_2 += 8;
        phi_r3 = 1U;
        goto loop_10;
        }
        /* Duplicate return node #11. Try simplifying control flow for better match */
        return phi_r3;
}
