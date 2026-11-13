#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern void *lbl_80385190;
extern s32 lbl_80385AE8;
extern u32 lbl_80385B14;
extern const f32 lbl_80388178;
extern const f32 lbl_8038817C;
extern const f32 lbl_803881A8;
extern f32 lbl_803881AC;
extern f32 lbl_803881B8;
extern const f32 lbl_803881BC;

void fn_80077F1C(u32 arg0) {
    M2C_UNK sp90;
    M2C_UNK sp60;
    M2C_UNK sp30;
    f32 sp2C;
    f32 sp28;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f4;
    void *temp_r3_2;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f1;
    f32 var_f31;
    s32 temp_r29;
    s32 temp_r30_2;
    s32 temp_r0;
    u16 *temp_r4_2;
    u32 temp_ret;
    u8 temp_r3;
    u8 temp_r3_4;
    u8 temp_r4;
    u8 temp_r4_4;
    u8 temp_r4_5;
    u8 *temp_r30;
    f32 temp_f6;
    void *temp_r3_3;
    void *temp_r3_5;
    u8 *temp_r4_3;
    void *temp_r6;
    u8 *var_r30;

    __typeof__(fn_80070B80(((s32)0))) __m2c_bw1;
    __typeof__(fn_80177900(1U)) __m2c_bw2;
    __typeof__(fn_80092F1C((s32) M2C_FIELD((var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), (s32) (s8) M2C_FIELD(arg0, u8 *, 0x365), arg0 + 0x2A4, ((s32)0))) __m2c_bw3;
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 4)) {
        temp_r3 = M2C_FIELD(arg0, u8 *, 0x1FE);
        if (((s8) temp_r3 != 0) && ((s8) temp_r3 != 0x15) && ((s8) temp_r3 != 0x17)) {
            fn_80019BE0();
            fn_80019A1C(1, (s32) (u32) (u64) fn_80019A1C(0, ((s32)0), ((s32)0), ((s32)0), ((s32)0)), ((s32)0), ((s32)0), ((s32)0));
            temp_r30 = M2C_FIELD(arg0, void **, 0x104);
            if (temp_r30 != NULL) {
                sp8 = M2C_FIELD(temp_r30, f32 *, 0x40) * lbl_803881A8;
                spC = M2C_FIELD(temp_r30, f32 *, 0x44) * lbl_803881A8;
                sp14 = lbl_803881A8;
                sp10 = M2C_FIELD(temp_r30, f32 *, 0x48) * lbl_803881A8;
                fn_80019C50(&sp8);
                sp18 = M2C_FIELD(temp_r30, f32 *, 0x68) * lbl_803881A8;
                sp1C = M2C_FIELD(temp_r30, f32 *, 0x6C) * lbl_803881A8;
                sp20 = M2C_FIELD(temp_r30, f32 *, 0x70) * lbl_803881A8;
                sp24 = M2C_FIELD(temp_r30, f32 *, 0x74) * lbl_803881A8;
                sp28 = M2C_FIELD(temp_r30, f32 *, 0x78) * lbl_803881A8;
                sp2C = M2C_FIELD(temp_r30, f32 *, 0x7C) * lbl_803881A8;
                fn_80019808(NULL, temp_r30 + 0x50, &sp18);
                fn_80019898();
                if (fn_8003FC38() <= 1) {
                    temp_f4 = M2C_FIELD(temp_r30, f32 *, 0x80);
                    temp_f2 = M2C_FIELD(temp_r30, f32 *, 0x84);
                    temp_f3 = M2C_FIELD(temp_r30, f32 *, 0x88);
                    temp_f6 = M2C_FIELD(temp_r30, f32 *, 0x8C);
                    temp_f7 = M2C_FIELD(temp_r30, f32 *, 0x90);
                    temp_f8 = M2C_FIELD(temp_r30, f32 *, 0x94);
                    if ((temp_f8 + (temp_f7 + (temp_f6 + (temp_f3 + (temp_f2 + temp_f4))))) > lbl_80388178) {
                        sp18 = temp_f4 * lbl_803881A8;
                        sp1C = temp_f2 * lbl_803881A8;
                        sp20 = temp_f3 * lbl_803881A8;
                        sp24 = temp_f6 * lbl_803881A8;
                        sp28 = temp_f7 * lbl_803881A8;
                        sp2C = temp_f8 * lbl_803881A8;
                        fn_80019808((void *)1, temp_r30 + 0x5C, &sp18);
                        fn_80019898();
                    } else {
                        fn_80019898();
                    }
                }
            }
            fn_80070C78(arg0 + 0x13C, ((s32)0), ((s32)0));
            __m2c_bw1 = (fn_80070B80(((s32)0)));
            var_f31 = (*( f32 *)(void *)&__m2c_bw1);
            if ((lbl_80388178 != M2C_FIELD(arg0, f32 *, 0x254)) && ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0) && !(lbl_80385AE8 & 1)) {
                var_f31 *= lbl_803881B8;
            }
            if (M2C_FIELD(arg0, f32 *, 0x268) > lbl_80388178) {
                var_f31 *= -((lbl_803881BC * M2C_FIELD(arg0, f32 *, 0x26C)) - lbl_803881A8);
            }
            temp_r4 = M2C_FIELD(arg0, u8 *, 0x1FB);
            if ((s32) temp_r4 == 5) {
                temp_r3_2 = M2C_FIELD(arg0, void **, 0x104);
                if (temp_r3_2 != NULL) {
                    var_f31 *= M2C_FIELD(temp_r3_2, f32 *, 0x218);
                }
            }
            if ((s8) M2C_FIELD(arg0, u8 *, 0x3A6) != 0) {
                var_f31 *= M2C_FIELD(arg0, f32 *, 0x3A8);
            }
            if (var_f31 > lbl_8038817C) {
                temp_r4_2 = (unsigned short *) ((u8 *)&lbl_8022BB20 + 0x350 + ((s8) temp_r4 * 0x10));
                fn_8017B510(*temp_r4_2 + 0x10000000, *(temp_r4_2 + ((M2C_FIELD(arg0, u8 *, 0x1FA) * 2) & 6)) + 0x10000000);
                temp_r4_3 = (u8 *)&lbl_8022BB20 + 0x350 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 0x10);
                fn_8017B510(M2C_FIELD(temp_r4_3, u16 *, 8) + 0x10000000, *(temp_r4_3 + 8 + ((M2C_FIELD(arg0, u8 *, 0x1FA) * 2) & 6)) + 0x10000000);
                var_r30 = (u8 *)&lbl_8022BB20 + 0x2F0;
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                    var_r30 = (u8 *)&lbl_8022BB20 + 0x308;
                }
                temp_r4_4 = M2C_FIELD(arg0, u8 *, 0x1FA);
                if (((u32) lbl_80385B14 == (u32) (s8) temp_r4_4) || ((s16) M2C_FIELD(lbl_80385190, s16 *, 0xBA) == (s8) temp_r4_4)) {
                    if (((u32) lbl_80385B14 != (u32) (s8) temp_r4_4) || (lbl_80388178 != M2C_FIELD(arg0, f32 *, 0x250))) {
                        fn_80077D3C(arg0, var_f31);
                    }
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) == 0) && ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0)) {
                        temp_r3_3 = M2C_FIELD(arg0, void **, 0x104);
                        if ((temp_r3_3 != NULL) && (M2C_FIELD(temp_r3_3, f32 *, 0x1AC) > lbl_8038817C)) {
                            fn_8016106C((s32) M2C_FIELD((var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), 3);
                            temp_r6 = var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4);
                            fn_80092F1C((s32) M2C_FIELD(temp_r6, s16 *, 2), (s32) (s8) M2C_FIELD(arg0, u8 *, 0x365), (s32) (M2C_FIELD(arg0, u8 **, 0x104) + 0x1B0), (s32) temp_r6);
                            fn_8016106C((s32) M2C_FIELD((var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), 1);
                        }
                    }
                    fn_80177900(1U);
                    temp_r3_4 = M2C_FIELD(arg0, u8 *, 0x364);
                    if ((s8) temp_r3_4 >= 0) {
                        fn_80092F1C((s32) *(var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), (s32) (s8) temp_r3_4, arg0 + 0x2A4, ((s32)0));
                    } else {
                        fn_80093180((u32) *(var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), M2C_FIELD(arg0, u32 *, 0x32C), arg0 + 0x2A4, lbl_803881AC * var_f31);
                    }
                    __m2c_bw2 = (fn_80177900(1U));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                } else {
                    fn_8016106C((s32) M2C_FIELD((var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), 1);
                    __m2c_bw3 = (fn_80092F1C((s32) M2C_FIELD((var_r30 + ((s8) M2C_FIELD(arg0, u8 *, 0x1FB) * 4)), s16 *, 2), (s32) (s8) M2C_FIELD(arg0, u8 *, 0x365), arg0 + 0x2A4, ((s32)0)));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                }
                temp_r4_5 = M2C_FIELD(arg0, u8 *, 0x1FA);
                if (((u32) lbl_80385B14 != (u32) (s8) temp_r4_5) || ((s8) M2C_FIELD(arg0, u8 *, 0x3A2) == 0) || (var_f1 = lbl_80388178, ((var_f1 == M2C_FIELD(arg0, f32 *, 0x250)) == 0))) {
                    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((s8) !temp_r4_5) && ((u16) M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) == 0)) {
                        temp_r3_5 = M2C_FIELD(arg0, void **, 0x104);
                        if (temp_r3_5 != NULL) {
                            temp_f30 = M2C_FIELD(temp_r3_5, f32 *, 0x1AC);
                            if ((temp_f30 > lbl_8038817C) && (temp_r3_5 != NULL) && (temp_f30 > lbl_80388178)) {
                                temp_r30_2 = M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)), s16 *, 2);
                                if ((temp_r30_2 != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x215) == 0)) {
                                    fn_800134B4(var_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                                    fn_8016106C((s32) temp_r30_2, 3);
                                    fn_80016D70((s32) temp_r30_2, (s32) &sp60, ((s32)0));
                                    fn_8016106C((s32) temp_r30_2, 1);
                                }
                            }
                        }
                    }
                    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1FA) & 3;
                    temp_r29 = *((u8 *)&lbl_8022BB20 + (((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24) + (((u32) ((temp_r0 - lbl_80385B14) | (lbl_80385B14 - temp_r0)) >> 0x1EU) & 2)));
                    if ((temp_r29 != 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x215) == 0)) {
                        fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        fn_80016D70((s32) temp_r29, (s32) &sp30, ((s32)0));
                    }
                }
                if ((s8) M2C_FIELD(arg0, u8 *, 0x217) != 0) {
                    fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    fn_80016D70(0x5AA, (s32) &sp90, ((s32)0));
                }
            }
            /* add `extern f32 fn_800198B8(s32);` at file scope if retail shows a bare `bl` with no conversion */
            temp_ret = fn_800198B8(((s32)0), ((s32)0), ((s32)0));
            fn_800198B8(temp_ret, (s32) (u32) (u64) temp_ret, ((s32)0));
            fn_80019B90();
            fn_80077AF4(arg0);
        }
    }
}
