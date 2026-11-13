#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern s32 lbl_80386B30;

u32 fn_8018E0AC(u32 arg0) {
    M2C_UNK *var_r30;
    s32 temp_r30;
    s32 var_r29;
    void *temp_r31;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;

    if ((s32) arg0 != -1) {
        goto block_9;
    }
    var_r29 = 0;
    var_r30 = &lbl_80328460;
    goto loop_7;
block_2:
    temp_r3 = M2C_FIELD(var_r30, void **, 0x4C);
    if (temp_r3 == NULL) {
        goto block_4;
    }
    fn_801488D8(temp_r3, 1);
block_4:
    temp_r3_2 = M2C_FIELD(var_r30, void **, 0x50);
    if (temp_r3_2 == NULL) {
        goto block_6;
    }
    fn_801488D8(temp_r3_2, 1);
block_6:
    M2C_FIELD(var_r30, s16 *, 0x10) = 3;
    var_r30 += 0x114;
    var_r29 += 1;
loop_7:
    if (var_r29 < (s32) lbl_80386B30) {
        goto block_2;
    }
    goto block_16;
block_9:
    temp_r30 = arg0 * 0x114;
    temp_r31 = (u8 *)&temp_r30 + lbl_80328460;
    if ((u16) M2C_FIELD(temp_r31, u16 *, 0x10) == 2) {
        goto block_11;
    }
    return 0x8000000CU;
block_11:
    temp_r3_3 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30), void **, 0x4C);
    if (temp_r3_3 == NULL) {
        goto block_14;
    }
    fn_801488D8(temp_r3_3, 1);
    temp_r3_4 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30), void **, 0x50);
    if (!temp_r3_4) {
        goto block_15;
    }
    fn_801488D8(temp_r3_4, 1);
    goto block_15;
block_14:
    return 0x80000000U;
block_15:
    M2C_FIELD(temp_r31, u16 *, 0x10) = 3U;
block_16:
    return 0U;
}
