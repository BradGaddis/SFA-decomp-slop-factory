#include "types.h"

extern s32 fn_80135E18();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802163E0;
__declspec(section ".data") extern M2C_UNK lbl_80328460;
__declspec(section ".data") extern M2C_UNK lbl_8032A640;
__declspec(section ".data") extern M2C_UNK lbl_80332640;
extern volatile s32 lbl_80386B28;
extern volatile s32 lbl_80386B30;
extern const f32 lbl_8038B030;
extern const f32 lbl_8038B034;
extern const f32 lbl_8038B04C;

    extern M2C_UNK fn_8018F080;
u32 fn_8018E990(u32 arg0) {
    f32 sp8;
    M2C_UNK *var_r27;
    M2C_UNK *var_r28;
    M2C_UNK *var_r5;
    M2C_UNK *var_r6;
    f32 temp_f2;
    f32 var_f1;
    f32 var_f1_2;
    s32 temp_r0_2;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r5_4;
    s32 var_ctr;
    s32 var_r26;
    s32 var_r4;
    void *temp_r0;
    void *temp_r3_2;
    void *temp_r3_4;
    void *temp_r4_2;
    u8 *temp_r5;
    u8 *temp_r6;
    u8 *var_r29;
    u8 *var_r30;

    u8 *spC;
    var_r5 = &lbl_80332640;
    if ((s32) lbl_80386B28 == 1) {
        goto block_9;
    }
    if ((s32) lbl_80386B28 >= 1) {
        goto block_4;
    }
    if ((s32) lbl_80386B28 >= 0) {
        goto block_6;
    }
    goto block_13;
block_4:
    if ((s32) lbl_80386B28 >= 3) {
        goto block_13;
    }
    goto block_11;
block_6:
    temp_r3 = DVDGetDriveStatus();
    if (!(temp_r3 == 0)) {
        return 0U;
    }
        goto block_13;
        }
        if (temp_r3 == 1) {
        goto block_13;
        }
        fn_8018DC98(-1U, 1U);
        lbl_80386B28 = 1;
        return 0U;
        block_9:
        if (DVDGetDriveStatus() != 1) {
        goto block_13;
        }
        lbl_80386B28 = 2;
        goto block_13;
        block_11:
        if (DVDGetDriveStatus() != 0) {
        goto block_13;
        }
        fn_8018DC98(-1U, 0U);
        lbl_80386B28 = 0;
        block_13:
        var_r27 = &lbl_80328460;
        var_r6 = &lbl_80328460;
        var_ctr = 4;
        var_r4 = 0;
        loop_14:
        if ((s32) M2C_FIELD(var_r5, s32 *, 8) <= 0) {
        goto block_21;
        }
        M2C_FIELD(var_r5, f32 *, 0) = (f32) (((f32) arg0 * M2C_FIELD(var_r5, f32 *, 4)) + M2C_FIELD(var_r5, f32 *, 0));
        var_f1 = M2C_FIELD(var_r5, f32 *, 0);
        if (var_r4 >= (s32) lbl_80386B30) {
        goto block_20;
        }
        if (var_r4 < 0) {
        goto block_20;
        }
        if (!(var_f1 < lbl_8038B034)) {
        goto block_19;
        }
        var_f1 = lbl_8038B034;
        block_19:
        M2C_FIELD(var_r6, f32 *, 0xDC) = var_f1;
        block_20:
        M2C_FIELD(var_r5, s32 *, 8) = (s32) (M2C_FIELD(var_r5, s32 *, 8) - arg0);
        block_21:
        temp_r6 = (unsigned char *) (var_r6 + 0x114);
        temp_r5 = (unsigned char *) (var_r5 + 0xC);
        temp_r4 = var_r4 + 1;
        if ((s32) M2C_FIELD(var_r5, s32 *, 0x14) <= 0) {
        goto block_28;
        }
        M2C_FIELD(var_r5, f32 *, 0xC) = (f32) (((f32) arg0 * M2C_FIELD(temp_r5, f32 *, 4)) + M2C_FIELD(var_r5, f32 *, 0xC));
        var_f1_2 = M2C_FIELD(var_r5, f32 *, 0xC);
        if (temp_r4 >= (s32) lbl_80386B30) {
        goto block_27;
        }
        if (temp_r4 < 0) {
        goto block_27;
        }
        if (!(var_f1_2 < lbl_8038B034)) {
        goto block_26;
        }
        var_f1_2 = lbl_8038B034;
        block_26:
        M2C_FIELD(temp_r6, f32 *, 0xDC) = var_f1_2;
        block_27:
        M2C_FIELD(temp_r5, s32 *, 8) = (s32) (M2C_FIELD(temp_r5, s32 *, 8) - arg0);
        block_28:
        var_r5 = (int *) (temp_r5 + 0xC);
        var_r6 = (int *) (temp_r6 + 0x114);
        var_r4 = temp_r4 + 1;
        var_ctr -= 1;
        if (var_ctr != 0) {
        goto block_59;
        }
        var_r29 = (u8 *)&lbl_80328460 + 0x2160;
        var_r28 = &lbl_8032A640;
        var_r30 = (u8 *)&lbl_80328460 + 0x8A0;
        var_r26 = 0;
        goto loop_60;
        block_30:
        if ((void *) M2C_FIELD(var_r27, void **, 0x4C) == NULL) {
        goto loop_14;
        }
        fn_8018A130((s32) M2C_FIELD(var_r27, s16 *, 0x12), (s32) &sp8);
        temp_r25 = (s32) (lbl_8038B04C * (M2C_FIELD(var_r27, f32 *, 0xD4) * (M2C_FIELD(var_r27, f32 *, 0xDC) * ((f32) (s8) M2C_FIELD(var_r27, u8 *, 0x35) * sp8)))) - 0x388;
        temp_r4_2 = M2C_FIELD(var_r27, void **, 0x4C);
        temp_r24 = OSDisableInterrupts();
        if (temp_r4_2 == NULL) {
        goto block_38;
        }
        if ((s32) M2C_FIELD(var_r27, u8 *, 0x47) != 2) {
        goto block_37;
        }
        if (temp_r4_2 == NULL) {
        goto block_35;
        }
        temp_r5_2 = M2C_FIELD(var_r27, s32 *, 0xD8);
        fn_80192C74((s32) temp_r4_2, (spC + (s8) M2C_FIELD(var_r27, u8 *, 0x46) + temp_r5_2) - 0x80, temp_r5_2);
        fn_80192BF0(M2C_FIELD(var_r27, void **, 0x4C), temp_r25);
        block_35:
        temp_r3_2 = M2C_FIELD(var_r27, void **, 0x50);
        if (temp_r3_2 == NULL) {
        goto block_38;
        }
        temp_r5_3 = M2C_FIELD(var_r27, s32 *, 0xD8);
        fn_80192C74((s32) temp_r3_2, (spC + (s8) M2C_FIELD(var_r27, u8 *, 0x46) + temp_r5_3) - 1, temp_r5_3);
        fn_80192BF0(M2C_FIELD(var_r27, void **, 0x50), temp_r25);
        goto block_38;
        block_37:
        temp_r5_4 = M2C_FIELD(var_r27, s32 *, 0xD8);
        fn_80192C74((s32) temp_r4_2, (spC + (s8) M2C_FIELD(var_r27, u8 *, 0x46) + temp_r5_4) - 0x40, temp_r5_4);
        fn_80192BF0(M2C_FIELD(var_r27, void **, 0x4C), temp_r25);
        block_38:
        OSRestoreInterrupts(temp_r24);
        temp_r4_3 = M2C_FIELD(var_r27, s32 *, 0x1C);
        if (temp_r4_3 <= 0) {
        goto block_43;
        }
        if ((u16) M2C_FIELD(var_r27, u16 *, 0x10) != 3) {
        goto block_43;
        }
        if ((s32) arg0 < 0) {
        goto block_43;
        }
        M2C_FIELD(var_r27, s32 *, 0x1C) = (s32) (temp_r4_3 - arg0);
        M2C_FIELD(var_r27, f32 *, 0xD4) = (f32) ((M2C_FIELD(var_r27, f32 *, 0xD0) * (f32) arg0) + M2C_FIELD(var_r27, f32 *, 0xD4));
        if (!(M2C_FIELD(var_r27, f32 *, 0xD4) > lbl_8038B030)) {
        goto block_43;
        }
        M2C_FIELD(var_r27, f32 *, 0xD4) = (f32) lbl_8038B030;
        block_43:
        temp_r3_3 = M2C_FIELD(var_r27, s32 *, 0x18);
        if (temp_r3_3 <= 0) {
        goto block_55;
        }
        if ((u16) M2C_FIELD(var_r27, u16 *, 0x10) != 3) {
        goto block_55;
        }
        if ((s32) arg0 < 0) {
        goto block_55;
        }
        M2C_FIELD(var_r27, s32 *, 0x18) = (s32) (temp_r3_3 - arg0);
        temp_f2 = M2C_FIELD(var_r27, f32 *, 0xCC);
        temp_r25_2 = (s32) temp_f2;
        if (temp_r25_2 <= 0) {
        goto block_52;
        }
        M2C_FIELD(var_r27, f32 *, 0xCC) = (f32) ((temp_f2 + M2C_FIELD(var_r27, f32 *, 0xC8)) - (f32) temp_r25_2);
        temp_r24_2 = OSDisableInterrupts();
        temp_r0 = M2C_FIELD(var_r27, void **, 0x4C);
        if (temp_r0 == NULL) {
        goto block_49;
        }
        fn_80192CF4((s32) temp_r0, -temp_r25_2);
        block_49:
        temp_r3_4 = M2C_FIELD(var_r27, void **, 0x50);
        if (temp_r3_4 == NULL) {
        goto block_51;
        }
        fn_80192CF4((s32) temp_r3_4, -temp_r25_2);
        block_51:
        OSRestoreInterrupts(temp_r24_2);
        goto block_53;
        block_52:
        M2C_FIELD(var_r27, f32 *, 0xCC) = (f32) (temp_f2 + M2C_FIELD(var_r27, f32 *, 0xC8));
        block_53:
        if ((s32) M2C_FIELD(var_r27, s32 *, 0x18) > 0) {
        goto block_55;
        }
        M2C_FIELD(var_r27, u16 *, 0x10) = 5U;
        block_55:
        temp_r0_2 = M2C_FIELD(var_r27, s32 *, 0xB0);
        if (temp_r0_2 < 0) {
        goto block_59;
        }
        M2C_FIELD(var_r29, s32 *, 0) = var_r26;
        M2C_FIELD(var_r29, s32 *, 8) = temp_r0_2;
        if (fn_80135E18((u32) var_r30) != 1) {
        goto block_58;
        }
        fn_801363C4((u32) var_r30, (u32) fn_8018F080, (u32) var_r29, (u32) (var_r28 + 0x1000), 0x1000U, 0x1FU, 1U);
        fn_8013684C((u32) var_r30);
        goto block_59;
        block_58:
        fn_8018CEDC(&lbl_802163E0, var_r26);
        block_59:
        var_r27 += 0x114;
        var_r29 += 0x10;
        var_r30 += 0x318;
        var_r28 += 0x1000;
        var_r26 += 1;
        loop_60:
        if (var_r26 < (s32) lbl_80386B30) {
        goto block_30;
}
