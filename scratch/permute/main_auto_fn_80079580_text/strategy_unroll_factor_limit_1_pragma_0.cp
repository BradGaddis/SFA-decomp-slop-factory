#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2E54;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_803881C0;

void fn_80079580(void) {
    s32 temp_r29;
    s32 var_r30;
    u8 temp_r3;
    u8 *var_r31;

    var_r31 = M2C_FIELD(&lbl_802B2900, void **, 0);
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 3) {
        goto block_18;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) >= 3) {
        goto block_5;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 1) {
        goto block_18;
    }
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) >= 1) {
        goto block_18;
    }
    goto block_10;
block_5:
    if ((s32) M2C_FIELD(&lbl_802A2E54, u8 *, 5) == 5) {
        goto block_18;
    }
block_10:
    var_r30 = 0;
    temp_r29 = M2C_FIELD(&lbl_802B2900, s32 *, 0x20) + M2C_FIELD(&lbl_802B2900, s32 *, 0x3C) + M2C_FIELD(&lbl_802B2900, s32 *, 0x58) + M2C_FIELD(&lbl_802B2900, s32 *, 0x74);
    goto loop_17;
block_11:
    if ((u8) M2C_FIELD(var_r31, u8 *, 4) != 5) {
        goto block_16;
    }
    temp_r3 = M2C_FIELD(var_r31, u8 *, 0x1FE);
    if ((s8) temp_r3 == 0) {
        goto block_16;
    }
    if ((s8) temp_r3 == 0x15) {
        goto block_16;
    }
    if ((s8) temp_r3 == 0x17) {
        goto block_16;
    }
    fn_80094D18(M2C_FIELD(var_r31, s32 *, 0x32C), 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    fn_80094D18((s32) (var_r31 + 0x330), 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    M2C_FIELD(var_r31, s16 *, 0x360) = 1;
    M2C_FIELD(var_r31, s16 *, 0x362) = 1;
    M2C_FIELD(var_r31, u8 *, 0x1FE) = 9U;
    M2C_FIELD(var_r31, s8 *, 0x1FF) = 0;
    M2C_FIELD(var_r31, s8 *, 0x367) = 1;
    M2C_FIELD(var_r31, f32 *, 0x260) = (f32) lbl_803881C0;
block_16:
    var_r31 = M2C_FIELD(var_r31, void **, 0x18);
    var_r30 += 1;
loop_17:
    if (var_r30 < temp_r29) {
        goto block_11;
    }
block_18:
    return;
}
