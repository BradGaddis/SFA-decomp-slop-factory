#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8014FA7C(M2C_UNK, M2C_UNK);

extern "C" void fn_80129128(u32 arg0, u32 arg1) {
    u16 s0;
    s32 temp_r3;
    u32 temp_r0;
    u32 temp_r0_2;

    temp_r3 = fn_8014FA7C(M2C_FIELD(arg0, s32 *, 0x6C), (s32) arg1);
    if (temp_r3 == -0xA) {
        goto block_31;
    }
    if (temp_r3 >= -0xA) {
        goto block_8;
    }
    if (temp_r3 == -0xE) {
        goto block_16;
    }
    if (temp_r3 >= -0xE) {
        goto block_6;
    }
    if (temp_r3 == -0x80) {
        goto block_31;
    }
    goto block_31;
block_6:
    if (temp_r3 >= -0xB) {
        goto block_16;
    }
    goto block_31;
block_8:
    if (temp_r3 == -1) {
        goto block_15;
    }
    if (temp_r3 >= -1) {
        goto block_13;
    }
    if (temp_r3 >= -2) {
        goto block_31;
    }
    if (temp_r3 >= -5) {
        goto block_16;
    }
    goto block_31;
block_13:
    if (temp_r3 >= 1) {
        goto block_31;
    }
    goto block_30;
block_15:
    M2C_FIELD(arg0, s32 *, 0x74) = 9;
    M2C_FIELD(arg0, M2C_UNK (**)(s32, s32), 0x68)(M2C_FIELD(arg0, s32 *, 0x10), arg0 + 0x6C);
    return;
block_16:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0 >= 0xA) {
        goto block_21;
    }
    if ((s32) temp_r0 == 1) {
        goto block_45;
    }
    if ((s32) temp_r0 >= 1) {
        goto block_26;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_25;
    }
    return;
block_21:
    if ((s32) temp_r0 == 0x1A) {
        goto block_29;
    }
    if ((s32) temp_r0 >= 0x1A) {
        goto block_45;
    }
    if ((s32) temp_r0 >= 0x19) {
        goto block_28;
    }
    goto block_27;
block_25:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_26:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_27:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_28:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_29:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_30:
    M2C_FIELD(arg0, s32 *, 0x74) = 0;
    M2C_FIELD(arg0, u32 *, 0x34) = arg1;
    return;
block_31:
    M2C_FIELD(arg0, s32 *, 0x74) = 0xB;
    temp_r0_2 = M2C_FIELD(arg0, u32 *, 0x34);
    if ((s32) temp_r0_2 >= 0xA) {
        goto block_36;
    }
    if ((s32) temp_r0_2 == 1) {
        goto block_45;
    }
    if ((s32) temp_r0_2 >= 1) {
        goto block_41;
    }
    if ((s32) temp_r0_2 >= 0) {
        goto block_40;
    }
    return;
block_36:
    if ((s32) temp_r0_2 == 0x1A) {
        goto block_44;
    }
    if ((s32) temp_r0_2 >= 0x1A) {
        goto block_45;
    }
    if ((s32) temp_r0_2 >= 0x19) {
        goto block_43;
    }
    goto block_42;
block_40:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
    return;
block_41:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_42:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x19U;
    return;
block_43:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1AU;
    return;
block_44:
    M2C_FIELD(arg0, u32 *, 0x34) = 0x1BU;
block_45:
    return;
}
