#include "types.h"

extern u8 fn_8_508D0();                         /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

void fn_8_39FCC(u8 *arg0, u8 *arg1) {
    f32 temp_f1;
    u32 temp_r31;
    f32 temp_f1_2;
    u32 temp_r7;
    u8 temp_r3;
    u8 temp_r3_3;
    u8 temp_ret;
    u8 temp_ret_2;
    u8 **temp_r3_2;
    u8 **temp_r3_4;
    u8 **temp_r4_2;
    u8 *temp_r25;
    u8 *temp_r29;
    u8 *temp_r30;
    u8 *temp_r30_2;
    u8 *temp_r3_5;
    u8 *temp_r4;
    u8 *temp_r4_3;
    u8 *phi_r30;
    u8 *phi_r29;
    u8 *phi_r30_2;
    f32 phi_f1;
    s32 phi_r6;
    u8 *phi_r30_3;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    temp_r31 = (unsigned int)(arg0 + 4);
    temp_r30 = M2C_FIELD(arg0, u8 **, 8);
    phi_r30 = temp_r30;
    phi_r30_2 = temp_r30;
    phi_r30_3 = temp_r30;
loop_40:
    if ((u32)(phi_r30) != (u32)(temp_r31)) {
        temp_r29 = M2C_FIELD(phi_r30, u8 **, 8);
        temp_ret = fn_8_508D0(temp_r29, M2C_FIELD(arg1, s32 *, 0));
        temp_r3 = temp_ret;
        phi_f1 = (*( f32 *)(u8 *)&(temp_ret));
        if (temp_r3 != 0) {
            M2C_FIELD(M2C_FIELD(temp_r29, u8 **, 8), M2C_UNK (*)(u8 *, M2C_UNK), 8)(temp_r29, -1);
            temp_r3_2 = M2C_FIELD(arg1, u8 ***, 4);
            phi_f1 = M2C_FIELD(*temp_r3_2, f32 (*)(u8 **, u8 *), 0x10)(temp_r3_2, temp_r29);
        }
        if (temp_r3 != 0) {
            phi_r29 = M2C_FIELD(phi_r30, u8 **, 4);
loop_9:
            if ((u32)(phi_r29) != (u32)(temp_r31)) {
                temp_r25 = M2C_FIELD(phi_r29, u8 **, 8);
                temp_ret_2 = fn_8_508D0(temp_r25, M2C_FIELD(arg1, s32 *, 0));
                temp_f1 = (*( f32 *)(u8 *)&(temp_ret_2));
                temp_r3_3 = temp_ret_2;
                phi_f1 = temp_f1;
                phi_f1 = temp_f1;
                if (temp_r3_3 != 0) {
                    M2C_FIELD(M2C_FIELD(temp_r25, u8 **, 8), M2C_UNK (*)(u8 *, M2C_UNK), 8)(temp_r25, -1);
                    temp_r3_4 = M2C_FIELD(arg1, u8 ***, 4);
                    temp_f1_2 = M2C_FIELD(*temp_r3_4, f32 (*)(u8 **, u8 *), 0x10)(temp_r3_4, temp_r25);
                    phi_f1 = temp_f1_2;
                    phi_f1 = temp_f1_2;
                }
                if (temp_r3_3 != 0) {
                    phi_r29 = M2C_FIELD(phi_r29, u8 **, 4);
                    goto loop_9;
                }
            }
            if (phi_r30 == phi_r29) {

            } else {
                temp_r4 = M2C_FIELD(phi_r29, u8 **, 0);
                M2C_FIELD(M2C_FIELD(phi_r30, u8 **, 0), u8 ***, 4) = (u8 **) M2C_FIELD(temp_r4, u8 ***, 4);
                *M2C_FIELD(temp_r4, u8 ***, 4) = M2C_FIELD(phi_r30, u8 **, 0);
loop_37:
                if (phi_r30_2 != phi_r29) {
                    phi_r30_2 = M2C_FIELD(phi_r30_2, u8 **, 4);
                    if (phi_r30_2 != 0) {
                        temp_r3_5 = phi_r30_2 - 0x10;
                        if ((s32) temp_r3_5 & 0xF) {
                            __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1));
                            phi_f1 = (*( f32 *)(u8 *)&__m2c_bw1);
                        } else if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                            __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1));
                            phi_f1 = (*( f32 *)(u8 *)&__m2c_bw2);
                        } else if (((u32)(phi_r30_2) < (u32) lbl_8_bss_10) || ((u32)(phi_r30_2) >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                            __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1));
                            phi_f1 = (*( f32 *)(u8 *)&__m2c_bw3);
                        } else {
                            temp_r4_2 = M2C_FIELD(temp_r3_5, u8 ***, 4);
                            if (temp_r4_2 != 0) {
                                *temp_r4_2 = M2C_FIELD(temp_r3_5, u8 **, 0);
                            }
                            temp_r4_3 = M2C_FIELD(temp_r3_5, u8 **, 0);
                            if (temp_r4_3 != 0) {
                                M2C_FIELD(temp_r4_3, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_5, u8 ***, 4);
                            }
                            if ((u8 *) lbl_8_bss_2C == temp_r3_5) {
                                lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_5, u8 **, 0));
                            }
                            temp_r7 = M2C_FIELD(temp_r3_5, u32 *, 8);
                            phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                            if (temp_r7 >= (u32) lbl_8_bss_34) {
                                phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                            }
                            if ((u8 *) lbl_8_bss_18 == (u8 *) (temp_r3_5 + phi_r6)) {
                                lbl_8_bss_18 = (unsigned int)(temp_r3_5);
                                lbl_8_bss_1C += phi_r6;
                            } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                                if ((u8 *) lbl_8_bss_28 != 0) {
                                    M2C_FIELD(lbl_8_bss_28, u8 **, 4) = temp_r3_5;
                                }
                                M2C_FIELD(temp_r3_5, u8 ***, 4) = 0;
                                M2C_FIELD(temp_r3_5, u8 **, 0) = (u8 *) lbl_8_bss_28;
                                lbl_8_bss_28 = temp_r3_5;
                            } else {
                                M2C_FIELD(temp_r3_5, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7 * 4));
                                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_5, u32 *, 8) * 4)) = (unsigned char)(temp_r3_5);
                            }
                        }
                    }
                    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) - 1);
                    goto loop_37;
                }
            }
            phi_r30_3 = phi_r29;
            if ((u32)(phi_r29) != (u32)(temp_r31)) {
                goto block_39;
            }
        } else {
block_39:
            temp_r30_2 = M2C_FIELD(phi_r30_3, u8 **, 4);
            phi_r30 = temp_r30_2;
            phi_r30_2 = temp_r30_2;
            phi_r30_3 = temp_r30_2;
            goto loop_40;
        }
    }
}
