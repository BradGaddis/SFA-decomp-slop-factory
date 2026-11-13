#include "types.h"

M2C_UNK memcpy(s32, void *, M2C_UNK);               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_6_data_5DC;
extern M2C_UNK lbl_8021D06C;
extern M2C_UNK lbl_802995E0;
extern M2C_UNK lbl_8029E460;

void fn_6_CC68(u8 *arg0) {
    M2C_UNK *var_r3;
    M2C_UNK *var_r3_2;
    M2C_UNK *var_r4;
    M2C_UNK *var_r5;
    s32 temp_r0_9;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r27;
    s8 temp_r3_5;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *var_r26;

    fn_80177900(0x80000001U);
    memcpy((int) arg0 + 0x2DC, &lbl_802995E0 + 0x44, (int) 0xF0);
    var_r5 = &lbl_8029E460;
    var_r3 = &lbl_6_data_5DC;
    var_r4 = &lbl_8029E460;
    var_ctr = 2;
    do {
        temp_r0 = M2C_FIELD(var_r3, u8 *, 2);
        if (temp_r0 != 0) {
            M2C_FIELD(var_r4, u8 *, 0xBA) = temp_r0;
        }
        temp_r0_2 = M2C_FIELD(var_r3, u8 *, 0xE);
        temp_r4 = (unsigned char *) (var_r4 + 1);
        temp_r3 = (unsigned char *) (var_r3 + 0xC);
        if (temp_r0_2 != 0) {
            M2C_FIELD(temp_r4, u8 *, 0xBA) = temp_r0_2;
        }
        temp_r0_3 = M2C_FIELD(temp_r3, u8 *, 0xE);
        temp_r4_2 = temp_r4 + 1;
        temp_r3_2 = temp_r3 + 0xC;
        if (temp_r0_3 != 0) {
            M2C_FIELD(temp_r4_2, u8 *, 0xBA) = temp_r0_3;
        }
        temp_r0_4 = M2C_FIELD(temp_r3_2, u8 *, 0xE);
        temp_r4_3 = temp_r4_2 + 1;
        if (temp_r0_4 != 0) {
            M2C_FIELD(temp_r4_3, u8 *, 0xBA) = temp_r0_4;
        }
        var_r3 = (int *) (temp_r3_2 + 0xC + 0xC);
        var_r4 = (int *) (temp_r4_3 + 1);
        var_ctr -= 1;
    } while (var_ctr != 0);
    var_r3_2 = &lbl_8021D06C;
    var_ctr_2 = 4;
    do {
        temp_r0_5 = M2C_FIELD(var_r3_2, u8 *, 5);
        if (temp_r0_5 != 0) {
            M2C_FIELD(var_r5, u8 *, 0xAA) = temp_r0_5;
        }
        temp_r0_6 = M2C_FIELD(var_r3_2, u8 *, 0xC);
        temp_r5 = (unsigned char *) (var_r5 + 1);
        temp_r3_3 = (unsigned char *) (var_r3_2 + 7);
        if (temp_r0_6 != 0) {
            M2C_FIELD(temp_r5, u8 *, 0xAA) = temp_r0_6;
        }
        temp_r0_7 = M2C_FIELD(temp_r3_3, u8 *, 0xC);
        temp_r5_2 = temp_r5 + 1;
        temp_r3_4 = temp_r3_3 + 7;
        if (temp_r0_7 != 0) {
            M2C_FIELD(temp_r5_2, u8 *, 0xAA) = temp_r0_7;
        }
        temp_r0_8 = M2C_FIELD(temp_r3_4, u8 *, 0xC);
        temp_r5_3 = temp_r5_2 + 1;
        if (temp_r0_8 != 0) {
            M2C_FIELD(temp_r5_3, u8 *, 0xAA) = temp_r0_8;
        }
        var_r3_2 = (int *) (temp_r3_4 + 7 + 7);
        var_r5 = (int *) (temp_r5_3 + 1);
        var_ctr_2 -= 1;
    } while (var_ctr_2 != 0);
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0) == 0) {
        M2C_FIELD(arg0, s32 *, 0x2DC) = 0;
        M2C_FIELD(arg0, s8 *, 0x2FD) = -2;
        M2C_FIELD(arg0, s8 *, 0x2FE) = -2;
        M2C_FIELD(arg0, s32 *, 0x2E4) = 0;
        M2C_FIELD(arg0, s8 *, 0x2EE) = 0;
        M2C_FIELD(arg0, s32 *, 0x2E0) = 8;
        M2C_FIELD(arg0, s8 *, 0x2EC) = 0;
        M2C_FIELD(arg0, s8 *, 0x2ED) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 0x13) = 0;
        M2C_FIELD(arg0, s32 *, 0x318) = 0;
        M2C_FIELD(arg0, s8 *, 0x339) = -2;
        M2C_FIELD(arg0, s8 *, 0x33A) = -2;
        M2C_FIELD(arg0, s32 *, 0x320) = 0;
        M2C_FIELD(arg0, s8 *, 0x32A) = 0;
        M2C_FIELD(arg0, s32 *, 0x31C) = 8;
        M2C_FIELD(arg0, s8 *, 0x328) = 1;
        M2C_FIELD(arg0, s8 *, 0x329) = 1;
        M2C_FIELD(&lbl_802995E0, s8 *, 0x14) = 0;
        M2C_FIELD(arg0, s32 *, 0x354) = 0;
        M2C_FIELD(arg0, s8 *, 0x375) = -2;
        M2C_FIELD(arg0, s8 *, 0x376) = -2;
        M2C_FIELD(arg0, s32 *, 0x35C) = 0;
        M2C_FIELD(arg0, s8 *, 0x366) = 0;
        M2C_FIELD(arg0, s32 *, 0x358) = 8;
        M2C_FIELD(arg0, s8 *, 0x364) = 2;
        M2C_FIELD(arg0, s8 *, 0x365) = 2;
        M2C_FIELD(&lbl_802995E0, s8 *, 0x15) = 0;
        M2C_FIELD(arg0, s32 *, 0x390) = 0;
        M2C_FIELD(arg0, s8 *, 0x3B1) = -2;
        M2C_FIELD(arg0, s8 *, 0x3B2) = -2;
        M2C_FIELD(arg0, s32 *, 0x398) = 0;
        M2C_FIELD(arg0, s8 *, 0x3A2) = 0;
        M2C_FIELD(arg0, s32 *, 0x394) = 8;
        M2C_FIELD(arg0, s8 *, 0x3A0) = 3;
        M2C_FIELD(arg0, s8 *, 0x3A1) = 3;
        M2C_FIELD(&lbl_802995E0, s8 *, 0x16) = 0;
    } else {
        var_r27 = 0;
        var_r26 = arg0 + 0x2DC;
        do {
            temp_r3_5 = fn_8001C7CC((s32) (var_r26 + 0x2A));
            M2C_FIELD(var_r26, s8 *, 0x21) = temp_r3_5;
            var_r27 += 1;
            M2C_FIELD(var_r26, s8 *, 0x22) = temp_r3_5;
            M2C_FIELD(var_r26, s32 *, 8) = 0;
            M2C_FIELD(var_r26, s8 *, 0x12) = 0;
            M2C_FIELD(var_r26, s32 *, 0) = 1;
            var_r26 += 0x3C;
        } while (var_r27 < 4);
        temp_r0_9 = M2C_FIELD(arg0, s32 *, 0xAC);
        if (temp_r0_9 != 2) {
            if (temp_r0_9 < 2) {

            }
        } else {
            M2C_FIELD(arg0, s32 *, 0x2DC) = 0;
            M2C_FIELD(arg0, s32 *, 0x318) = 0;
            M2C_FIELD(arg0, s32 *, 0x354) = 0;
            M2C_FIELD(arg0, s32 *, 0x390) = 0;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x98) = 0;
    M2C_FIELD(arg0, s32 *, 0xA4) = -1;
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 0) == 0) {
        M2C_FIELD(&lbl_802995E0, s8 *, 0xD) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xE) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xF) = 9;
        M2C_FIELD(&lbl_802995E0, s8 *, 8) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 9) = 0;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xB) = 1;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xC) = 1;
        M2C_FIELD(&lbl_802995E0, s8 *, 0xA) = 1;
    }
}
