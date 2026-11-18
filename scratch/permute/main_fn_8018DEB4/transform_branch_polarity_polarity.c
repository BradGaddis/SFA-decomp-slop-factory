#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_80135E18(); /* extern */
extern void fn_8018FEC8();
void fn_80192CCC();
void fn_801363C4();
void fn_8013684C();
s32 OSDisableInterrupts();
void OSRestoreInterrupts();
__declspec(section ".data") extern M2C_UNK lbl_80328460;
__declspec(section ".data") extern M2C_UNK lbl_8032A640;
extern s32 lbl_80386B30;
extern const f32 lbl_8038B030;
extern const f32 lbl_8038B034;

u32 fn_8018DEB4(s32 arg0, u32 arg1, u32 arg2) {
    u8 *var_r22;
    u8 *var_r30;
    s32 var_r23;
    s32 temp_r29;
    s32 temp_r25;
    s32 temp_r24;
    s32 temp_r3;
    u8 *temp_r31;
    u8 *temp_r4;
    u8 *temp_r6;
    u32 *temp_r29_2;
    u8 *temp_r29_3;
    u32 b0;

    temp_r31 = (u8 *) &lbl_80328460;
    if (!(arg0 >= lbl_80386B30)) {
        return 0x80000000U;
    }
        goto block_2;
        }
        if (arg0 >= 0) {
        goto block_3;
        }
        block_2:
        return 0x8000000AU;
        block_3:
        temp_r29 = arg0 * 0x114;
        var_r22 = temp_r31;
        var_r30 = temp_r29 + var_r22;
        if (M2C_FIELD(var_r30, u16 *, 0x10) == 0) {
        goto block_18;
        }
        if (arg0 != -1) {
        goto block_13;
        }
        var_r23 = 0;
        temp_r25 = 5;
        goto loop_11;
        block_6:
        temp_r3 = OSDisableInterrupts();
        M2C_FIELD(var_r22, u16 *, 0x10) = temp_r25;
        temp_r24 = temp_r3;
        if (M2C_FIELD(var_r22, void **, 0x4C) != NULL) {
        fn_80192CCC(M2C_FIELD(var_r22, void **, 0x4C), -0x3AC);
        }
        if (M2C_FIELD(var_r22, void **, 0x50) != NULL) {
        fn_80192CCC(M2C_FIELD(var_r22, void **, 0x50), -0x3AC);
        }
        OSRestoreInterrupts(temp_r24);
        var_r22 += 0x114;
        var_r23 += 1;
        loop_11:
        if (var_r23 < lbl_80386B30) {
        goto block_6;
        }
        goto block_18;
        block_13:
        temp_r3 = OSDisableInterrupts();
        M2C_FIELD(var_r30, u16 *, 0x10) = 5;
        temp_r4 = temp_r31 + temp_r29;
        temp_r24 = temp_r3;
        if (M2C_FIELD(temp_r4, void **, 0x4C) != NULL) {
        fn_80192CCC(M2C_FIELD(temp_r4, void **, 0x4C), -0x3AC);
        }
        if (M2C_FIELD(temp_r31 + temp_r29, void **, 0x50) != NULL) {
        fn_80192CCC(M2C_FIELD(temp_r31 + temp_r29, void **, 0x50), -0x3AC);
        }
        OSRestoreInterrupts(temp_r24);
        block_18:
        temp_r6 = temp_r31 + temp_r29;
        temp_r29_2 = (u32 *) (temp_r31 + 0x2160);
        temp_r29_3 = (u8 *) temp_r29_2 + (arg0 * 0x10);
        temp_r4 = temp_r29_3;
        M2C_FIELD(temp_r6, s32 *, 0xB8) = 0;
        M2C_FIELD(temp_r6, s32 *, 0x20) = 0;
        M2C_FIELD(temp_r6, s32 *, 0xD8) = 0;
        M2C_FIELD(temp_r6, f32 *, 0xDC) = lbl_8038B030;
        var_r22 = temp_r31 + 0x8A0 + (arg0 * 0x318);
        M2C_FIELD(temp_r6, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_r6, s32 *, 0x18) = 0;
        M2C_FIELD(temp_r6, f32 *, 0xD0) = lbl_8038B034;
        *temp_r29_2 = arg0;
        M2C_FIELD(temp_r6, f32 *, 0xD4) = lbl_8038B030;
        M2C_FIELD(temp_r4, u32 *, 0xC) = arg1;
        M2C_FIELD(var_r30, u16 *, 0x10) = 1;
        M2C_FIELD(temp_r4, u32 *, 4) = arg2;
        M2C_FIELD(temp_r6, s32 *, 0xE8) = 0;
        M2C_FIELD(temp_r4, s32 *, 8) = 2;
        if (fn_80135E18(var_r22, temp_r4, temp_r29_3, temp_r6, 0, lbl_8038B030) != 0) {
        goto block_20;
block_20:
    fn_801363C4((u32) var_r22, (u32) &fn_8018FEC8, (u32) temp_r29_2, (u32) ((u8 *) &lbl_8032A640 + (arg0 << 0xC) + 0x1000), 0x1000U, 0x1FU, 1U);
    fn_8013684C((u32) var_r22);
    return 0U;
}
