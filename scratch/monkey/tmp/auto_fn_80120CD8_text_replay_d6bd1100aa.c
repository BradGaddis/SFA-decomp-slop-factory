#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021D1E0;
__declspec(section ".data") extern M2C_UNK lbl_80223460;
__declspec(section ".data") extern M2C_UNK lbl_8025F770;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A6FC;
extern const f32 lbl_8038A708;
extern const f32 lbl_8038A7C0;
extern const f32 lbl_8038A7C4;
extern const f32 lbl_8038A7C8;

    extern M2C_UNK fn_80121664;
    extern M2C_UNK fn_801216F8;
    extern M2C_UNK fn_801214A0;
    extern M2C_UNK fn_801211D0;
u32 fn_80120CD8(u32 arg0) {
    s16 sp34;
    s16 sp32;
    s16 sp30;
    s16 sp2C;
    s16 sp2A;
    s16 sp28;
    s16 sp24;
    s16 sp22;
    s16 sp20;
    s16 sp1C;
    s16 sp1A;
    s16 sp18;
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    M2C_UNK *var_r25_2;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    s32 temp_r0;
    s32 var_r25;
    s32 var_r26_2;
    s32 var_r26_3;
    s32 var_r26_4;
    s32 var_r27_2;
    s32 var_r27_3;
    s32 var_r30;
    s32 var_r30_2;
    s8 var_r3_2;
    u32 temp_r25_2;
    u32 temp_ret;
    u32 var_r26;
    u32 var_r27;
    u32 var_r3;
    u8 temp_r25;
    u8 *var_r28;

    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, (s32) arg0, -1, 0xF0);
    var_r3 = temp_ret;
    if (var_r3 != 0) {
        fn_8002010C(var_r3, 1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        M2C_FIELD(var_r3, u32 (**)(u32), 0x20) = (unsigned int (*)(unsigned int)) (fn_801211D0);
        M2C_FIELD(var_r3, u32 (**)(f32, f32, f32), 0x2C) = (unsigned int (*)(float, float, float)) (fn_801214A0);
        M2C_FIELD(var_r3, void (**)(void *), 0x24) = (void (*)(void *)) (fn_801216F8);
        M2C_FIELD(var_r3, void (**)(void *), 0x28) = (void (*)(void *)) (fn_80121664);
        M2C_FIELD(var_r3, u16 *, 6) = (u16) (M2C_FIELD(var_r3, u16 *, 6) | 1);
        M2C_FIELD(var_r3, u8 *, 0xC4) = 0xDU;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 1) {
            M2C_FIELD(var_r3, u8 *, 0xC4) = (u8) (M2C_FIELD(var_r3, u8 *, 0xC4) - 2);
        }
        temp_r25 = M2C_FIELD(var_r3, u8 *, 0xC4);
        var_r26 = fn_8015FFD4((s8) temp_r25 * 0xC0);
        if (var_r26 == 0) {
            var_r26 = 0;
        } else {
            temp_f29 = M2C_FIELD(&lbl_80223460, f32 *, 0);
            temp_f28 = lbl_8038A6D8;
            temp_f30 = M2C_FIELD(&lbl_80223460, f32 *, 4);
            var_r27 = var_r26;
            temp_f31 = M2C_FIELD(&lbl_80223460, f32 *, 8);
            var_r30 = 0;
loop_7:
            if (var_r30 < (s8) temp_r25) {
                memcpy((void *) var_r27, var_r3, 0x38);
                M2C_FIELD(var_r27, s32 *, 0x34) = -1;
                M2C_FIELD(var_r27, f32 *, 0x80) = temp_f28;
                M2C_FIELD(var_r27, f32 *, 0x84) = temp_f28;
                M2C_FIELD(var_r27, f32 *, 0x88) = temp_f28;
                M2C_FIELD(var_r27, s32 *, 0x90) = 0;
                M2C_FIELD(var_r27, s32 *, 0x94) = 0;
                M2C_FIELD(var_r27, s32 *, 0x98) = 0;
                memcpy(var_r27 + 0x40, (u32) &lbl_8021D1E0, 0x40);
                M2C_FIELD(var_r27, f32 *, 0x9C) = temp_f29;
                var_r30 += 1;
                M2C_FIELD(var_r27, f32 *, 0xA0) = temp_f30;
                M2C_FIELD(var_r27, f32 *, 0xA4) = temp_f31;
                M2C_FIELD(var_r27, s32 *, 0xA8) = 0;
                M2C_FIELD(var_r27, s8 *, 0xAC) = 0;
                M2C_FIELD(var_r27, s16 *, 0xB0) = 0;
                var_r27 += 0xC0;
                goto loop_7;
            }
        }
        M2C_FIELD(var_r3, u32 *, 0xC0) = var_r26;
        temp_r25_2 = M2C_FIELD(var_r3, u32 *, 0xC0);
        if (temp_r25_2 == 0) {
            return fn_8003CFD0((u32) &lbl_802B2900, var_r3);
        }
        sp30 = (s16) M2C_FIELD(temp_r25_2, s32 *, 0x90);
        sp32 = (s16) M2C_FIELD(temp_r25_2, s32 *, 0x94);
        sp34 = (s16) M2C_FIELD(temp_r25_2, s32 *, 0x98);
        fn_80014E84(temp_r25_2 + 0x40, (u32) &sp30, (u32) M2C_FIELD(temp_r25_2, u8 *, 0xAC), temp_r25_2 + 0x80);
        M2C_FIELD(temp_r25_2, u32 *, 0x34) = fn_80067D2C(0x3DU, temp_r25_2, 0U, temp_r25_2 + 0x40, 0x21FFU);
        temp_f31_2 = lbl_8038A6FC;
        var_r28 = (unsigned char *) (temp_r25_2 + 0xC0);
        var_r27_2 = 0;
        var_r26_2 = 1;
        M2C_FIELD(temp_r25_2, u8 *, 0xB1) = (u8) (M2C_FIELD(temp_r25_2, u8 *, 0xB1) | 4);
        do {
            M2C_FIELD(var_r28, f32 *, 0x84) = temp_f31_2;
            M2C_FIELD(var_r28, s32 *, 0x94) = var_r27_2;
            sp28 = (s16) M2C_FIELD(var_r28, s32 *, 0x90);
            sp2A = (s16) M2C_FIELD(var_r28, s32 *, 0x94);
            sp2C = (s16) M2C_FIELD(var_r28, s32 *, 0x98);
            fn_80014E84((u32) (var_r28 + 0x40), (u32) &sp28, (u32) M2C_FIELD(var_r28, u8 *, 0xAC), (u32) (var_r28 + 0x80));
            M2C_FIELD(var_r28, u32 *, 0x34) = fn_80067D2C(0x3EU, (u32) var_r28, 0U, (u32) (var_r28 + 0x40), 0x21FFU);
            var_r26_2 += 1;
            var_r27_2 += 0x8000;
            M2C_FIELD(var_r28, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r28, u8 *, 0xB1) | 4);
            var_r28 += 0xC0;
        } while (var_r26_2 <= 2);
        temp_f31_3 = lbl_8038A7C0;
        var_r25 = 0;
        var_r26_3 = 3;
        do {
            M2C_FIELD(var_r28, f32 *, 0x84) = temp_f31_3;
            M2C_FIELD(var_r28, s32 *, 0x94) = var_r25;
            sp20 = (s16) M2C_FIELD(var_r28, s32 *, 0x90);
            sp22 = (s16) M2C_FIELD(var_r28, s32 *, 0x94);
            sp24 = (s16) M2C_FIELD(var_r28, s32 *, 0x98);
            fn_80014E84((u32) (var_r28 + 0x40), (u32) &sp20, (u32) M2C_FIELD(var_r28, u8 *, 0xAC), (u32) (var_r28 + 0x80));
            M2C_FIELD(var_r28, u32 *, 0x34) = fn_80067D2C(0x3FU, (u32) var_r28, 0U, (u32) (var_r28 + 0x40), 0x21FFU);
            var_r26_3 += 1;
            var_r25 += 0x5555;
            M2C_FIELD(var_r28, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r28, u8 *, 0xB1) | 4);
            var_r28 += 0xC0;
        } while (var_r26_3 <= 5);
        var_r30_2 = 0;
        var_r25_2 = &lbl_8025F770;
        var_r27_3 = 0x2000;
        var_r26_4 = 0;
        do {
            M2C_FIELD(var_r28, f32 *, 0x80) = (f32) M2C_FIELD(var_r25_2, f32 *, 0);
            M2C_FIELD(var_r28, f32 *, 0x84) = (f32) M2C_FIELD(var_r25_2, f32 *, 4);
            M2C_FIELD(var_r28, f32 *, 0x88) = (f32) M2C_FIELD(var_r25_2, f32 *, 8);
            M2C_FIELD(var_r28, s32 *, 0x90) = var_r26_4;
            M2C_FIELD(var_r28, s32 *, 0x94) = var_r27_3;
            sp18 = (s16) M2C_FIELD(var_r28, s32 *, 0x90);
            sp1A = (s16) M2C_FIELD(var_r28, s32 *, 0x94);
            sp1C = (s16) M2C_FIELD(var_r28, s32 *, 0x98);
            fn_80014E84((u32) (var_r28 + 0x40), (u32) &sp18, (u32) M2C_FIELD(var_r28, u8 *, 0xAC), (u32) (var_r28 + 0x80));
            M2C_FIELD(var_r28, u32 *, 0x34) = fn_80067D2C(0x2CDU, (u32) var_r28, 0U, (u32) (var_r28 + 0x40), 0x21FFU);
            var_r27_3 += 0x4000;
            M2C_FIELD(var_r28, s32 *, 0xA8) = 0x1F58;
            var_r3_2 = 1;
            if (var_r30_2 & 1) {
                var_r3_2 = -1;
            }
            temp_r0 = var_r30_2 + 0xE0;
            var_r30_2 += 1;
            M2C_FIELD(var_r3 + temp_r0, M2C_UNK *, 0) = var_r3_2;
            var_r25_2 += 0xC;
            var_r26_4 -= 0x400;
            M2C_FIELD(var_r28, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r28, u8 *, 0xB1) | 4);
            var_r28 += 0xC0;
        } while (var_r30_2 <= 3);
        M2C_FIELD(var_r28, f32 *, 0x80) = (f32) lbl_8038A7C4;
        M2C_FIELD(var_r28, f32 *, 0x84) = (f32) lbl_8038A708;
        M2C_FIELD(var_r28, f32 *, 0x88) = (f32) lbl_8038A6D8;
        M2C_FIELD(var_r28, s32 *, 0x90) = 0;
        M2C_FIELD(var_r28, s32 *, 0x94) = 0;
        M2C_FIELD(var_r28, s32 *, 0x98) = 0;
        sp10 = (s16) M2C_FIELD(var_r28, s32 *, 0x90);
        sp12 = (s16) M2C_FIELD(var_r28, s32 *, 0x94);
        sp14 = (s16) M2C_FIELD(var_r28, s32 *, 0x98);
        fn_80014E84((u32) (var_r28 + 0x40), (u32) &sp10, (u32) M2C_FIELD(var_r28, u8 *, 0xAC), (u32) (var_r28 + 0x80));
        M2C_FIELD(var_r28, u32 *, 0x34) = fn_80067D2C(0x2CEU, (u32) var_r28, 0U, (u32) (var_r28 + 0x40), 0x21FFU);
        var_r3 = 1;
        M2C_FIELD(var_r28, s32 *, 0xA8) = 0x1F5A;
        M2C_FIELD(var_r28, u8 *, 0xB1) = (u8) (M2C_FIELD(var_r28, u8 *, 0xB1) | 4);
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            M2C_FIELD(var_r28, f32 *, 0x140) = (f32) lbl_8038A6D8;
            M2C_FIELD(var_r28, f32 *, 0x144) = (f32) lbl_8038A7C8;
            M2C_FIELD(var_r28, f32 *, 0x148) = (f32) lbl_8038A6D8;
            sp8 = (s16) M2C_FIELD(var_r28, s32 *, 0x150);
            spA = (s16) M2C_FIELD(var_r28, s32 *, 0x154);
            spC = (s16) M2C_FIELD(var_r28, s32 *, 0x158);
            fn_80014E84((u32) (var_r28 + 0x100), (u32) &sp8, (u32) M2C_FIELD(var_r28, u8 *, 0x16C), (u32) (var_r28 + 0x140));
            M2C_FIELD(var_r28, u32 *, 0xF4) = fn_80067D2C(0x34U, (u32) (var_r28 + 0xC0), 0U, (u32) (var_r28 + 0x100), 0x21FFU);
            var_r3 = 1;
            M2C_FIELD(var_r28, u8 *, 0x171) = (u8) (M2C_FIELD(var_r28, u8 *, 0x171) | 4);
        }
        /* Duplicate return node #20. Try simplifying control flow for better match */
        return var_r3;
    }
    return var_r3;
}
