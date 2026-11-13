#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memcpy();               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021A090;
__declspec(section ".data") extern M2C_UNK lbl_8036A4F0;
__declspec(section ".data") extern M2C_UNK lbl_8036A530;
__declspec(section ".data") extern s32 lbl_8036C114;
__declspec(section ".data") extern s32 lbl_8036C118;
__declspec(section ".data") extern s32 lbl_8036C11C;
__declspec(section ".data") extern s32 lbl_8036C120;
__declspec(section ".data") extern s32 lbl_8036C124;
__declspec(section ".data") extern s32 lbl_8036C128;

void fn_801B2768(u32 arg0) {
    M2C_UNK sp48;
    M2C_UNK sp8;
    M2C_UNK *temp_r26;
    M2C_UNK *var_r22;
    M2C_UNK *var_r24;
    M2C_UNK *var_r9;
    s32 var_ctr;
    s32 var_ctr_2;
    s8 temp_r0;
    s8 temp_r0_2;
    s8 temp_r10;
    s8 temp_r10_2;
    s8 temp_r18;
    s8 temp_r20;
    s8 temp_r27;
    s8 temp_r3;
    s8 temp_r3_2;
    s8 temp_r4;
    s8 temp_r4_2;
    s8 temp_r5;
    s8 temp_r5_2;
    s8 temp_r6;
    s8 temp_r6_2;
    s8 temp_r7;
    s8 temp_r7_2;
    s8 temp_r8;
    s8 temp_r8_2;
    s8 temp_r9;
    s8 var_r10;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u8 temp_r0_3;
    u8 temp_r17;
    u8 temp_r21;
    u8 temp_r3_3;
    u8 *var_r23;
    u8 *var_r25;

    var_r10 = 0;
    if (0 < 0x40) {
        var_r9 = &sp48;
        var_ctr = 4;
        do {
            M2C_FIELD(var_r9, s8 *, 0) = var_r10;
            M2C_FIELD(var_r9, s8 *, 1) = (s8) (var_r10 + 1);
            M2C_FIELD(var_r9, s8 *, 2) = (s8) (var_r10 + 2);
            temp_r8 = var_r10 + 9;
            temp_r7 = var_r10 + 0xA;
            M2C_FIELD(var_r9, s8 *, 3) = (s8) (var_r10 + 3);
            temp_r6 = var_r10 + 0xB;
            M2C_FIELD(var_r9, s8 *, 4) = (s8) (var_r10 + 4);
            temp_r5 = var_r10 + 0xC;
            M2C_FIELD(var_r9, s8 *, 5) = (s8) (var_r10 + 5);
            temp_r4 = var_r10 + 0xD;
            M2C_FIELD(var_r9, s8 *, 6) = (s8) (var_r10 + 6);
            temp_r3 = var_r10 + 0xE;
            M2C_FIELD(var_r9, s8 *, 7) = (s8) (var_r10 + 7);
            temp_r0 = var_r10 + 0xF;
            temp_r10 = var_r10 + 8;
            M2C_FIELD(var_r9, s8 *, 8) = temp_r10;
            var_r10 = temp_r10 + 8;
            M2C_FIELD(var_r9, s8 *, 9) = temp_r8;
            M2C_FIELD(var_r9, s8 *, 0xA) = temp_r7;
            M2C_FIELD(var_r9, s8 *, 0xB) = temp_r6;
            M2C_FIELD(var_r9, s8 *, 0xC) = temp_r5;
            M2C_FIELD(var_r9, s8 *, 0xD) = temp_r4;
            M2C_FIELD(var_r9, s8 *, 0xE) = temp_r3;
            M2C_FIELD(var_r9, s8 *, 0xF) = temp_r0;
            var_r9 += 0x10;
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
    fn_801B0628((u32) &sp48, (u32) &sp8, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    if (0 < 0x40) {
        var_r22 = &sp8;
        var_r24 = &lbl_8036A530;
        temp_r26 = var_r22;
        var_r25 = (u8 *)&lbl_8021A090 + 0x20;
        var_r23 = (u8 *)&lbl_8021A090 + 0x60;
        var_ctr_2 = 8;
        do {
            temp_r10_2 = (s8) M2C_FIELD(var_r22, u8 *, 1);
            temp_r9 = (s8) M2C_FIELD(var_r25, u8 *, 2);
            temp_r8_2 = (s8) M2C_FIELD(var_r22, u8 *, 2);
            temp_r7_2 = (s8) M2C_FIELD(var_r25, u8 *, 3);
            temp_r6_2 = (s8) M2C_FIELD(var_r22, u8 *, 3);
            temp_r5_2 = (s8) M2C_FIELD(var_r25, u8 *, 4);
            temp_r4_2 = (s8) M2C_FIELD(var_r22, u8 *, 4);
            temp_r3_2 = (s8) M2C_FIELD(var_r25, u8 *, 5);
            temp_r0_2 = (s8) M2C_FIELD(var_r22, u8 *, 5);
            temp_r18 = (s8) M2C_FIELD(var_r25, u8 *, 6);
            M2C_FIELD(var_r24, u8 *, 0) = (u8) *(temp_r26 + (s8) M2C_FIELD(var_r25, u8 *, 0));
            temp_r20 = (s8) M2C_FIELD(var_r25, u8 *, 7);
            temp_r27 = (s8) M2C_FIELD(var_r22, u8 *, 6);
            temp_r17 = *(temp_r26 + (s8) M2C_FIELD(var_r25, u8 *, 1));
            temp_r21 = M2C_FIELD(var_r22, u8 *, 7);
            var_r25 += 8;
            *((u8 *)&lbl_8036A4F0 + (s8) M2C_FIELD(var_r22, u8 *, 0)) = M2C_FIELD(var_r23, u8 *, 0);
            var_r22 += 8;
            M2C_FIELD(var_r24, u8 *, 1) = temp_r17;
            *((u8 *)&lbl_8036A4F0 + temp_r10_2) = M2C_FIELD(var_r23, u8 *, 1);
            M2C_FIELD(var_r24, u8 *, 2) = (u8) *(temp_r26 + temp_r9);
            *((u8 *)&lbl_8036A4F0 + temp_r8_2) = M2C_FIELD(var_r23, u8 *, 2);
            M2C_FIELD(var_r24, u8 *, 3) = (u8) *(temp_r26 + temp_r7_2);
            *((u8 *)&lbl_8036A4F0 + temp_r6_2) = M2C_FIELD(var_r23, u8 *, 3);
            M2C_FIELD(var_r24, u8 *, 4) = (u8) *(temp_r26 + temp_r5_2);
            *((u8 *)&lbl_8036A4F0 + temp_r4_2) = M2C_FIELD(var_r23, u8 *, 4);
            M2C_FIELD(var_r24, u8 *, 5) = (u8) *(temp_r26 + temp_r3_2);
            *((u8 *)&lbl_8036A4F0 + temp_r0_2) = M2C_FIELD(var_r23, u8 *, 5);
            temp_r3_3 = M2C_FIELD(var_r23, u8 *, 6);
            temp_r0_3 = M2C_FIELD(var_r23, u8 *, 7);
            var_r23 += 8;
            *((u8 *)&lbl_8036A4F0 + temp_r27) = temp_r3_3;
            M2C_FIELD(var_r24, u8 *, 6) = (u8) *(temp_r26 + temp_r18);
            M2C_FIELD(var_r24, u8 *, 7) = (u8) *(temp_r26 + temp_r20);
            var_r24 += 8;
            *((u8 *)&lbl_8036A4F0 + (s8) temp_r21) = temp_r0_3;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
    }
    temp_r3_4 = arg0 + 0x1120;
    if (temp_r3_4 != 0) {
        fn_801DF4C0(temp_r3_4, (u32) &lbl_8036A530, 0x10U, M2C_ERROR(/* Read from unset register $r6 */));
    }
    temp_r3_5 = arg0 + 0x1100;
    if (temp_r3_5 != 0) {
        fn_801DF4C0(temp_r3_5, (u32) &lbl_8021A090, 8U, M2C_ERROR(/* Read from unset register $r6 */));
    }
    memcpy(arg0 + 0x1260, (u8 *)&lbl_8021A090 + 0xA0, 0x20);
    M2C_FIELD(arg0, s32 *, 0x1280) = (s32) (lbl_8036C114 - 0x10);
    M2C_FIELD(arg0, s32 *, 0x1284) = 0x15;
    M2C_FIELD(arg0, s32 *, 0x1288) = (s32) (lbl_8036C118 - 0x20);
    M2C_FIELD(arg0, s32 *, 0x128C) = 0x13;
    M2C_FIELD(arg0, s32 *, 0x1290) = (s32) (lbl_8036C11C - 0x20);
    M2C_FIELD(arg0, s32 *, 0x1294) = 0x12;
    M2C_FIELD(arg0, s32 *, 0x1298) = (s32) (lbl_8036C120 - 0x20);
    M2C_FIELD(arg0, s32 *, 0x129C) = 0x11;
    M2C_FIELD(arg0, s32 *, 0x12A0) = (s32) (lbl_8036C124 - 0x20);
    M2C_FIELD(arg0, s32 *, 0x12A4) = 0x10;
    M2C_FIELD(arg0, s32 *, 0x12A8) = (s32) (lbl_8036C128 - 0x20);
    M2C_FIELD(arg0, s32 *, 0x12AC) = 0xF;
}
