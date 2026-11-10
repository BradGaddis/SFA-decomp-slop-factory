#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_8003CE84(u32 arg0, u32 arg1) {
    M2C_UNK (*temp_r12)(void *);
    void *temp_r28;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;
    void *var_r31;
    u32 temp_r29;

    if (arg1 != 0) {
        goto block_2;
    }
    return 0U;
block_2:
    if ((u32) (M2C_FIELD(arg1, s32 *, 0) + 0x10000) != 0xFFFF) {
        goto block_4;
    }
    return 0U;
block_4:
    var_r31 = M2C_FIELD(arg1, void **, 0x18);
    goto loop_17;
block_5:
    if ((u32) (M2C_FIELD(var_r31, s32 *, 0) + 0x10000) == 0xFFFF) {
        goto block_16;
    }
    temp_r12 = M2C_FIELD(var_r31, M2C_UNK (**)(void *), 0x28);
    temp_r29 = M2C_FIELD(var_r31, u8 *, 0xC) * 0x1C;
    temp_r28 = (void *) ((u32) (arg0 + temp_r29) + 0xC);
    if (temp_r12 == NULL) {
        goto block_8;
    }
    temp_r12(var_r31);
block_8:
    M2C_FIELD(M2C_FIELD(temp_r28, void **, 8), void **, 0x18) = var_r31;
    M2C_FIELD(temp_r28, void **, 8) = var_r31;
    temp_r3 = M2C_FIELD(var_r31, void **, 0x14);
    if (temp_r3 == NULL) {
        goto block_11;
    }
    M2C_FIELD(temp_r3, void **, 0x18) = (void *) M2C_FIELD(var_r31, void **, 0x18);
    temp_r4 = M2C_FIELD(var_r31, void **, 0x10);
    if (temp_r4 == NULL) {
        goto block_12;
    }
    M2C_FIELD(temp_r4, u16 *, 8) = (u16) (M2C_FIELD(temp_r4, u16 *, 8) - 1);
    goto block_12;
block_11:
    M2C_FIELD(arg0, void **, 0) = (void *) M2C_FIELD(var_r31, void **, 0x18);
block_12:
    temp_r3_2 = M2C_FIELD(var_r31, void **, 0x18);
    if (temp_r3_2 == NULL) {
        goto block_14;
    }
    M2C_FIELD(temp_r3_2, void **, 0x14) = (void *) M2C_FIELD(var_r31, void **, 0x14);
    goto block_15;
block_14:
    M2C_FIELD(arg0, void **, 4) = (void *) M2C_FIELD(var_r31, void **, 0x14);
block_15:
    M2C_FIELD(temp_r28, s32 *, 0x14) = (s32) (M2C_FIELD(temp_r28, s32 *, 0x14) - 1);
    M2C_FIELD(var_r31, s32 *, 0) = -1;
    M2C_FIELD(var_r31, s32 *, 0x24) = 0;
    M2C_FIELD(var_r31, s32 *, 0x2C) = 0;
block_16:
    var_r31 = M2C_FIELD(var_r31, void **, 0x18);
loop_17:
    if (var_r31 == NULL) {
        goto block_19;
    }
    if ((u8) M2C_FIELD(arg1, u8 *, 0xD) < (u8) M2C_FIELD(var_r31, u8 *, 0xD)) {
        goto block_5;
    }
block_19:
    return 1U;
}
