#include "types.h"


u32 fn_801B1BD4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp8;
    M2C_UNK (*temp_r12)(s32, u8);
    s32 temp_r3;
    s32 var_r0;
    s32 var_r24;
    u32 var_r28;
    u32 var_r29;
    void *temp_r4;

    var_r28 = arg1;
    var_r29 = arg2;
    goto loop_14;
block_1:
    var_r24 = 0;
    sp8 = 0;
    temp_r3 = fn_801B1F08((void *) var_r28);
    if (temp_r3 == 0x40000) {
        goto block_11;
    }
    if ((temp_r3 >= 0x40000) != 0) {
        goto block_7;
    }
    if (temp_r3 == 0x20000) {
        goto block_10;
    }
    if (temp_r3 >= 0x20000) {
        goto block_13;
    }
    if (temp_r3 == 0x10000) {
        goto block_9;
    }
    goto block_13;
block_7:
    if (temp_r3 == 0x80000) {
        goto block_13;
    }
    goto block_13;
block_9:
    fn_801B1968(arg0, var_r28);
    var_r24 = 1;
    goto block_13;
block_10:
    fn_801B1474(arg0, var_r28, (u32) &sp8, ((s32)0), ((s32)0));
    var_r24 = 1;
    goto block_13;
block_11:
    fn_801B0C88(arg0, var_r28, (u32) &sp8, M2C_FIELD(arg0, u32 *, 0x10), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(s32, u8), 0xF4);
    if (temp_r12 == NULL) {
        goto block_13;
    }
    temp_r12(M2C_FIELD(arg0, s32 *, 0xF8), (u8) M2C_FIELD(arg0, s32 *, 0xB8));
block_13:
    M2C_FIELD(arg4, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg4, M2C_UNK *, 0) | temp_r3));
    var_r28 += sp8;
    var_r29 -= sp8;
    M2C_FIELD(arg3, u8 ***, 0) = (unsigned char **) ((s32) (M2C_FIELD(arg3, M2C_UNK *, 0) + sp8));
    if (var_r24 == 0) {
        goto block_15;
    }
loop_14:
    if ((s32) var_r29 >= 4) {
        goto block_1;
    }
block_15:
    if (!(M2C_FIELD(arg4, M2C_UNK *, 0) & 0x20000)) {
        goto block_22;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x30) == 0) {
        goto block_18;
    }
    var_r0 = 0;
    goto block_21;
block_18:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 0) {
        goto block_20;
    }
    var_r0 = 1;
    goto block_21;
block_20:
    var_r0 = 2;
block_21:
    temp_r4 = (void *) (arg0 + (var_r0 << 5));
    M2C_FIELD(temp_r4, s32 *, 0x48) = (s32) M2C_FIELD(arg0, s32 *, 0x28);
    M2C_FIELD(temp_r4, s32 *, 0x4C) = (s32) M2C_FIELD(arg0, s32 *, 0x2C);
    M2C_FIELD(temp_r4, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s32 *, 0x30);
    M2C_FIELD(temp_r4, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s32 *, 0x34);
    M2C_FIELD(temp_r4, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s32 *, 0x38);
    M2C_FIELD(temp_r4, s32 *, 0x5C) = (s32) M2C_FIELD(arg0, s32 *, 0x3C);
    M2C_FIELD(temp_r4, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x40);
    M2C_FIELD(temp_r4, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0x44);
block_22:
    return 0U;
}
