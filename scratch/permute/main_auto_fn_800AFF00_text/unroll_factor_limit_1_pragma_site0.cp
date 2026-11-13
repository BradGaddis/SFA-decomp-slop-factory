#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_801EFB1C(void *, M2C_UNK);

extern "C" void *lbl_80386070;

extern "C" u32 fn_800AFF00(u32 arg0, u32 arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f0_5;
    f32 temp_f0_6;
    s32 temp_r3_3;
    u16 temp_r0;
    u16 temp_r0_2;
    u16 temp_r0_3;
    u16 temp_r0_4;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 var_r31;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;

    var_r31 = arg0;
loop_1:
    temp_r3 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 4;
    temp_r3_2 = temp_r3 >> 0x10U;
    if (!((temp_r3 >> 0x10U) & 1)) {
        goto block_3;
    }
    temp_f0 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 4;
    M2C_FIELD(arg1, f32 *, 0) = temp_f0;
block_3:
    if (!(temp_r3_2 & 2)) {
        goto block_5;
    }
    temp_f0_2 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 4;
    M2C_FIELD(arg1, f32 *, 4) = temp_f0_2;
block_5:
    if (!(temp_r3_2 & 4)) {
        goto block_7;
    }
    temp_f0_3 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 4;
    M2C_FIELD(arg1, f32 *, 8) = temp_f0_3;
block_7:
    if (!(temp_r3_2 & 8)) {
        goto block_9;
    }
    temp_f0_4 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 4;
    M2C_FIELD(arg1, f32 *, 0xC) = temp_f0_4;
block_9:
    if (!(temp_r3_2 & 0x10)) {
        goto block_11;
    }
    temp_f0_5 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 4;
    M2C_FIELD(arg1, f32 *, 0x10) = temp_f0_5;
block_11:
    if (!(temp_r3_2 & 0x20)) {
        goto block_13;
    }
    temp_f0_6 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 4;
    M2C_FIELD(arg1, f32 *, 0x14) = temp_f0_6;
block_13:
    if (!(temp_r3_2 & 0x40)) {
        goto block_15;
    }
    temp_r0 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 2;
    M2C_FIELD(arg1, u16 *, 0x18) = temp_r0;
block_15:
    if (!(temp_r3_2 & 0x80)) {
        goto block_17;
    }
    temp_r0_2 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 2;
    M2C_FIELD(arg1, u16 *, 0x1A) = temp_r0_2;
block_17:
    if (!(temp_r3_2 & 0x100)) {
        goto block_19;
    }
    temp_r0_3 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 2;
    M2C_FIELD(arg1, u16 *, 0x1C) = temp_r0_3;
block_19:
    if (!(temp_r3_2 & 0x200)) {
        goto block_21;
    }
    temp_r0_4 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 2;
    M2C_FIELD(arg1, u16 *, 0x1E) = temp_r0_4;
block_21:
    if (!(temp_r3_2 & 0x400)) {
        goto block_23;
    }
    temp_r0_5 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 1;
    M2C_FIELD(arg1, u8 *, 0x20) = temp_r0_5;
block_23:
    if (!(temp_r3_2 & 0x800)) {
        goto block_25;
    }
    temp_r0_6 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 1;
    M2C_FIELD(arg1, u8 *, 0x21) = temp_r0_6;
block_25:
    if (!(temp_r3_2 & 0x1000)) {
        goto block_27;
    }
    temp_r0_7 = M2C_FIELD(var_r31, M2C_UNK *, 0);
    var_r31 += 1;
    M2C_FIELD(arg1, u8 *, 0x22) = temp_r0_7;
block_27:
    temp_r3_3 = var_r31 & 3;
    if (temp_r3_3 == 0) {
        goto block_29;
    }
    var_r31 = (var_r31 + 4) - temp_r3_3;
block_29:
    if ((u16) M2C_FIELD(var_r31, M2C_UNK *, 0) <= fn_801EFB1C(M2C_FIELD(lbl_80386070, u8 ***, 0x98), ((s32)0))) {
        goto loop_1;
    }
    return var_r31 + 4;
}
