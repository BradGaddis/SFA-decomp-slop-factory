#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_800C25B8();                      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_bss_2E4;
__declspec(section ".data") extern u8 lbl_12_data_D68[];
extern s32 lbl_80385AFC;

void fn_12_1F604(void *arg0) {
    s16 temp_r0;
    s16 temp_r4;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r27_4;
    s32 temp_r28;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 var_r25;
    s32 var_r25_2;
    s32 var_r25_3;
    s32 var_r26;
    s32 var_r26_2;
    s32 var_r27;
    s32 var_r27_2;
    s32 var_r27_3;
    s32 var_r27_4;
    s32 var_r27_5;
    void *temp_r25;
    void *temp_r25_2;
    void *temp_r25_3;
    void *temp_r25_4;

    temp_r0 = M2C_FIELD(arg0, s16 *, 0x174);
    temp_r4 = M2C_FIELD(arg0, s16 *, 0x176);
    if (temp_r0 != temp_r4) {
        if ((u32) temp_r0 <= 0xCU) {
            switch (temp_r0) {
            case 1:
                if ((s8) M2C_FIELD(&lbl_12_bss_2E4, u8 *, 0) == 0) {
                    var_r27 = 0;
                    var_r26 = 0;
loop_6:
                    if (var_r27 < (s8) M2C_FIELD(&lbl_12_data_D68, u8 *, 0x140)) {
                        fn_800C25B8(*(M2C_FIELD(&lbl_12_data_D68, u8 ***, 0x128) + var_r26));
                        M2C_FIELD(&lbl_12_bss_2E4, u8 *, 0) = 1U;
                        var_r26 += 2;
                        var_r27 += 1;
                        goto loop_6;
                    }
                } else {
                    temp_r28 = (s8) M2C_FIELD(&lbl_12_data_D68, u8 *, 0x148) - (s8) M2C_FIELD(&lbl_12_data_D68, u8 *, 0x140);
                    if (temp_r28 > 0) {
                        temp_r4_2 = ((s32) (temp_r28 * fn_80015AFC(0)) >> 8) + (s8) M2C_FIELD(&lbl_12_data_D68, u8 *, 0x140);
                        fn_800C25B8(*(M2C_FIELD(&lbl_12_data_D68, u8 ***, 0x128) + (temp_r4_2 * 2)), temp_r4_2);
                    }
                }
                break;
            case 6:
                if (temp_r4 < 6) {
                    if ((s8) M2C_FIELD(&lbl_12_bss_2E4, u8 *, 3) == 0) {
                        var_r27_2 = 0;
                        var_r26_2 = 0;
loop_14:
                        if (var_r27_2 < (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x140), u8 *, 3)) {
                            fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 0xC) + var_r26_2));
                            M2C_FIELD(&lbl_12_bss_2E4, u8 *, 3) = 1U;
                            var_r26_2 += 2;
                            var_r27_2 += 1;
                            goto loop_14;
                        }
                    } else {
                        temp_r25 = (u8 *)&lbl_12_data_D68 + 0x140;
                        temp_r27 = (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x148), u8 *, 3) - (s8) M2C_FIELD(temp_r25, u8 *, 3);
                        if (temp_r27 > 0) {
                            temp_r4_3 = ((s32) (temp_r27 * fn_80015AFC(0)) >> 8) + (s8) M2C_FIELD(temp_r25, u8 *, 3);
                            fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 0xC) + (temp_r4_3 * 2)), temp_r4_3);
                        }
                    }
                }
                break;
            case 12:
                if ((s8) M2C_FIELD(&lbl_12_bss_2E4, u8 *, 5) == 0) {
                    var_r27_3 = 0;
                    var_r25 = 0;
loop_21:
                    if (var_r27_3 < (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x140), u8 *, 5)) {
                        fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 0x14) + var_r25));
                        M2C_FIELD(&lbl_12_bss_2E4, u8 *, 5) = 1U;
                        var_r25 += 2;
                        var_r27_3 += 1;
                        goto loop_21;
                    }
                } else {
                    temp_r25_2 = (u8 *)&lbl_12_data_D68 + 0x140;
                    temp_r27_2 = (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x148), u8 *, 5) - (s8) M2C_FIELD(temp_r25_2, u8 *, 5);
                    if (temp_r27_2 > 0) {
                        temp_r4_4 = ((s32) (temp_r27_2 * fn_80015AFC(0)) >> 8) + (s8) M2C_FIELD(temp_r25_2, u8 *, 5);
                        fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 0x14) + (temp_r4_4 * 2)), temp_r4_4);
                    }
                }
                break;
            case 3:
                if (temp_r4 != 4) {
                    if ((s8) M2C_FIELD(&lbl_12_bss_2E4, u8 *, 1) == 0) {
                        var_r27_4 = 0;
                        var_r25_2 = 0;
loop_29:
                        if (var_r27_4 < (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x140), u8 *, 1)) {
                            fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 4) + var_r25_2));
                            M2C_FIELD(&lbl_12_bss_2E4, u8 *, 1) = 1U;
                            var_r25_2 += 2;
                            var_r27_4 += 1;
                            goto loop_29;
                        }
                    } else {
                        temp_r25_3 = (u8 *)&lbl_12_data_D68 + 0x140;
                        temp_r27_3 = (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x148), u8 *, 1) - (s8) M2C_FIELD(temp_r25_3, u8 *, 1);
                        if (temp_r27_3 > 0) {
                            temp_r4_5 = ((s32) (temp_r27_3 * fn_80015AFC(0)) >> 8) + (s8) M2C_FIELD(temp_r25_3, u8 *, 1);
                            fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 4) + (temp_r4_5 * 2)), temp_r4_5);
                        }
                    }
                }
                break;
            case 7:
                if (temp_r4 != 8) {
                    if ((s8) M2C_FIELD(&lbl_12_bss_2E4, u8 *, 4) == 0) {
                        var_r27_5 = 0;
                        var_r25_3 = 0;
loop_37:
                        if (var_r27_5 < (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x140), u8 *, 4)) {
                            fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 0x10) + var_r25_3));
                            M2C_FIELD(&lbl_12_bss_2E4, u8 *, 4) = 1U;
                            var_r25_3 += 2;
                            var_r27_5 += 1;
                            goto loop_37;
                        }
                    } else {
                        temp_r25_4 = (u8 *)&lbl_12_data_D68 + 0x140;
                        temp_r27_4 = (s8) M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x148), u8 *, 4) - (s8) M2C_FIELD(temp_r25_4, u8 *, 4);
                        if (temp_r27_4 > 0) {
                            temp_r4_6 = ((s32) (temp_r27_4 * fn_80015AFC(0)) >> 8) + (s8) M2C_FIELD(temp_r25_4, u8 *, 4);
                            fn_800C25B8(*(M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x128), u8 ***, 0x10) + (temp_r4_6 * 2)), temp_r4_6);
                        }
                    }
                }
                break;
            }
        }
    }
    temp_r4_7 = M2C_FIELD(arg0, s32 *, 0x18C);
    if (temp_r4_7 <= 0) {
        if ((s32) M2C_FIELD(arg0, s32 *, 0x194) > 0xB400) {
            fn_800C25B8(0x5CE);
        }
        M2C_FIELD(arg0, s32 *, 0x18C) = 0x25800;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x18C) = (s32) (temp_r4_7 - lbl_80385AFC);
}
