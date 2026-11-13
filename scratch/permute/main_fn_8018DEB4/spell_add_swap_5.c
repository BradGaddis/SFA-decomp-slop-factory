#include "types.h"

extern s32 fn_80135E18(); /* extern */
extern void fn_8018FEC8();
__declspec(section ".data") extern M2C_UNK lbl_80328460;
__declspec(section ".data") extern M2C_UNK lbl_8032A640;
extern s32 lbl_80386B30;
extern const f32 lbl_8038B030;
extern const f32 lbl_8038B034;

u32 fn_8018DEB4(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK *var_r22;
    s32 temp_r29;
    s32 temp_r3;
    s32 temp_r3_4;
    s32 temp_r3_6;
    s32 var_r23;
    u32 *temp_r29_3;
    void *temp_r0;
    void *temp_r22;
    u8 *temp_r29_2;
    void *temp_r30;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_5;
    void *temp_r4;
    void *temp_r6;

    if ((s32) arg0 >= (s32) lbl_80386B30) {
        goto block_2;
    }
    if ((s32) arg0 >= 0) {
        goto block_3;
    }
block_2:
    return 0x8000000AU;
block_3:
    temp_r29 = arg0 * 0x114;
    var_r22 = &lbl_80328460;
    temp_r30 = (u8 *)&lbl_80328460 + temp_r29;
    if ((u16) M2C_FIELD(temp_r30, u16 *, 0x10) == 0) {
        goto block_18;
    }
    if ((s32) arg0 != -1) {
        goto block_13;
    }
    var_r23 = 0;
    goto loop_11;
block_6:
    temp_r3 = OSDisableInterrupts();
    M2C_FIELD(var_r22, s16 *, 0x10) = 5;
    temp_r3_2 = M2C_FIELD(var_r22, void **, 0x4C);
    if (temp_r3_2 == NULL) {
        goto block_8;
    }
    fn_80192CCC(temp_r3_2, -0x3AC);
block_8:
    temp_r3_3 = M2C_FIELD(var_r22, void **, 0x50);
    if (temp_r3_3 == NULL) {
        goto block_10;
    }
    fn_80192CCC(temp_r3_3, -0x3AC);
block_10:
    OSRestoreInterrupts(temp_r3);
    var_r22 += 0x114;
    var_r23 += 1;
loop_11:
    if (var_r23 < (s32) lbl_80386B30) {
        goto block_6;
    }
    goto block_18;
block_13:
    temp_r3_4 = OSDisableInterrupts();
    M2C_FIELD(temp_r30, u16 *, 0x10) = 5U;
    temp_r0 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r29), void **, 0x4C);
    if (temp_r0 == NULL) {
        goto block_15;
    }
    fn_80192CCC(temp_r0, -0x3AC);
block_15:
    temp_r3_5 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r29), void **, 0x50);
    if (temp_r3_5 == NULL) {
        goto block_17;
    }
    fn_80192CCC(temp_r3_5, -0x3AC);
block_17:
    OSRestoreInterrupts(temp_r3_4);
block_18:
    temp_r6 = (u8 *)&lbl_80328460 + temp_r29;
    temp_r29_2 = (u8 *)&lbl_80328460 + 0x2160;
    M2C_FIELD(temp_r6, s32 *, 0xB8) = 0;
    temp_r3_6 = arg0 * 0x10;
    M2C_FIELD(temp_r6, s32 *, 0x20) = 0;
    temp_r29_3 = (unsigned int *) (temp_r29_2 + temp_r3_6);
    temp_r4 = temp_r3_6 + temp_r29_2;
    M2C_FIELD(temp_r6, s32 *, 0xD8) = 0;
    M2C_FIELD(temp_r6, f32 *, 0xDC) = (f32) lbl_8038B030;
    temp_r22 = (u8 *)&lbl_80328460 + 0x8A0 + (arg0 * 0x318);
    M2C_FIELD(temp_r6, s32 *, 0x1C) = 0;
    M2C_FIELD(temp_r6, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r6, f32 *, 0xD0) = (f32) lbl_8038B034;
    *temp_r29_3 = arg0;
    M2C_FIELD(temp_r6, f32 *, 0xD4) = (f32) lbl_8038B030;
    M2C_FIELD(temp_r4, u32 *, 0xC) = arg1;
    M2C_FIELD(temp_r30, u16 *, 0x10) = 1U;
    M2C_FIELD(temp_r4, u32 *, 4) = arg2;
    M2C_FIELD(temp_r6, s32 *, 0xE8) = 0;
    M2C_FIELD(temp_r4, s32 *, 8) = 2;
    if (fn_80135E18(temp_r22, temp_r4, 1, temp_r6, 0, lbl_8038B030) != 0) {
        goto block_20;
    }
    return 0x80000000U;
block_20:
    fn_801363C4((u32) temp_r22, (u32) &fn_8018FEC8, (u32) temp_r29_3, (u32) ((u8 *)&lbl_8032A640 + (arg0 << 0xC) + 0x1000), 0x1000U, 0x1FU, 1U);
    fn_8013684C((u32) temp_r22);
    return 0U;
}
