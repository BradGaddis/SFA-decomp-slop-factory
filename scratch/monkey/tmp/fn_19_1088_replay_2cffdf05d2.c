#include "types.h"

void fn_19_1A0(u8 *, u8 *, u32, u32, u32, u32); /* extern */
u32 fn_19_1D14(u8 *, u8 *);                           /* extern */
void fn_19_8F20(u16, u8, u16);                   /* extern */
void fn_19_94C0(u8 *);                            /* extern */
void fn_19_94E0(u8 *);                            /* extern */
void fn_19_9500(u32);                        /* extern */
void *memcpy(void *, const void *, u32); /* extern */
int memcmp(const void *, const void *, u32); /* extern */
void DCFlushRangeNoSync(void *, u32); /* extern */
void fn_8012F134(void *, u32, u32); /* extern */
void fn_8012F190(void *, u32, u32); /* extern */
void *memset(void *, int, u32); /* extern */
__declspec(section ".data") extern u8 lbl_19_data_0;
__declspec(section ".data") extern M2C_UNK lbl_19_data_B2C0;
__declspec(section ".data") extern M2C_UNK lbl_19_rodata_70;
__declspec(section ".data") extern M2C_UNK lbl_19_rodata_78;
__declspec(section ".data") extern M2C_UNK lbl_19_text_1E88;
__declspec(section ".data") extern M2C_UNK lbl_19_text_2B54;
__declspec(section ".data") extern M2C_UNK lbl_19_text_2D68;
__declspec(section ".data") extern M2C_UNK lbl_19_text_32CC;

u32 fn_19_1088(u8 *arg0, u8 *arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 sp8;
    u8 *temp_r0_2;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_7;
    s32 temp_r10_3;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r21;
    s32 temp_r22;
    s32 temp_r23;
    s32 temp_r3_4;
    u8 *temp_r4_2;
    u8 *temp_r5;
    u8 *temp_r5_3;
    s32 temp_r5_5;
    s32 temp_r5_6;
    s32 temp_r5_7;
    s32 temp_r7_9;
    s32 temp_r8;
    s32 temp_r8_10;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r8_6;
    s32 temp_r8_7;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_r27;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7_2;
    s32 var_r8;
    s32 var_r8_2;
    s8 temp_r10;
    s8 temp_r10_2;
    s8 temp_r6;
    s8 temp_r6_2;
    u16 var_r14;
    u32 temp_r0;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r14;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r5_8;
    u32 temp_r8_9;
    u32 var_r19;
    u32 var_r19_2;
    u32 var_r25;
    u32 var_r29;
    u8 *var_r4;
    u32 var_r4_2;
    u32 var_r5_2;
    u8 *var_r7;
    u32 var_r8_3;
    u8 *temp_r28;
    u8 *temp_r3_3;
    u8 *temp_r4;
    u8 *temp_r8_8;
    u8 *temp_r9;
    u8 temp_r4_10;
    u8 temp_r4_4;
    u8 temp_r9_6;
    u8 temp_r9_7;
    u8 *temp_r4_3;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r4_9;
    u8 *temp_r5_2;
    u8 *temp_r5_4;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *temp_r7_4;
    u8 *temp_r7_5;
    u8 *temp_r7_6;
    u8 *temp_r7_7;
    u8 *temp_r7_8;
    u8 *temp_r9_2;
    u8 *temp_r9_3;
    u8 *temp_r9_4;
    u8 *temp_r9_5;

    if (((u32)arg0 & 0x1F) || ((u32)arg1 & 0x1F) || (((u32)arg0 + 0x60) & 0x1F) || (((u32)arg0 + 0xAA0) & 0x1F) || (((u32)arg1 + 0x13A4) & 3) || (((u32)arg0 + 0x29A0) & 0x1F)) {
        return 0x5E6U;
    }
    temp_r0 = arg2 & 0x40;
    sp8 = temp_r0;
    if (temp_r0 == 0) {
        fn_19_94C0(arg1);
        fn_19_94E0(arg1);
        var_r19 = 0;
        var_r14 = 0;
        do {
            if (!(var_r19 & 7) && (var_r19 >= 0x40U) && (var_r19 < 0x90U)) {
                temp_r4 = &((u8 *)&lbl_19_data_0 + 0xB274)[((u32) (var_r19 - 0x40) >> 2U) & 0x3FFFFFFE];
                fn_19_8F20(M2C_FIELD(temp_r4, u16 *, 0), (u8) M2C_FIELD(temp_r4, u16 *, 2), var_r14);
            }
            fn_19_8F20(0U, 0U, var_r14);
            var_r19 += 1;
            var_r14 += 0x72;
        } while (var_r19 < 0x106U);
    }
    temp_r14 = arg2 & 1;
    if (temp_r14 != 0) {
        memcpy(arg0 + 0x60, arg1, 0x800);
    }
    memset(arg1, 0, 0x150CU);
    if (temp_r14 != 0) {
        memcpy(arg1, arg0 + 0x60, 0x800);
    } else {
        for (var_r8 = 0; var_r8 < 0x800; var_r8 += 4) {
            arg1[var_r8 + 0] = 0x0F;
            arg1[var_r8 + 1] = 0xEF;
            arg1[var_r8 + 2] = 0xFE;
            arg1[var_r8 + 3] = 0x7D;
        }
    }
    memset(arg0 + 0x60, 0, 0x8E10U);
    var_r7 = arg1;
    var_r8_2 = 0;
    for (var_ctr_2 = 3; var_ctr_2 != 0; var_ctr_2--) {
        M2C_FIELD(var_r7, s32 *, 0x1408) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 0) & 0xF)) << 8) + 0x800));
        M2C_FIELD(var_r7, s32 *, 0x140C) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 1) & 0xF)) << 8) + 0x800));
        M2C_FIELD(var_r7, s32 *, 0x1410) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 2) & 0xF)) << 8) + 0x800));
        M2C_FIELD(var_r7, s32 *, 0x1414) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 3) & 0xF)) << 8) + 0x800));
        M2C_FIELD(var_r7, s32 *, 0x1418) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 4) & 0xF)) << 8) + 0x800));
        M2C_FIELD(var_r7, s32 *, 0x141C) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 5) & 0xF)) << 8) + 0x800));
        M2C_FIELD(var_r7, s32 *, 0x1420) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 6) & 0xF)) << 8) + 0x800));
        M2C_FIELD(var_r7, s32 *, 0x1424) = (s32) (arg1 + ((*((u8 *)&lbl_19_rodata_78 + ((var_r8_2 + 7) & 0xF)) << 8) + 0x800));
        var_r8_2 += 8;
        var_r7 += 0x20;
    }
    fn_19_1A0((u8 *)&lbl_19_data_0 + 0x9C5, &lbl_19_data_0, 0xA000, 0x4C, 0x7FFC, 0xC1F8);
    M2C_FIELD(arg0, u8 **, 0) = &lbl_19_data_0;
    temp_r9 = M2C_FIELD(arg0, u8 **, 0);
    M2C_FIELD(arg1, u8 **, 0x1404) = temp_r9;
    M2C_FIELD(arg1, s8 *, 0x1364) = 0;
    temp_r8_8 = M2C_FIELD(arg1, u8 **, 0x1404);
    M2C_FIELD(arg1, u8 **, 0x1398) = temp_r8_8;
    M2C_FIELD(arg1, s32 *, 0x13FC) = 0x8000;
    M2C_FIELD(arg1, s8 *, 0x1365) = 3;
    M2C_FIELD(arg1, u32 *, 0x1400) = 0x2000U;
    memcpy(arg1 + 0x13AC, arg1 + 0x1438, 0x10);
    M2C_FIELD(arg1, u32 *, 0x13F4) = arg2;
    var_r8_3 = 0;
    for (var_ctr_3 = 8; var_ctr_3 != 0; var_ctr_3--) {
        temp_r11 = (var_r8_3 * 8) & 0xFFFFFFE0;
        temp_r12 = (var_r8_3 * 8) & 0x18;
        temp_r9_2 = arg0 + (temp_r11 + temp_r12);
        temp_r10 = (var_r8_3 >> 3U) & 1;
        temp_r8_9 = var_r8_3 + 1;
        temp_r5 = arg0 + temp_r11 + temp_r12;
        temp_r6 = (*((u8 *)&lbl_19_rodata_70 + (var_r8_3 & 7)) * 4) & 0xFC;
        M2C_FIELD(temp_r9_2, s8 *, 0x8DA0) = temp_r10;
        temp_r5_2 = temp_r5 + 2;
        temp_r11_2 = (temp_r8_9 * 8) & 0xFFFFFFE0;
        M2C_FIELD(temp_r9_2, s8 *, 0x8DA1) = temp_r6;
        temp_r4_3 = temp_r5 + 4;
        M2C_FIELD(temp_r5_2, s8 *, 0x8DA0) = temp_r10;
        temp_r9_3 = temp_r5 + 6;
        temp_r12_2 = (temp_r8_9 * 8) & 0x18;
        M2C_FIELD(temp_r5_2, s8 *, 0x8DA1) = temp_r6;
        M2C_FIELD(temp_r4_3, s8 *, 0x8DA0) = temp_r10;
        temp_r9_4 = arg0 + (temp_r11_2 + temp_r12_2);
        M2C_FIELD(temp_r4_3, s8 *, 0x8DA1) = temp_r6;
        temp_r4_4 = *((u8 *)&lbl_19_rodata_70 + (temp_r8_9 & 7));
        temp_r5_3 = arg0 + temp_r11_2 + temp_r12_2;
        M2C_FIELD(temp_r9_3, s8 *, 0x8DA0) = temp_r10;
        temp_r10_2 = (temp_r8_9 >> 3U) & 1;
        var_r8_3 = temp_r8_9 + 1;
        M2C_FIELD(temp_r9_3, s8 *, 0x8DA1) = temp_r6;
        temp_r6_2 = (temp_r4_4 * 4) & 0xFC;
        M2C_FIELD(temp_r9_4, s8 *, 0x8DA0) = temp_r10_2;
        temp_r5_4 = temp_r5_3 + 2;
        temp_r4_5 = temp_r5_3 + 4;
        M2C_FIELD(temp_r9_4, s8 *, 0x8DA1) = temp_r6_2;
        temp_r9_5 = temp_r5_3 + 6;
        M2C_FIELD(temp_r5_4, s8 *, 0x8DA0) = temp_r10_2;
        M2C_FIELD(temp_r5_4, s8 *, 0x8DA1) = temp_r6_2;
        M2C_FIELD(temp_r4_5, s8 *, 0x8DA0) = temp_r10_2;
        M2C_FIELD(temp_r4_5, s8 *, 0x8DA1) = temp_r6_2;
        M2C_FIELD(temp_r9_5, s8 *, 0x8DA0) = temp_r10_2;
        M2C_FIELD(temp_r9_5, s8 *, 0x8DA1) = temp_r6_2;
    }
    DCFlushRangeNoSync(arg0 + 0x8DA0, 0x80);
    if (!(arg2 & 0x20)) {
        memcpy(arg1 + 0x1484, &lbl_19_data_B2C0, 0x80);
    }
    for (var_r5 = 0; var_r5 < 0x80; var_r5 += 8) {
        arg1[0x12CC + var_r5 + 0] = 0x0F;
        arg1[0x12CC + var_r5 + 1] = 0x0F;
        arg1[0x12CC + var_r5 + 2] = 0x0F;
        arg1[0x12CC + var_r5 + 3] = 0x0F;
        arg1[0x12CC + var_r5 + 4] = 0x0F;
        arg1[0x12CC + var_r5 + 5] = 0x0F;
        arg1[0x12CC + var_r5 + 6] = 0x0F;
        arg1[0x12CC + var_r5 + 7] = 0x0F;
    }
    M2C_FIELD(arg1, s8 *, 0x12A0) = 0x20;
    var_r4 = arg0;
    M2C_FIELD(arg1, s8 *, 0x12A1) = 0x20;
    M2C_FIELD(arg1, s8 *, 0x12A2) = 0x20;
    M2C_FIELD(arg1, s8 *, 0x12A3) = 0x20;
    M2C_FIELD(arg1, s8 *, 0x12A4) = 0x20;
    M2C_FIELD(arg1, s8 *, 0x12A5) = 0x20;
    M2C_FIELD(arg1, s8 *, 0x12A6) = 0x20;
    M2C_FIELD(arg1, s8 *, 0x12A7) = 0x20;
    for (var_ctr_5 = 0xF; var_ctr_5 != 0; var_ctr_5--) {
        M2C_FIELD(var_r4, s32 *, 0xAA0) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xAA4) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xAC0) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xAC4) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xAE0) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xAE4) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xB00) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xB04) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xB20) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xB24) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xB40) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xB44) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xB60) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xB64) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xB80) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xB84) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xBA0) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xBA4) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xBC0) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xBC4) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xBE0) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xBE4) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xC00) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xC04) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xC20) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xC24) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xC40) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xC44) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xC60) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xC64) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        M2C_FIELD(var_r4, s32 *, 0xC80) = (s32) M2C_FIELD(arg1, s32 *, 0x13AC);
        M2C_FIELD(var_r4, s32 *, 0xC84) = (s32) M2C_FIELD(arg1, s32 *, 0x13B0);
        var_r4 += 0x200;
    }
    M2C_FIELD(arg1, s8 *, 0x13A4) = 0;
    M2C_FIELD(arg1, s8 *, 0x13A5) = 1;
    M2C_FIELD(arg1, s8 *, 0x13A6) = 2;
    M2C_FIELD(arg1, s8 *, 0x13A7) = 3;
    M2C_FIELD(arg1, s8 *, 0x13A8) = 4;
    M2C_FIELD(arg1, s8 *, 0x13A9) = 5;
    M2C_FIELD(arg1, s8 *, 0x13AA) = 6;
    M2C_FIELD(arg1, s8 *, 0x13AB) = 7;
    memset((u8 *)M2C_FIELD(arg0, u32 *, 0xC), 0, M2C_FIELD(arg0, u32 *, 8));
    var_r19_2 = 0U;
    var_r25 = 0;
    M2C_FIELD(arg1, u8 **, 0x139C) = &M2C_FIELD(arg1, u8 **, 0x1398)[M2C_FIELD(arg1, s32 *, 0x13FC)];
loop_41:
    temp_r0_3 = M2C_FIELD(arg1, u32 *, 0x1400);
    if (var_r19_2 < temp_r0_3) {
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 8);
        var_r4_2 = 0x100;
        temp_r28 = &M2C_FIELD(arg1, u8 **, 0x139C)[var_r19_2];
        if (temp_r3_2 <= 0x100000U) {
            var_r4_2 = temp_r3_2 >> 0xCU;
        }
        temp_r22 = (var_r25 << 5) & 0x800;
        temp_r23 = (var_r25 >> 4U) & 0x18;
        var_r29 = 0;
        temp_r21 = (var_r25 << 5) & 0x7E0;
        var_r27 = 0;
        do {
            if (var_r29 & 1) {
                temp_r0_4 = var_r29 >> 1U;
                var_r6 = (temp_r28[7 - temp_r0_4] & ~0xFF00) | ((temp_r28[0xF - temp_r0_4] << 8) & 0xFF00);
            } else {
                temp_r3_3 = &temp_r28[var_r29 >> 1U];
                var_r6 = (M2C_FIELD(temp_r3_3, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(temp_r3_3, u8 *, 8) << 8) & 0xFF00);
            }
            var_r5_2 = 0x8080;
            var_r7_2 = 0;
            temp_r8_10 = temp_r21 + (temp_r22 + temp_r23 + ((var_r25 * 8) & 0x1F000)) + (var_r27 << 0xC);
            for (var_ctr_6 = 4; var_ctr_6 != 0; var_ctr_6--) {
            temp_r9_6 = var_r6 & var_r5_2;
            temp_r0_5 = temp_r9_6 & 0xFF00;
            temp_r5_8 = var_r5_2 >> 1U;
            temp_r9_7 = var_r6 & temp_r5_8;
            temp_r4_10 = temp_r9_7;
            temp_r0_6 = temp_r9_7 & 0xFF00;
            *((u8 *) temp_r8_10 + (M2C_FIELD(arg0, u32 *, 0xC) + var_r7_2)) = ((temp_r9_6 & 0xFF00) ? 2 : 0) | ((temp_r9_6 & 0xFF) ? 1 : 0);
            temp_r7_9 = var_r7_2 + 1;
            temp_r3_4 = -(s32) temp_r4_10;
            temp_r0_7 = (s32) (-temp_r0_6 | temp_r0_6) >> 0x1F;
            var_r5_2 = temp_r5_8 >> 1U;
            temp_r10_3 = M2C_FIELD(arg0, u32 *, 0xC) + temp_r7_9;
            var_r7_2 = temp_r7_9 + 1;
            *((u8 *) temp_r8_10 + temp_r10_3) = ((temp_r4_10 & 0xFF00) ? 2 : 0) | ((temp_r4_10 & 0xFF) ? 1 : 0);
            }
            fn_8012F190((u8 *)(temp_r23 + (((((var_r25 >> 9U) & 0x1F) + var_r27) << 0xC) + temp_r22 + temp_r21 + M2C_FIELD(arg0, u32 *, 0xC))), 0x20U, var_r5_2);
            var_r29 += 1;
            var_r27 += var_r4_2 >> 3U;
        } while (var_r29 < 8U);
        var_r25 += 1;
        var_r19_2 += 0x10;
        goto loop_41;
    }
    M2C_FIELD(arg1, s16 *, 0x1366) = (s16) ((temp_r0_3 >> 0xAU) - 1);
    DCFlushRangeNoSync((u8 *)M2C_FIELD(arg0, u32 *, 0xC), M2C_FIELD(arg0, u32 *, 8));
    M2C_FIELD(arg1, s16 *, 0x13BE) = -0x1DBE;
    M2C_FIELD(arg1, s16 *, 0x13C0) = -0x2A00;
    M2C_FIELD(arg1, s16 *, 0x13C2) = -0x2800;
    M2C_FIELD(arg1, M2C_UNK **, 0x13DC) = &lbl_19_text_1E88;
    memcpy(arg1 + 0x11E0, (u8 *)&lbl_19_data_0 + 0xA000, 0x20);
    memcpy(arg1 + 0x1120, (u8 *)&lbl_19_data_0 + 0xA020, 0x20);
    memcpy(arg1 + 0x1140, (u8 *)&lbl_19_data_0 + 0xA040, 0xA0);
    memcpy(arg1 + 0x1200, (u8 *)&lbl_19_data_0 + 0xA1D0, 0x20);
    memcpy(arg1 + 0x1220, (u8 *)&lbl_19_data_0 + 0xA1F0, 0x60);
    M2C_FIELD(arg1, u8 **, 0x1280) = arg1;
    M2C_FIELD(arg1, u8 **, 0x1284) = arg1 - 0x2000;
    M2C_FIELD(arg1, u8 **, 0x1288) = arg1 - 0x4000;
    M2C_FIELD(arg1, u8 **, 0x128C) = arg1 - 0x6000;
    M2C_FIELD(arg1, u8 **, 0x1290) = (u8 *) (M2C_FIELD(arg1, u8 **, 0x1398) - 0x8000);
    M2C_FIELD(arg1, u8 **, 0x1294) = (u8 *) (M2C_FIELD(arg1, u8 **, 0x1398) - 0x8000);
    M2C_FIELD(arg1, M2C_UNK **, 0x1298) = &M2C_FIELD(&M2C_FIELD(arg1, u8 **, 0x1398)[M2C_FIELD(arg1, s32 *, 0x13FC)], M2C_UNK *, 0xFFFF0000);
    M2C_FIELD(arg1, M2C_UNK **, 0x129C) = &M2C_FIELD(&M2C_FIELD(arg1, u8 **, 0x1398)[M2C_FIELD(arg1, s32 *, 0x13FC)], M2C_UNK *, 0xFFFF0000);
    M2C_FIELD(arg1, u32 *, 0x13A0) = arg4;
    if (arg4 != 0U) {
        M2C_FIELD(arg1, u8 **, 0x128C) = (u8 *)(arg4 - 0x6000);
        M2C_FIELD(arg1, M2C_UNK **, 0x11EC) = &lbl_19_text_2D68;
        M2C_FIELD(arg1, M2C_UNK **, 0x120C) = &lbl_19_text_2B54;
        M2C_FIELD(arg1, s8 *, 0x1368) = (s8) (3 & -((arg2 >> 4U) & 1));
    }
    if ((u8) *M2C_FIELD(arg1, u8 **, 0x1404) == 1) {
        memcpy(arg1 + 0x11C0, (u8 *)&lbl_19_data_0 + 0xA0E0, 0x20);
        M2C_FIELD(arg1, u8 **, 0x1290) = (u8 *) (M2C_FIELD(arg1, u32 *, 0x13A0) - 0x6000);
        M2C_FIELD(arg1, u8 **, 0x1294) = (u8 *) (M2C_FIELD(arg1, u32 *, 0x13A0) - 0x6000);
        M2C_FIELD(arg1, M2C_UNK **, 0x1298) = (M2C_UNK *) (M2C_FIELD(arg1, u32 *, 0x13A0) - 0x6000);
        M2C_FIELD(arg1, u32 **, 0x129C) = (u32 *) (M2C_FIELD(arg0, u32 **, 4) + 0xFFFF2000);
        M2C_FIELD(arg1, M2C_UNK **, 0x11F0) = &lbl_19_text_2D68;
        M2C_FIELD(arg1, M2C_UNK **, 0x11F4) = &lbl_19_text_2D68;
        M2C_FIELD(arg1, M2C_UNK **, 0x11F8) = &lbl_19_text_2D68;
        M2C_FIELD(arg1, M2C_UNK **, 0x13DC) = &lbl_19_text_32CC;
        M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0xEBD) = 0x42;
        M2C_FIELD(arg1, s8 *, 0x136B) = 0x47;
        M2C_FIELD(arg1, s8 *, 0x12B2) = 0x47;
        M2C_FIELD(arg1, s8 *, 0x12B3) = 0x80;
        if (memcmp(M2C_FIELD(arg1, u8 **, 0x1404) + 0x10, (u8 *)&lbl_19_data_0 + 0xB2B0, 4) == 0) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x1A0) = 0xFF;
        } else {
            M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x1A0) = 0x7F;
        }
        if (memcmp(M2C_FIELD(arg1, u8 **, 0x1404) + 0x10, (u8 *)&lbl_19_data_0 + 0xB2B8, 4) == 0) {
            memcpy((u8 *)M2C_FIELD(arg0, u32 **, 4) + 0xB13, (u8 *)&lbl_19_data_0 + 0xB29C, 0x12);
        }
        goto block_52;
    }
    temp_r3 = fn_19_1D14(arg0, arg1);
    if (temp_r3 != 0U) {
        return temp_r3;
    }
block_52:
    M2C_FIELD(arg1, s8 *, 0x13E2) = 0;
    M2C_FIELD(arg1, s8 *, 0x13E3) = 0;
    M2C_FIELD(arg1, s8 *, 0x13E4) = 0;
    M2C_FIELD(arg1, s8 *, 0x13E5) = 0xFF;
    M2C_FIELD(arg1, s8 *, 0x13EA) = 4;
    M2C_FIELD(arg1, s8 *, 0x13F2) = 0;
    M2C_FIELD(arg1, s8 *, 0x13F1) = 0x40;
    M2C_FIELD(arg1, s8 *, 0x13EE) = 0;
    M2C_FIELD(arg1, s8 *, 0x13F3) = 0;
    M2C_FIELD(arg1, s16 *, 0x13C4) = 0x7FFF;
    M2C_FIELD(arg1, s8 *, 0x13C8) = 0xFF;
    M2C_FIELD(arg1, s8 *, 0x1393) = 0;
    M2C_FIELD(arg1, s8 *, 0x1394) = 0;
    M2C_FIELD(arg1, s32 *, 0x12C0) = 0;
    M2C_FIELD(arg1, s8 *, 0x12C9) = 0x27;
    M2C_FIELD(arg1, s8 *, 0x12BC) = 0x27;
    M2C_FIELD(arg1, s8 *, 0x136D) = 0;
    M2C_FIELD(arg1, s8 *, 0x136C) = 0x78;
    M2C_FIELD(arg1, s16 *, 0x13E0) = 0x804C;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    fn_8012F134(arg0, 0x8E70U, 0x78U);
    if (sp8 == 0) {
        fn_19_94C0((u8 *)M2C_FIELD(arg1, M2C_UNK **, 0x1298) + 0xC000);
        fn_19_94E0((u8 *)M2C_FIELD(arg1, M2C_UNK **, 0x129C) + 0xE000);
        fn_19_9500(3);
    }
    M2C_FIELD(arg1, s32 *, 0x1508) = OSGetTick();
    return 0U;
}
