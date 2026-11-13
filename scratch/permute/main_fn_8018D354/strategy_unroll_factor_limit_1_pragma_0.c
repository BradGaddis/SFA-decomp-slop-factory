#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80216038;
__declspec(section ".data") extern u8 lbl_80305948[];
__declspec(section ".data") extern s32 lbl_80327A60;

u32 fn_8018D354(u32 arg0, u32 arg1, u32 arg2) {
    s16 var_r6;
    s32 *temp_r27;
    s32 *var_r3;
    s32 var_ctr;
    s32 var_r26;
    s32 var_r28;
    s32 var_r29;
    u16 var_r4;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    if ((s32) M2C_FIELD(arg0, u8 *, 0) != 0x43) {
        goto block_2;
    }
    if ((s32) M2C_FIELD(arg0, u8 *, 2) == 0x44) {
        goto block_3;
    }
block_2:
    fn_8018CEDC((u8 *)&lbl_80216038 + 0x5C, (s32) arg1);
    return 0x8000001CU;
block_3:
    var_r4 = M2C_FIELD(arg0, u16 *, 4);
    if (var_r4 == 0x110) {
        goto block_5;
    }
    fn_8018CEDC((u8 *)&lbl_80216038 + 0x88, (s32) var_r4);
    return 0x8000001CU;
block_5:
    var_r3 = &lbl_80327A60;
    var_r6 = 0;
    var_ctr = 0x80;
loop_6:
    if ((s32) var_r3[0] != -1) {
        goto block_8;
    }
    var_r4 = var_r6 * 0xC;
    *((u8 *)&lbl_80327A60 + var_r4) = (s32) M2C_FIELD(arg0, s16 *, 6);
    temp_r3 = (u8 *)&lbl_80327A60 + var_r4;
    M2C_FIELD(temp_r3, u32 *, 4) = arg1;
    M2C_FIELD(temp_r3, u32 *, 8) = arg0;
    M2C_FIELD(arg2, M2C_UNK *, 0) = var_r6;
    goto block_9;
block_8:
    var_r3 += 0xC;
    var_r6 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
block_9:
    if (var_r6 != 0x80) {
        goto block_11;
    }
    fn_8018CEDC((u8 *)&lbl_80216038 + 0xF8, (s32) var_r4);
    return 0x8000001AU;
block_11:
    var_r26 = 0;
    var_r29 = 0;
    var_r28 = 0;
    goto loop_15;
block_12:
    *((u8 *)&lbl_80305948 + ((u16) M2C_FIELD(arg2, M2C_UNK *, 0) << 0xA) + var_r28) = arg0 + 0x10 + var_r29;
    temp_r27 = (int *) (*((u8 *)&lbl_80305948 + ((u16) M2C_FIELD(arg2, M2C_UNK *, 0) << 0xA) + var_r28));
    if ((s32) M2C_FIELD(arg0, u8 *, 3) != 0x70) {
        goto block_14;
    }
    fn_8018D5FC(arg1 + *temp_r27, temp_r27 + 0x60, temp_r27 + 0x62);
    fn_8018D5FC(arg1 + M2C_FIELD(M2C_FIELD((u8 *)&lbl_80305948 + ((u16) M2C_FIELD(arg2, u8 ***, 0) << 0xA) + var_r28, M2C_UNK *, 0), M2C_UNK *, 0), temp_r27 + 0x68, temp_r27 + 0x6A);
    fn_8018D5FC(arg1 + M2C_FIELD(M2C_FIELD((u8 *)&lbl_80305948 + ((u16) M2C_FIELD(arg2, u8 ***, 0) << 0xA) + var_r28, M2C_UNK *, 0), M2C_UNK *, 0), temp_r27 + 0x64, temp_r27 + 0x66);
block_14:
    var_r29 += 0xB0;
    var_r26 += 1;
    temp_r3_2 = (void *) (*((u8 *)&lbl_80305948 + ((u16) M2C_FIELD(arg2, M2C_UNK *, 0) << 0xA) + var_r28));
    M2C_FIELD(temp_r3_2, u8 *, 6) = (u8) (s32) ((f32) M2C_FIELD(temp_r3_2, u8 *, 6) * M2C_FIELD(temp_r3_2, f32 *, 0x34));
    temp_r3_3 = (void *) (*((u8 *)&lbl_80305948 + ((u16) M2C_FIELD(arg2, M2C_UNK *, 0) << 0xA) + var_r28));
    var_r28 += 4;
    M2C_FIELD(temp_r3_3, s16 *, 4) = (s16) ((f32) M2C_FIELD(temp_r3_3, s16 *, 4) * M2C_FIELD(temp_r3_3, f32 *, 0x30));
loop_15:
    if (var_r26 < (s32) M2C_FIELD(arg0, u16 *, 8)) {
        goto block_12;
    }
    M2C_FIELD(arg0, u8 *, 3) = 0x50U;
    return 0U;
}
