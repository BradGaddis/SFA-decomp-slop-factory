#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
extern u32 lbl_80386B04;
extern const f32 lbl_8038AFA4;
extern const f32 lbl_8038AFB4;
extern f32 lbl_8038AFB8;

u32 fn_8018A4E4(u32 arg0) {
    f32 temp_f31;
    s32 *var_r29;
    s32 *var_r30;
    s32 temp_r0;
    s32 temp_r25;
    s32 temp_r25_2;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 var_r27;
    s32 var_r28;
    u32 temp_r3;
    u32 temp_r3_2;

    lbl_80386B04 = arg0;
    var_r29 = (int *) ((u8 *)&lbl_802FD048 + 0x4C00);
    var_r28 = 0;
loop_1:
    var_r30 = var_r29;
    var_r27 = 0;
    goto loop_13;
block_2:
    temp_r0 = M2C_FIELD(var_r30, s32 *, 8);
    if (temp_r0 == -1) {
        goto block_12;
    }
    if ((s32) arg0 != 1) {
        goto block_8;
    }
    temp_r5 = M2C_FIELD(var_r30, s32 *, 8);
    temp_r25 = OSDisableInterrupts();
    temp_r3 = *((u8 *)&lbl_802FD048 + 0x4800 + (temp_r5 * 4));
    if (temp_r3 == 0) {
        goto block_7;
    }
    if ((s8) *((u8 *)&lbl_802FD048 + ((temp_r5 * 0x48) + 0x44)) != 0) {
        goto block_7;
    }
    fn_80148BCC(temp_r3, lbl_8038AFA4);
block_7:
    OSRestoreInterrupts(temp_r25);
    goto block_12;
block_8:
    fn_801FFD40((s32) &lbl_802FD048, temp_r0 * 0x48, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f31 = (lbl_8038AFB4 * *((u8 *)&lbl_802FD048 + ((M2C_FIELD(var_r30, s32 *, 8) * 0x48) + 4)) * (f32) ((s32)0)) / lbl_8038AFB8;
    temp_r5_2 = M2C_FIELD(var_r30, s32 *, 8);
    temp_r25_2 = OSDisableInterrupts();
    temp_r3_2 = *((u8 *)&lbl_802FD048 + 0x4800 + (temp_r5_2 * 4));
    if (temp_r3_2 == 0) {
        goto block_11;
    }
    if ((s8) *((u8 *)&lbl_802FD048 + ((temp_r5_2 * 0x48) + 0x44)) != 0) {
        goto block_11;
    }
    fn_80148BCC(temp_r3_2, temp_f31);
block_11:
    OSRestoreInterrupts(temp_r25_2);
block_12:
    var_r30 += 4;
    var_r27 += 1;
loop_13:
    if (var_r27 < (s32) *var_r29) {
        goto block_2;
    }
    var_r28 += 1;
    var_r29 += 0x1E8;
    if (var_r28 < 0x20) {
        goto loop_1;
    }
    fn_8018CE8C(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    return 0U;
}
