#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80297240;

u32 fn_801AA628(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 temp_r29;
    u32 temp_r4;
    u32 var_r30;

    M2C_FIELD(arg3, s32 *, 0) = 0;
    M2C_FIELD(arg3, s32 *, 4) = 0;
    temp_r4 = M2C_FIELD(arg0, u32 *, 0);
    var_r30 = temp_r4;
    temp_r29 = temp_r4 + M2C_FIELD(arg0, s32 *, 4);
    goto loop_7;
block_1:
    if (fn_801FA6C0(var_r30, arg1, 7U) != 0) {
        goto block_3;
    }
    M2C_FIELD(arg3, s32 *, 0) = (s32) (var_r30 + 0x10);
    M2C_FIELD(arg3, s32 *, 4) = (s32) ((((((((((((*((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 8) * 4)) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 9) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xA) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xB) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xC) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xD) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xE) * 4)));
    goto block_8;
block_3:
    if (arg2 == 0) {
        goto block_6;
    }
    if (fn_801FA6C0(var_r30, arg2, 7U) != 0) {
        goto block_6;
    }
    return 0U;
block_6:
    var_r30 = (((((((((((*((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 8) * 4)) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 9) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xA) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xB) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xC) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xD) * 4))) * 0x10) + *((u8 *)&lbl_80297240 + ((s8) M2C_FIELD(var_r30, u8 *, 0xE) * 4)) + var_r30 + 0x10;
loop_7:
    if (var_r30 < temp_r29) {
        goto block_1;
    }
block_8:
    if (var_r30 >= temp_r29) {
        goto block_10;
    }
    return var_r30;
block_10:
    return 0U;
}
