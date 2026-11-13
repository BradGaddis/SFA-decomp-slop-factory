#include "types.h"

extern M2C_UNK memcpy();               /* extern */

u32 fn_8019DCD4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s32 var_r28;
    s32 var_r28_2;
    s32 var_r7;
    s32 var_r9;
    u32 temp_r31;
    u32 var_r8;
    u8 *temp_r4;
    void *temp_r4_2;

    var_r8 = arg5;
    var_r9 = 0;
    temp_r31 = var_r8;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    if ((s32) arg1 >= 0x14) {
        goto block_2;
    }
    var_r9 = -1;
    goto block_7;
block_2:
    if ((u16) M2C_FIELD(arg0, u16 *, 0) == -0x8000U) {
        goto block_4;
    }
    var_r9 = -2;
    goto block_7;
block_4:
    if ((s16) M2C_FIELD(arg0, s16 *, 2) >= 0x10) {
        goto block_6;
    }
    var_r9 = -1;
    goto block_7;
block_6:
    var_r8 = (u32) M2C_FIELD(arg0, u8 *, 0x12);
block_7:
    if (var_r9 == 0) {
        goto block_9;
    }
    return (u32) var_r9;
block_9:
    var_r7 = 0x3C;
    if (var_r8 != 4) {
        goto block_11;
    }
    var_r7 = 0x48;
block_11:
    if ((s32) arg1 >= var_r7) {
        goto block_13;
    }
    return -1U;
block_13:
    if ((u16) M2C_FIELD(arg0, u16 *, 0) == -0x8000U) {
        goto block_15;
    }
    return -2U;
block_15:
    if ((s16) M2C_FIELD(arg0, s16 *, 2) >= (s32) (var_r7 - 4)) {
        goto block_17;
    }
    return -1U;
block_17:
    var_r28 = 0x14;
    if (var_r8 != 4) {
        goto block_19;
    }
    var_r28 = 0x20;
block_19:
    var_r28_2 = var_r28 + 4;
    if ((s16) M2C_FIELD((var_r28 + arg0), s16 *, 2) == 0) {
        goto block_21;
    }
    var_r28_2 += 0x14;
block_21:
    temp_r4 = (unsigned char *) (arg0 + var_r28_2);
    if ((u32) ((M2C_FIELD(temp_r4, u8 *, 3) | (((((M2C_FIELD(temp_r4, u8 *, 1) << 0x10) & ~0xFF000000) | (M2C_FIELD(temp_r4, u8 *, 0) << 0x18)) & ~0xFF00) | ((M2C_FIELD(temp_r4, u8 *, 2) << 8) & 0xFF00))) + 0xBEB70000) == 0x4E46U) {
        goto block_23;
    }
    return -2U;
block_23:
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(temp_r4, u8 ***, 4);
    memcpy(arg3, temp_r4 + 8, 0x10);
    temp_r4_2 = (void *) (var_r28_2 + arg0);
    M2C_FIELD(arg4, M2C_UNK *, 0) = (s16) M2C_FIELD(temp_r4_2, u8 ***, 0x18);
    M2C_FIELD(temp_r31, s16 *, 0) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x1C);
    M2C_FIELD(temp_r31, s16 *, 2) = (s16) M2C_FIELD(temp_r4_2, s16 *, 0x1E);
    return 0U;
}
