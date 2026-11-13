#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80336BC0;
__declspec(section ".data") extern M2C_UNK lbl_80336D00;
__declspec(section ".data") extern M2C_UNK lbl_80336E20;

u32 fn_80197458(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 sp40;
    u16 sp3E;
    u16 sp3C;
    s32 sp38;
    u8 sp36;
    M2C_UNK sp8;
    s32 *temp_r31;
    s32 temp_r22;
    s32 temp_r28;
    s32 temp_r30;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r3_5;
    s32 temp_r3_7;
    s32 temp_r4;
    s32 temp_r7;
    s32 var_r27;
    u16 temp_r0_2;
    u16 temp_r10;
    u16 temp_r11;
    u16 temp_r23_3;
    u16 temp_r24;
    u16 temp_r25;
    u16 temp_r25_2;
    u16 temp_r27;
    u16 temp_r28_2;
    u16 temp_r4_2;
    u16 temp_r6;
    u16 temp_r8;
    u16 temp_r9;
    u16 temp_r9_2;
    u32 temp_r0;
    u32 temp_r3_6;
    u8 temp_r26;
    void *temp_r10_2;
    void *temp_r11_2;
    void *temp_r23;
    void *temp_r23_2;
    void *temp_r30_2;
    u8 *temp_r3_8;

    var_r27 = 0;
    if (arg2 != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    if ((s32) arg3 >= 0) {
        goto block_4;
    }
    return 0xFEFFFFFEU;
block_4:
    if ((s32) arg0 < 0) {
        goto block_6;
    }
    if ((s32) arg0 < 0x10) {
        goto block_7;
    }
block_6:
    return 0xFEFFFFFCU;
block_7:
    temp_r30 = arg0 * 0x14;
    temp_r31 = (int *) ((u8 *)&lbl_80336BC0 + temp_r30);
    temp_r23_2 = (u8 *)&lbl_80336E20 + (*temp_r31 * 0xA040);
    M2C_FIELD(temp_r23_2, u32 *, 0x10) = fn_8014FA7C(M2C_FIELD(temp_r23_2, s32 *, 0), 0xA040);
    if ((s32) M2C_FIELD(temp_r23_2, u32 *, 0x10) == 0) {
        goto block_9;
    }
    temp_r4 = *temp_r31 * 0xA040;
    temp_r23 = (u8 *)&lbl_80336E20 + temp_r4;
    M2C_FIELD(temp_r23, u32 *, 0x10) = fn_8014FA7C(M2C_FIELD(temp_r23, s32 *, 0), temp_r4);
    return M2C_FIELD(temp_r23, u32 *, 0x10);
block_9:
    if (arg2 & 0x1FFF) {
        goto block_11;
    }
    temp_r3_6 = arg3 >> 0x1FU;
    temp_r0 = (arg3 << 0x13) - temp_r3_6;
    if ((((temp_r0 << 0xD) | (temp_r0 >> 0x13U)) + temp_r3_6) == 0) {
        goto block_12;
    }
block_11:
    var_r27 = 1;
block_12:
    temp_r28 = ((s32) arg3 / 8192) << 0xD;
    temp_r22 = (((s32) (arg3 + (arg2 + 0x1FFF)) / 8192) << 0xD) - temp_r28;
    if (!(temp_r22 & 0x1FFF)) {
        goto block_14;
    }
    return 0xFDFFFFF6U;
block_14:
    temp_r30_2 = (u8 *)&lbl_80336BC0 + temp_r30;
    temp_r3 = CARDGetStatus(*temp_r31, M2C_FIELD(temp_r30_2, s32 *, 4), &sp8);
    if (temp_r3 == 0) {
        goto block_16;
    }
    return fn_80196E04(temp_r3);
block_16:
    if (var_r27 == 0) {
        goto block_22;
    }
    temp_r3_7 = fn_8015FFD4(temp_r22);
    temp_r3_2 = fn_8015479C(temp_r31, temp_r3_7, temp_r22, temp_r28);
    if (temp_r3_2 == 0) {
        goto block_19;
    }
    fn_80160030(temp_r3_7);
    return fn_80196E04(temp_r3_2);
block_19:
    DCInvalidateRange((void *) temp_r3_7, (s32) arg2);
    fn_80160084(temp_r3_7 + arg3, (void *) arg1, (s32) arg2);
    temp_r3_3 = fn_80154B18(temp_r31, temp_r3_7, temp_r22, temp_r28);
    if (temp_r3_3 == 0) {
        goto block_21;
    }
    fn_80160030(temp_r3_7);
    return fn_80196E04(temp_r3_3);
block_21:
    fn_80160030(temp_r3_7);
    goto block_24;
block_22:
    temp_r3_4 = fn_80154B18(temp_r31, (s32) arg1, (s32) arg2, (s32) arg3);
    if (!temp_r3_4) {
        goto block_24;
    }
    return fn_80196E04(temp_r3_4);
block_24:
    temp_r7 = arg0 * 0x12;
    temp_r3_8 = (u8 *)&lbl_80336D00 + temp_r7;
    temp_r25 = (sp3C & 0xFFFFFFFC) | M2C_FIELD(temp_r3_8, u8 *, 2);
    temp_r27 = (sp3E & 0xFFFFFFFC) | M2C_FIELD(temp_r3_8, u8 *, 0xA);
    temp_r23_3 = (temp_r25 & 0xFFFFFFF3) | (M2C_FIELD(temp_r3_8, u8 *, 3) * 4);
    sp3C = temp_r25;
    temp_r28_2 = (temp_r27 & 0xFFFFFFF3) | (M2C_FIELD(temp_r3_8, u8 *, 0xB) * 4);
    sp3E = temp_r27;
    temp_r25_2 = (temp_r23_3 & 0xFFFFFFCF) | (M2C_FIELD(temp_r3_8, u8 *, 4) * 0x10);
    sp3C = temp_r23_3;
    temp_r26 = (sp36 & 0xFFFFFFFC) | *((u8 *)&lbl_80336D00 + temp_r7);
    temp_r24 = (temp_r28_2 & 0xFFFFFFCF) | (M2C_FIELD(temp_r3_8, u8 *, 0xC) * 0x10);
    sp3E = temp_r28_2;
    temp_r11 = (temp_r25_2 & 0xFFFFFF3F) | (M2C_FIELD(temp_r3_8, u8 *, 5) << 6);
    sp3C = temp_r25_2;
    temp_r10 = (temp_r24 & 0xFFFFFF3F) | (M2C_FIELD(temp_r3_8, u8 *, 0xD) << 6);
    sp3E = temp_r24;
    sp3C = temp_r11;
    sp36 = temp_r26;
    temp_r9 = (temp_r11 & 0xFFFFFCFF) | (M2C_FIELD(temp_r3_8, u8 *, 6) << 8);
    sp3E = temp_r10;
    temp_r10_2 = temp_r3_8 + 2;
    temp_r0_2 = (temp_r10 & 0xFFFFFCFF) | (M2C_FIELD(temp_r3_8, u8 *, 0xE) << 8);
    sp40 = 0;
    temp_r11_2 = temp_r3_8 + 0xA;
    sp38 = 0x40;
    sp36 = (temp_r26 & 0xFFFFFFFB) | M2C_FIELD(temp_r3_8, u8 *, 1);
    sp3C = temp_r9;
    sp3E = temp_r0_2;
    temp_r9_2 = (temp_r9 & 0xFFFFF3FF) | (M2C_FIELD(temp_r10_2, u8 *, 5) << 0xA);
    temp_r8 = (temp_r0_2 & 0xFFFFF3FF) | (M2C_FIELD(temp_r11_2, u8 *, 5) << 0xA);
    temp_r6 = (temp_r9_2 & 0xFFFFCFFF) | (M2C_FIELD(temp_r10_2, u8 *, 6) << 0xC);
    sp3C = temp_r9_2;
    temp_r4_2 = (temp_r8 & 0xFFFFCFFF) | (M2C_FIELD(temp_r11_2, u8 *, 6) << 0xC);
    sp3E = temp_r8;
    sp3C = temp_r6;
    sp3E = temp_r4_2;
    sp3C = ((M2C_FIELD(temp_r10_2, u8 *, 7) << 0xE) & ~0x3FFF) | (temp_r6 & 0x3FFF);
    sp3E = ((M2C_FIELD(temp_r11_2, u8 *, 7) << 0xE) & ~0x3FFF) | (temp_r4_2 & 0x3FFF);
    temp_r3_5 = fn_80155194((void *) *temp_r31, M2C_FIELD(temp_r30_2, s32 *, 4), (s32) &sp8);
    if (temp_r3_5 == 0) {
        goto block_26;
    }
    return fn_80196E04(temp_r3_5);
block_26:
    return arg2;
}
