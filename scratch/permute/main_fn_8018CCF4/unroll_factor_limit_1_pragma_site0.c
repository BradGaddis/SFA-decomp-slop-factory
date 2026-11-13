#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;

u32 fn_8018CCF4(u32 arg0) {
    M2C_UNK *var_r4;
    s32 var_ctr;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 temp_r5_6;
    u32 temp_r5_7;
    u32 var_r5;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_6;
    u8 *temp_r4_5;

    var_r4 = &lbl_802FD048;
    var_r5 = 0;
    var_ctr = 0x20;
loop_1:
    temp_r0 = M2C_FIELD(var_r4, u32 *, 0x2C);
    if ((arg0 == temp_r0) && (temp_r0 != 0U)) {
        return var_r5;
    }
    temp_r0_2 = M2C_FIELD(var_r4, u32 *, 0x74);
    temp_r5_7 = var_r5 + 1;
    temp_r4 = (unsigned char *)(var_r4 + 0x48);
    if ((arg0 == temp_r0_2) && (temp_r0_2 != 0U)) {
        return temp_r5_7;
    }
    temp_r0_3 = M2C_FIELD(temp_r4, u32 *, 0x74);
    temp_r5_6 = temp_r5_7 + 1;
    temp_r4_2 = temp_r4 + 0x48;
    if ((arg0 == temp_r0_3) && (temp_r0_3 != 0U)) {
        return temp_r5_6;
    }
    temp_r0_4 = M2C_FIELD(temp_r4_2, u32 *, 0x74);
    temp_r5_5 = temp_r5_6 + 1;
    temp_r4_3 = temp_r4_2 + 0x48;
    if ((arg0 == temp_r0_4) && (temp_r0_4 != 0U)) {
        return temp_r5_5;
    }
    temp_r0_5 = M2C_FIELD(temp_r4_3, u32 *, 0x74);
    temp_r5_4 = temp_r5_5 + 1;
    temp_r4_4 = temp_r4_3 + 0x48;
    if ((arg0 == temp_r0_5) && (temp_r0_5 != 0U)) {
        return temp_r5_4;
    }
    temp_r0_6 = M2C_FIELD(temp_r4_4, u32 *, 0x74);
    temp_r5_3 = temp_r5_4 + 1;
    temp_r4_5 = temp_r4_4 + 0x48;
    if ((arg0 == temp_r0_6) && (temp_r0_6 != 0U)) {
        return temp_r5_3;
    }
    temp_r0_7 = M2C_FIELD(temp_r4_5, u32 *, 0x74);
    temp_r5_2 = temp_r5_3 + 1;
    temp_r4_6 = temp_r4_5 + 0x48;
    if ((arg0 == temp_r0_7) && (temp_r0_7 != 0U)) {
        return temp_r5_2;
    }
    temp_r0_8 = M2C_FIELD(temp_r4_6, u32 *, 0x74);
    temp_r5 = temp_r5_2 + 1;
    if ((arg0 == temp_r0_8) && (temp_r0_8 != 0U)) {
        return temp_r5;
    }
    var_r4 = (int *)(temp_r4_6 + 0x48 + 0x48);
    var_r5 = temp_r5 + 1;
    var_ctr -= 1;
    if (var_ctr == 0) {
        return 0x80000014U;
    }
    goto loop_1;
}
