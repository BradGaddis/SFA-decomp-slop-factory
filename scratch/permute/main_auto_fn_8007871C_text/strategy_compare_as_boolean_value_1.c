#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802BF8E0;
extern s8 lbl_80385EB0;
extern const f32 lbl_803881A8;

void fn_8007871C(u32 arg0) {
    f32 sp24;
    M2C_UNK sp14;
    M2C_UNK sp8;
    f32 temp_f1;
    f32 var_f1;
    s16 *var_r8;
    s16 temp_r0;
    s32 temp_ret;
    s32 var_ctr;
    u32 temp_r30;
    u8 temp_r3;
    u8 *var_r7;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    u8 *sp2C;
    u8 *sp28;
    __typeof__(fn_80016560(3U, 0U, -0x80U)) __m2c_bw3;
    __typeof__(fn_80014E84(arg0 + 0x40, arg0 + 0x154, 4U, (u32) &sp24)) __m2c_bw4;
    __typeof__(fn_80084434(arg0, fn_80022BF0(arg0 + 0x13C, arg0, lbl_803881A8))) __m2c_bw5;
    __typeof__(fn_8008C92C((u32) &sp8, temp_r30 + 0x68, temp_r30 + 0x50, temp_r30 + 0x40, arg0, 1U, 0U, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0))) __m2c_bw6;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4)) {
        __m2c_bw3 = (fn_80016560(3U, 0U, -0x80U));
        __m2c_bw2 = (fn_8007FE88(arg0, (*( f32 *)(void *)&__m2c_bw3), ((s32)0), ((s32)0), ((s32)0)));
        __m2c_bw1 = (fn_80084DE4(arg0, (*( f32 *)(void *)&__m2c_bw2), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        var_f1 = (*( f32 *)(void *)&__m2c_bw1);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FE) != 0) {
            fn_80013454(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(arg0, f32 *, 0x80) = sp24;
            M2C_FIELD(arg0, f32 *, 0x84) = (float)(u32) (sp28);
            M2C_FIELD(arg0, f32 *, 0x88) = (float)(u32) (sp2C);
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) M2C_FIELD(arg0, s16 *, 0x154);
            M2C_FIELD(arg0, s32 *, 0x94) = (s32) M2C_FIELD(arg0, s16 *, 0x156);
            M2C_FIELD(arg0, s32 *, 0x98) = (s32) M2C_FIELD(arg0, s16 *, 0x158);
            __m2c_bw4 = (fn_80014E84(arg0 + 0x40, arg0 + 0x154, 4U, (u32) &sp24));
            var_f1 = (*( f32 *)(void *)&__m2c_bw4);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
                __m2c_bw5 = (fn_80084434(arg0, fn_80022BF0(arg0 + 0x13C, arg0, lbl_803881A8)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw5);
            }
        } else {
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
        }
        temp_r30 = M2C_FIELD(arg0, u32 *, 0x104);
        if (temp_r30 != 0U) {
            fn_80013454(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_ret = fn_8003FC38();
            temp_f1 = (*( f32 *)(void *)&(temp_ret));
            if (temp_ret <= 1) {
                __m2c_bw6 = (fn_8008C92C((u32) &sp8, temp_r30 + 0x68, temp_r30 + 0x50, temp_r30 + 0x40, arg0, 1U, 0U, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                fn_8008C92C((u32) &sp8, temp_r30 + 0x80, temp_r30 + 0x5C, (u32) &sp14, arg0, 1U, 1U, (*( f32 *)(void *)&__m2c_bw6), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            } else {
                fn_8008C92C((u32) &sp8, temp_r30 + 0x68, temp_r30 + 0x50, temp_r30 + 0x40, arg0, 1U, -1U, temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
        }
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FE);
        if (((s8) temp_r3 != 0) && ((s8) temp_r3 != 0x15) && ((s8) temp_r3 != 0x17)) {
            fn_80077634(arg0);
        }
        fn_80077328(arg0);
        M2C_FIELD(arg0, u8 *, 0x13A) = (u8) M2C_FIELD(((u8 *)&lbl_802A2E54 + (s8) M2C_FIELD(arg0, u8 *, 0x1FA)), u8 *, 0x10);
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) == 0) {
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0) = (s16) M2C_FIELD(arg0, s16 *, 0x21A);
            var_r7 = (unsigned char *) (arg0 + 0x20);
            var_r8 = (short *) ((u8 *)&lbl_802BF8E0 + 0x20);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 2) = (s16) M2C_FIELD(arg0, s16 *, 0x21C);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 4) = (s16) M2C_FIELD(arg0, s16 *, 0x21E);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 6) = (s16) M2C_FIELD(arg0, s16 *, 0x220);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 8) = (s16) M2C_FIELD(arg0, s16 *, 0x222);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0xA) = (s16) M2C_FIELD(arg0, s16 *, 0x224);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0xC) = (s16) M2C_FIELD(arg0, s16 *, 0x226);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0xE) = (s16) M2C_FIELD(arg0, s16 *, 0x228);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x10) = (s16) M2C_FIELD(arg0, s16 *, 0x22A);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x12) = (s16) M2C_FIELD(arg0, s16 *, 0x22C);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x14) = (s16) M2C_FIELD(arg0, s16 *, 0x22E);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x16) = (s16) M2C_FIELD(arg0, s16 *, 0x230);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x18) = (s16) M2C_FIELD(arg0, s16 *, 0x232);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x1A) = (s16) M2C_FIELD(arg0, s16 *, 0x234);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x1C) = (s16) M2C_FIELD(arg0, s16 *, 0x236);
            M2C_FIELD(&lbl_802BF8E0, s16 *, 0x1E) = (s16) M2C_FIELD(arg0, s16 *, 0x238);
            var_ctr = 0x11 - 0x10;
            if ((0x10 < 0x11) != 0) {
                do {
                    temp_r0 = M2C_FIELD(var_r7, s16 *, 0x21A);
                    var_r7 += 2;
                    *var_r8 = temp_r0;
                    var_r8 += 2;
                    var_ctr -= 1;
                } while (var_ctr != 0);
            }
            M2C_FIELD(&lbl_802BF8E0, u8 *, 0x22) = (u8) M2C_FIELD(arg0, u8 *, 0xE7);
            M2C_FIELD(&lbl_802BF8E0, u8 *, 0x23) = (u8) M2C_FIELD(arg0, u8 *, 0xE8);
            M2C_FIELD(&lbl_802BF8E0, u8 *, 0x24) = (u8) M2C_FIELD(arg0, u8 *, 0xE9);
            lbl_80385EB0 = 1;
        }
        fn_80016388(3U, 0U, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    }
}
