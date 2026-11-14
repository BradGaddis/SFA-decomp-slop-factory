#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_6_C108();     /* extern */
extern u64 fn_6_C1B8(); /* extern */
__declspec(section ".data") extern s32 lbl_6_data_B68;
__declspec(section ".data") extern s32 lbl_6_data_B7C;
__declspec(section ".data") extern f32 lbl_6_rodata_790;
__declspec(section ".data") extern f32 lbl_6_rodata_794;
__declspec(section ".data") extern f32 lbl_6_rodata_798;
__declspec(section ".data") extern f32 lbl_6_rodata_79C;
__declspec(section ".data") extern f32 lbl_6_rodata_7A0;
__declspec(section ".data") extern f32 lbl_6_rodata_7A4;
__declspec(section ".data") extern f32 lbl_6_rodata_7A8;
__declspec(section ".data") extern f32 lbl_6_rodata_874;
__declspec(section ".data") extern f32 lbl_6_rodata_87C;
__declspec(section ".data") extern f32 lbl_6_rodata_880;
__declspec(section ".data") extern f32 lbl_6_rodata_884;
__declspec(section ".data") extern f32 lbl_6_rodata_8E4;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_8F8;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_900;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_908;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_940;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_948;
__declspec(section ".data") extern f32 lbl_6_rodata_950;
__declspec(section ".data") extern f32 lbl_6_rodata_954;
__declspec(section ".data") extern f32 lbl_6_rodata_958;
__declspec(section ".data") extern f32 lbl_6_rodata_95C;
__declspec(section ".data") extern f32 lbl_6_rodata_960;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_964;
__declspec(section ".data") extern M2C_UNK lbl_6_rodata_968;

void fn_6_F480(void *arg0) {
    f32 temp_f30;
    f32 temp_f31;
    f32 var_f1;
    f32 var_f1_2;
    s32 *var_r25;
    s32 *var_r29_2;
    s32 temp_r0_2;
    s32 temp_r25;
    s32 temp_r26;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r26;
    s32 var_r27;
    s32 var_r29;
    u8 temp_r0;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    f32 __m2c_bw8;
    M2C_FIELD((M2C_FIELD(M2C_FIELD(arg0, void **, 0x1D4), s32 *, 0x10) + (M2C_FIELD(arg0, s32 *, 0x98) * 0x10)), s8 *, 8) = 1;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x88) == 1) {
        fn_801775E4();
        fn_8017703C(lbl_6_rodata_790, lbl_6_rodata_790, lbl_6_rodata_794, lbl_6_rodata_798, lbl_6_rodata_790, lbl_6_rodata_79C);
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_80180218(0x2000U, lbl_6_rodata_7A0, lbl_6_rodata_7A4, lbl_6_rodata_7A8));
        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) fn_6_C1B8(0, 9, 0x280, &lbl_6_rodata_940));
        fn_6_C108(0x1B, 0x17B, &lbl_6_rodata_948);
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x50);
        if ((s32) temp_r0 < 0x48) {
            if ((s32) temp_r0 < 0x46) {

            } else {
                fn_6_C1B8(0xCD, 0x36, 0xF0, &lbl_6_rodata_8F8);
                temp_r3 = fn_8001CC7C();
                temp_r26 = ((s32) ~((temp_r3 - 0x14) | (0x14 - temp_r3)) >> 0x1F) + 2;
                if ((s32) (temp_r26 + fn_8001CC7C()) > 8) {
                    var_r29 = 8;
                } else {
                    var_r29 = temp_r26 + fn_8001CC7C();
                }
                if ((s32) (temp_r26 + fn_8001CC7C()) > 8) {
                    temp_r25 = (s32) lbl_6_rodata_950;
                    __m2c_bw1 = ((s32) lbl_6_rodata_950);
                    fn_800A1160(0x10020084U, (u32) temp_r25, (u32) (s32) lbl_6_rodata_954, M2C_FIELD(arg0, f32 *, 0xB4), (*( f32 *)(void *)&__m2c_bw1));
                    fn_800A1160(0x10020085U, (u32) temp_r25, (u32) (s32) lbl_6_rodata_958, M2C_FIELD(arg0, f32 *, 0xB4));
                }
                temp_f30 = lbl_6_rodata_87C;
                var_r26 = 0;
                temp_f31 = lbl_6_rodata_95C;
                temp_r28 = (s32) lbl_6_rodata_874;
                temp_r27 = (s32) lbl_6_rodata_8E4;
loop_25:
                if (var_r26 < var_r29) {
                    if ((s32) M2C_FIELD(arg0, u8 *, 0x2FF) == (s32) (var_r26 + (s8) M2C_FIELD(arg0, u8 *, 0x13E))) {
                        fn_800A0FF0(0x10020083U, (u32) temp_r28, (u32) (s32) ((((f32) var_r26 * lbl_6_rodata_87C) + lbl_6_rodata_95C) - lbl_6_rodata_960), 0x10020000U, M2C_FIELD(arg0, f32 *, 0xB4), lbl_6_rodata_880, lbl_6_rodata_79C);
                    }
                    fn_800A719C(temp_r28, (s32) (((f32) var_r26 * temp_f30) + temp_f31));
                    if (fn_8001CC7C() == 0x14) {
                        temp_r0_2 = var_r26 + (s8) M2C_FIELD(arg0, u8 *, 0x13E);
                        if (temp_r0_2 == fn_8001CC7C()) {
                            __m2c_bw2 = (fn_8001C924(-2U));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw2);
                        } else {
                            __m2c_bw3 = (fn_8001C924((u32) temp_r0_2));
                            var_f1 = (*( f32 *)(void *)&__m2c_bw3);
                        }
                        fn_800A6CF4((u32) temp_r27, var_f1);
                    } else {
                        if ((s32) (var_r26 + (s8) M2C_FIELD(arg0, u8 *, 0x13E)) == fn_8001CC7C()) {
                            __m2c_bw4 = (fn_8001C924(-1U));
                            var_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
                        } else {
                            temp_r3_2 = var_r26 + (s8) M2C_FIELD(arg0, u8 *, 0x13E);
                            if (temp_r3_2 == (s32) (fn_8001CC7C() + 1)) {
                                __m2c_bw5 = (fn_8001C924(-2U));
                                var_f1_2 = (*( f32 *)(void *)&__m2c_bw5);
                            } else {
                                __m2c_bw6 = (fn_8001C924((u32) temp_r3_2));
                                var_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
                            }
                        }
                        fn_800A6CF4((u32) temp_r27, var_f1_2);
                    }
                    var_r26 += 1;
                    goto loop_25;
                }
                if ((fn_8001CC7C() >= 0x14) || ((s32) M2C_FIELD(arg0, u8 *, 0x2FF) != fn_8001CC7C())) {
                    var_r29_2 = &lbl_6_data_B7C;
                    temp_r30 = fn_8001CAB4((s32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD));
                    var_r25 = &lbl_6_data_B68;
                    var_r27 = 0;
                    do {
                        fn_800A719C(*var_r25, *var_r29_2);
                        __m2c_bw7 = (fn_8001C644((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), (4 - var_r27) & ~-((var_r27 == 0) & 1)));
                        fn_800A6738((*( f32 *)(void *)&__m2c_bw7));
                        var_r27 += 1;
                        var_r25 += 4;
                        var_r29_2 += 4;
                    } while (var_r27 < 4);
                    fn_800A719C(M2C_FIELD(&lbl_6_data_B68, s32 *, 0x10), M2C_FIELD(&lbl_6_data_B7C, s32 *, 0x10));
                    __m2c_bw8 = (fn_8001C51C((u32) (s8) M2C_FIELD(arg0, u8 *, 0x2FD), -1U));
                    fn_800A6738((*( f32 *)(void *)&__m2c_bw8));
                    if ((s8) M2C_FIELD(temp_r30, u8 *, 0x14) == 0) {
                        fn_6_C1B8(0xCD, 0x62, 0x190, &lbl_6_rodata_900);
                    } else {
                        fn_6_C1B8(0xCD, 0x5F, 0x190, &lbl_6_rodata_908);
                        fn_800A719C(0xCD, 0x80);
                        if ((u16) M2C_FIELD(temp_r30, u16 *, 0x62) != 0) {
                            fn_800A7134((s32) &lbl_6_rodata_79C);
                        } else {
                            fn_800A7134((s32) &lbl_6_rodata_79C, (s32) &lbl_6_rodata_884);
                        }
                        fn_800A7134((s32) &lbl_6_rodata_79C, (s32) (u32) (u64) fn_800A6CF4(0x190U));
                    }
                }
            }
        }
        if ((s32) M2C_FIELD(arg0, u8 *, 0x50) != 0x47) {

        } else {
            fn_800A03A4(M2C_FIELD(arg0, u32 *, 0x4C), (u32) &lbl_6_rodata_964, (u32) &lbl_6_rodata_968, 2 - (s8) M2C_FIELD(arg0, u8 *, 0x15D), M2C_FIELD(arg0, f32 *, 0xB4));
        }
        fn_80177604();
    }
}
